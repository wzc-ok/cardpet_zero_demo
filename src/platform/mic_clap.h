#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace platform {

// Detects a short loud sound from the default PipeWire/PulseAudio microphone.
// Samples stay in memory and are never written to disk.
class MicClap {
public:
    MicClap();
    ~MicClap();

    MicClap(const MicClap&) = delete;
    MicClap& operator=(const MicClap&) = delete;

    bool available() const { return available_; }
    void set_enabled(bool enabled);
    void suppress_for(std::uint32_t now_ms, std::uint32_t duration_ms);
    bool poll(std::uint32_t now_ms);

private:
    void start();
    void stop();
    bool process_frame(std::uint32_t now_ms);

    bool available_{false};
    bool enabled_{false};
    int read_fd_{-1};
    int child_pid_{-1};
    std::array<std::uint8_t, 640> frame_{};
    std::size_t frame_bytes_{0};
    double ambient_level_{0.0};
    unsigned calibration_frames_{0};
    std::uint32_t last_start_{0};
    std::uint32_t last_trigger_{0};
    std::uint32_t suppress_until_{0};
};

} // namespace platform
