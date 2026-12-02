#pragma once

#include <algorithm>
#include <chrono>
#include <optional>
#include <string>
#include <string_view>

namespace tether::bluetooth {

    // Refresh every five minutes after success. Failures back off to 30 minutes.
    class ContactPull {
    public:
        using Clock = std::chrono::steady_clock;
        static constexpr std::chrono::minutes MAX_BACKOFF{30};

        bool set_session(std::string_view path) {
            if (path_ == path)
                return false;
            path_ = path;
            failures_ = 0;
            next_pull_ = path_.empty() ? std::nullopt : std::optional{Clock::time_point::min()};
            return true;
        }

        const std::string& session() const { return path_; }
        bool due(Clock::time_point now) const { return next_pull_ && now >= *next_pull_; }

        void failed(Clock::time_point now) {
            const auto delay = std::chrono::minutes(1) * (1 << std::min(failures_++, 5));
            next_pull_ = now + std::min<std::chrono::minutes>(delay, MAX_BACKOFF);
        }
        void succeeded(Clock::time_point now) {
            failures_ = 0;
            next_pull_ = now + std::chrono::minutes(5);
        }

    private:
        std::string path_;
        int failures_ = 0;
        std::optional<Clock::time_point> next_pull_;
    };

} // namespace tether::bluetooth
