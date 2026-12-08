#pragma once

#include <filesystem>
#include <cstdint>

namespace platform {

class ImuShake {
public:
    enum class Motion { None, Shake, Turn };

    ImuShake();
    bool available() const { return !device_.empty(); }
    Motion poll(std::uint32_t now_ms);

private:
    std::filesystem::path device_;
    double scale_{0.0};
    double gyro_scale_{0.0};
    double baseline_{0.0};
    std::uint32_t last_sample_{0};
    std::uint32_t last_trigger_{0};
};

} // namespace platform
