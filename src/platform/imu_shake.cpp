#include "imu_shake.h"

#include <cmath>
#include <fstream>
#include <string>

namespace platform {
namespace {

bool read_number(const std::filesystem::path& path, double& value) {
    std::ifstream file(path);
    return static_cast<bool>(file >> value);
}

} // namespace

ImuShake::ImuShake() {
#ifdef _WIN32
    return;
#else
    const std::filesystem::path root("/sys/bus/iio/devices");
    std::error_code error;
    if (!std::filesystem::is_directory(root, error)) return;
    for (const auto& entry : std::filesystem::directory_iterator(root, error)) {
        if (error) break;
        if (!entry.is_directory(error)) continue;
        std::ifstream name_file(entry.path() / "name");
        std::string name;
        if (!(name_file >> name) || name != "bmi270") continue;
        double scale = 0.0;
        if (!read_number(entry.path() / "in_accel_scale", scale) || scale <= 0.0) continue;
        if (!std::filesystem::exists(entry.path() / "in_accel_x_raw") ||
            !std::filesystem::exists(entry.path() / "in_accel_y_raw") ||
            !std::filesystem::exists(entry.path() / "in_accel_z_raw")) continue;
        device_ = entry.path();
        scale_ = scale;
        double gyro_scale = 0.0;
        if (read_number(entry.path() / "in_anglvel_scale", gyro_scale) &&
            gyro_scale > 0.0 &&
            std::filesystem::exists(entry.path() / "in_anglvel_x_raw") &&
            std::filesystem::exists(entry.path() / "in_anglvel_y_raw") &&
            std::filesystem::exists(entry.path() / "in_anglvel_z_raw")) {
            gyro_scale_ = gyro_scale;
        }
        break;
    }
#endif
}

ImuShake::Motion ImuShake::poll(std::uint32_t now_ms) {
    if (!available() || (last_sample_ != 0 && now_ms - last_sample_ < 125))
        return Motion::None;
    last_sample_ = now_ms;
    double x = 0.0, y = 0.0, z = 0.0;
    if (!read_number(device_ / "in_accel_x_raw", x) ||
        !read_number(device_ / "in_accel_y_raw", y) ||
        !read_number(device_ / "in_accel_z_raw", z)) return Motion::None;
    const double magnitude = std::sqrt(x * x + y * y + z * z) * scale_;
    if (baseline_ == 0.0) { baseline_ = magnitude; return Motion::None; }
    const double delta = std::abs(magnitude - baseline_);
    baseline_ = 0.90 * baseline_ + 0.10 * magnitude;
    double turn_rate = 0.0;
    if (gyro_scale_ > 0.0 &&
        read_number(device_ / "in_anglvel_x_raw", x) &&
        read_number(device_ / "in_anglvel_y_raw", y) &&
        read_number(device_ / "in_anglvel_z_raw", z)) {
        turn_rate = std::sqrt(x * x + y * y + z * z) * gyro_scale_;
    }
    if (last_trigger_ != 0 && now_ms - last_trigger_ < 2000)
        return Motion::None;
    const auto motion = delta >= 1.6 ? Motion::Shake :
                        turn_rate >= 0.65 ? Motion::Turn : Motion::None;
    if (motion == Motion::None) return Motion::None;
    last_trigger_ = now_ms;
    return motion;
}

} // namespace platform
