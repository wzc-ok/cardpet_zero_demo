#include "mic_clap.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

#ifndef _WIN32
#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace platform {

MicClap::MicClap() {
#ifndef _WIN32
    available_ = access("/usr/bin/parec", X_OK) == 0;
#endif
}

MicClap::~MicClap() { stop(); }

void MicClap::set_enabled(bool enabled) {
    enabled_ = enabled && available_;
    if (enabled_ && read_fd_ < 0) start();
    if (!enabled_) stop();
}

void MicClap::suppress_for(std::uint32_t now_ms, std::uint32_t duration_ms) {
    suppress_until_ = now_ms + duration_ms;
}

void MicClap::start() {
#ifndef _WIN32
    if (!enabled_ || read_fd_ >= 0) return;
    int pipe_fd[2];
    if (pipe(pipe_fd) != 0) return;
    const auto pid = fork();
    if (pid == 0) {
        close(pipe_fd[0]);
        dup2(pipe_fd[1], STDOUT_FILENO);
        close(pipe_fd[1]);
        execlp("parec", "parec", "--raw", "--format=s16le", "--rate=16000",
               "--channels=1", "--latency-msec=40", "--process-time-msec=20",
               static_cast<char*>(nullptr));
        _exit(127);
    }
    close(pipe_fd[1]);
    if (pid < 0) {
        close(pipe_fd[0]);
        return;
    }
    const int flags = fcntl(pipe_fd[0], F_GETFL, 0);
    if (flags < 0 || fcntl(pipe_fd[0], F_SETFL, flags | O_NONBLOCK) < 0) {
        close(pipe_fd[0]);
        kill(pid, SIGTERM);
        waitpid(pid, nullptr, 0);
        return;
    }
    read_fd_ = pipe_fd[0];
    child_pid_ = static_cast<int>(pid);
    frame_bytes_ = 0;
    ambient_level_ = 0.0;
    calibration_frames_ = 0;
#endif
}

void MicClap::stop() {
#ifndef _WIN32
    if (read_fd_ >= 0) close(read_fd_);
    read_fd_ = -1;
    if (child_pid_ > 0) {
        kill(child_pid_, SIGTERM);
        waitpid(child_pid_, nullptr, 0);
    }
    child_pid_ = -1;
#endif
    frame_bytes_ = 0;
}

bool MicClap::process_frame(std::uint32_t now_ms) {
    double sum = 0.0;
    int peak = 0;
    for (std::size_t offset = 0; offset < frame_.size(); offset += 2) {
        const auto raw = static_cast<std::uint16_t>(frame_[offset]) |
                         (static_cast<std::uint16_t>(frame_[offset + 1]) << 8);
        const int sample = static_cast<std::int16_t>(raw);
        const int amplitude = std::abs(sample);
        sum += amplitude;
        peak = std::max(peak, amplitude);
    }
    const double level = sum / (frame_.size() / 2);
    if (calibration_frames_ < 25) {
        ambient_level_ = (ambient_level_ * calibration_frames_ + level) /
                         (calibration_frames_ + 1);
        ++calibration_frames_;
        return false;
    }
    const double threshold = std::max(75.0, ambient_level_ * 4.0);
    const bool loud = level > threshold && peak > 900;
    ambient_level_ = 0.98 * ambient_level_ +
                     0.02 * std::min(level, ambient_level_ * 2.0 + 100.0);
    if (now_ms < suppress_until_ ||
        (last_trigger_ != 0 && now_ms - last_trigger_ < 900) || !loud) return false;
    last_trigger_ = now_ms;
    return true;
}

bool MicClap::poll(std::uint32_t now_ms) {
#ifdef _WIN32
    (void)now_ms;
    return false;
#else
    if (!enabled_) return false;
    if (read_fd_ < 0) {
        if (last_start_ != 0 && now_ms - last_start_ < 3000) return false;
        last_start_ = now_ms;
        start();
        return false;
    }
    std::uint8_t buffer[4096];
    std::size_t total = 0;
    bool detected = false;
    while (total < 16384) {
        const auto count = read(read_fd_, buffer, sizeof(buffer));
        if (count == 0) {
            stop();
            break;
        }
        if (count < 0) {
            if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) stop();
            break;
        }
        total += static_cast<std::size_t>(count);
        for (std::size_t i = 0; i < static_cast<std::size_t>(count); ++i) {
            frame_[frame_bytes_++] = buffer[i];
            if (frame_bytes_ == frame_.size()) {
                detected = process_frame(now_ms) || detected;
                frame_bytes_ = 0;
            }
        }
    }
    return detected;
#endif
}

} // namespace platform
