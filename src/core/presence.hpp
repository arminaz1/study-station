#pragma once 
#include <optional>

struct DistanceReading { 
    long long timestamp_ms;
    int distance_mm;
};

enum class Evidence { 
    Present, 
    Absent, 
    Unknown 
};

enum class PresenceState { 
    Absent, 
    Present
};

enum class UpdateStatus { 
    Accepted,
    OutOfOrder
};

Evidence classify_distance(int distance_mm, PresenceState state);





class PresenceTracker{
    public:
        PresenceState state() const;
        UpdateStatus update(const DistanceReading& reading);

    private:
        std::optional<long long> m_last_timestamp = std::nullopt;
        std::optional<long long> m_pending_start = std::nullopt;
        PresenceState m_presence_state = PresenceState::Absent;
};
