#pragma once
#include "activity.hpp"
#include <vector>
#include <memory>
#include "session.hpp"

class SessionLog {
    public:

		const std::vector<Session>& sessions() const;
		std::size_t session_count() const;
		std::size_t activity_count() const;
    	bool add_session(const std::string& activity_name, long long start_time, long long end_time);
    	std::shared_ptr<const Activity> find_or_create(const std::string& name);
    	SessionLog() = default;
		SessionLog(const SessionLog&) = delete;
		SessionLog& operator=(const SessionLog&) = delete;
		SessionLog(SessionLog&& other) noexcept;
		SessionLog& operator=(SessionLog&& other) noexcept;
		~SessionLog() = default;
    private:
    	
		std::vector<std::shared_ptr<const Activity>> m_activities;
    	std::vector<Session> m_sessions;
};
