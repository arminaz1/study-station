#pragma once 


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