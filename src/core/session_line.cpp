#include <charconv>
#include <deque>
#include <string>
#include <optional>
#include "activity.hpp"
#include "session.hpp"
#include "session_log.hpp"

bool line_to_session(const std::string& line, SessionLog& log){
	size_t first_comma;
	size_t second_comma;
	if(line.find(',') != std::string::npos){
		first_comma = line.find(',');
	}else{
			return false;
	}
	if(line.find(',', first_comma + 1 ) != std::string::npos){
			second_comma = line.find(',', first_comma + 1 ); 
	}else{
		return false;
	}
	
	std::string activity_name = line.substr(0, first_comma);
	std::string end_time_string = line.substr(second_comma + 1);
	std::string start_time_string = line.substr(first_comma + 1, second_comma - first_comma - 1);

	long long start_time_second{}, end_time_second{};
		
	auto [ptr1, ec1] = std::from_chars(
										start_time_string.data(),
										start_time_string.data() + start_time_string.size(),
										start_time_second);

	auto [ptr2, ec2]  = std::from_chars(
											end_time_string.data(),
											end_time_string.data() + end_time_string.size(),
											end_time_second);

	if ((ec1 != std::errc() || ec2 != std::errc() || ptr1 != start_time_string.data() + start_time_string.size() || ptr2 != end_time_string.data() + end_time_string.size())) {
			return false;
	}
	 
	return log.add_session(activity_name, start_time_second, end_time_second);
}

std::string session_to_line(const Session& session){
		return session.get_session_activity() + "," + std::to_string(session.get_start_time_seconds()) + "," + std::to_string(session.get_end_time_seconds());
}