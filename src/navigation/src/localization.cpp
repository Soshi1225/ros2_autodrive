#include "navigation_node.hpp"

#include <algorithm>
#include <cmath>

#include "tf2/time.hpp"

namespace robot_navigation
{
void NavigationNode::localize()
{
  const auto work_time = std::chrono::steady_clock::now();
  if (!pending_scan_ || !map_ || !odom_ || work_time < next_localization_) {
    return;
  }
  const auto & scan = *pending_scan_;
  const rclcpp::Time scan_stamp(scan.header.stamp);
  if ((now() - scan_stamp).seconds() > 0.5 || scan.ranges.empty() ||
    !std::isfinite(scan.angle_min) || !std::isfinite(scan.angle_increment))
  {
    pending_scan_.reset();
    return;
  }
  Pose2 sensor_in_base;
  Pose2 base_in_odom;
  try {
    const auto mount = tf_buffer_.lookupTransform(
      "base_link", scan.header.frame_id, tf2::TimePointZero).transform;
    sensor_in_base = {{mount.translation.x, mount.translation.y}, heading(mount.rotation)};
    const auto transform = tf_buffer_.lookupTransform(
      "odom", "base_link", scan_stamp).transform;
    base_in_odom = {{transform.translation.x, transform.translation.y},
      heading(transform.rotation)};
  } catch (const tf2::TransformException &) {
    return;
  }

  collect_scan_hits(scan, sensor_in_base);
  pending_scan_.reset();
  next_localization_ = work_time + localization_period_ - std::chrono::milliseconds(2);
  if (hits_.size() < 8) {
    return;
  }

  update_particles(base_in_odom, scan_stamp);
}

void NavigationNode::collect_scan_hits(const sensor_msgs::msg::LaserScan & scan, Pose2 sensor_in_base)
{
  constexpr std::size_t max_beams = 90;
  const auto beam_count = std::min(max_beams, scan.ranges.size());
  if (beam_range_count_ != scan.ranges.size() || beam_angle_min_ != scan.angle_min ||
    beam_angle_increment_ != scan.angle_increment)
  {
    beam_range_count_ = scan.ranges.size();
    beam_angle_min_ = scan.angle_min;
    beam_angle_increment_ = scan.angle_increment;
    beam_directions_.resize(beam_count);
    for (std::size_t i = 0; i < beam_count; ++i) {
      const auto index = i * beam_range_count_ / beam_count;
      const double angle = beam_angle_min_ + index * beam_angle_increment_;
      beam_directions_[i] = {std::cos(angle), std::sin(angle)};
    }
  }
  hits_.clear();
  const double mount_sin = std::sin(sensor_in_base.yaw);
  const double mount_cos = std::cos(sensor_in_base.yaw);
  for (std::size_t i = 0; i < beam_count; ++i) {
    const double range = scan.ranges[i * beam_range_count_ / beam_count];
    if (std::isfinite(range) && range >= scan.range_min && range < scan.range_max - 0.01) {
      const Point dir = beam_directions_[i];
      hits_.push_back({
        sensor_in_base.position.x + range * (dir.x * mount_cos - dir.y * mount_sin),
        sensor_in_base.position.y + range * (dir.x * mount_sin + dir.y * mount_cos)});
    }
  }
}

void NavigationNode::update_particles(Pose2 base_in_odom, const rclcpp::Time & scan_stamp)
{
  const Pose2 predicted = localized_ ? compose(map_from_odom_, base_in_odom) : initial_;
  const double score_scale = 0.01 / hits_.size();
  const auto score = [&](Pose2 candidate, double sin_yaw, double cos_yaw) {
    if (!grid_.free(grid_.cell(candidate.position))) {
      return -1.0;
    }
    int matches = 0;
    for (const auto hit : hits_) {
      const Point p{
        candidate.position.x + hit.x * cos_yaw - hit.y * sin_yaw,
        candidate.position.y + hit.x * sin_yaw + hit.y * cos_yaw};
      matches += grid_.scan_score(grid_.cell(p));
    }
    return matches * score_scale - 0.15 * std::hypot(
      candidate.position.x - predicted.position.x, candidate.position.y - predicted.position.y) -
      0.1 * std::abs(wrap(candidate.yaw - predicted.yaw));
  };

  const std::size_t count = samples_.size();
  const bool initializing = particles_.empty();
  const Pose2 motion = initializing ? Pose2{} : compose(inverse(previous_scan_odom_), base_in_odom);
  const double distance = std::hypot(motion.position.x, motion.position.y);
  const double position_noise = initializing ? 0.07 : 0.005 + 0.10 * distance;
  const double yaw_noise = initializing ? 0.05 : 0.003 + 0.10 * std::abs(motion.yaw);
  std::normal_distribution<double> normal;
  double weight_sum = 0.0;
  double best_score = -1.0;
  Point mean{};
  double sine = 0.0;
  double cosine = 0.0;
  for (std::size_t i = 0; i < count; ++i) {
    Pose2 sample = initializing ? initial_ : compose(particles_[i], motion);
    if (i == 0) {
      sample = predicted;
    } else {
      sample.position.x += position_noise * normal(random_);
      sample.position.y += position_noise * normal(random_);
      sample.yaw = wrap(sample.yaw + yaw_noise * normal(random_));
    }
    samples_[i] = sample;
    const double sample_sin = std::sin(sample.yaw);
    const double sample_cos = std::cos(sample.yaw);
    const double match = score(sample, sample_sin, sample_cos);
    best_score = std::max(best_score, match);
    const double weight = match >= 0.0 ? std::exp(20.0 * match) : 0.0;
    weight_sum += weight;
    cumulative_[i] = weight_sum;
    mean.x += weight * sample.position.x;
    mean.y += weight * sample.position.y;
    sine += weight * sample_sin;
    cosine += weight * sample_cos;
  }
  if (best_score < 0.12) {
    return;
  }

  const Pose2 estimate{{mean.x / weight_sum, mean.y / weight_sum}, std::atan2(sine, cosine)};
  map_from_odom_ = compose(estimate, inverse(base_in_odom));
  localized_ = true;
  scan_time_ = scan_stamp;
  previous_scan_odom_ = base_in_odom;

  resample_particles(weight_sum);
}

void NavigationNode::resample_particles(double weight_sum)
{
  const auto count = samples_.size();
  const double interval = weight_sum / count;
  const double offset = std::uniform_real_distribution<double>(0.0, interval)(random_);
  particles_.resize(count);
  std::size_t index = 0;
  for (std::size_t i = 0; i < count; ++i) {
    const double threshold = offset + i * interval;
    while (index + 1 < count && cumulative_[index] <= threshold) {
      ++index;
    }
    particles_[i] = samples_[index];
  }
}
}  // namespace robot_navigation
