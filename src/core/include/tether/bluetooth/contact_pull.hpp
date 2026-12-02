#pragma once

#include <chrono>
#include <optional>
#include <string>
#include <string_view>

namespace tether::bluetooth {

    // Refresh contacts on a healthy session, with a shorter cooldown after failure.
    class ContactPull {
    public:
        using Clock = std::chrono::steady_clock;

        bool set_session(std::string_view path) {
            if (path_ == path)
                return false;
            path_ = path;
            next_pull_ = path_.empty() ? std::nullopt : std::optional{Clock::time_point::min()};
            return true;
        }

        const std::string& session() const { return path_; }
        bool due(Clock::time_point now) const { return next_pull_ && now >= *next_pull_; }

        void failed(Clock::time_point now) { next_pull_ = now + std::chrono::minutes(1); }
        void succeeded(Clock::time_point now) { next_pull_ = now + std::chrono::minutes(5); }

    private:
        std::string path_;
        std::optional<Clock::time_point> next_pull_;
    };

} // namespace tether::bluetooth
