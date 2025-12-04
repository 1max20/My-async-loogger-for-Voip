#pragma once

#include <string>
#include <mutex>
#include <sstream>
#include <fstream>
#include <queue>
#include <condition_variable>
#include <thread>

namespace m_Logger {

	enum class Level { DEBUG, INFO, WARN, ERROR, CRITICAL };

	class Logger {
	public:
		static Logger& instance();

		void init(const std::string& filename);

		void log(Level level,
			const std::string& message,
			const char* file = nullptr,
			int line = 0,
			const char* func = nullptr);
		void shutdown();

		void setLevel(Level level);

	private:
		Logger() = default;
		~Logger() = default;
		Logger(const Logger&) = delete;
		Logger& operator=(const Logger&) = delete;

		void worker();

		std::string filename_ = "app.log";
		Level level_ = Level::DEBUG;

		std::mutex mutex_;
		std::ofstream logFile_;

		std::queue<std::string> logQueue_;
		std::condition_variable cv_;
		std::thread workerThread_;
		bool running_ = false;
	};

#define LOG_DEBUG(msg) m_Logger::Logger::instance().log(m_Logger::Level::DEBUG, msg, __FILE__, __LINE__,__func__)
#define LOG_INFO(msg) m_Logger::Logger::instance().log(m_Logger::Level::INFO,  msg, __FILE__, __LINE__,__func__)
#define LOG_WARN(msg) m_Logger::Logger::instance().log(m_Logger::Level::WARN,  msg, __FILE__, __LINE__,__func__)
#define LOG_ERROR(msg) m_Logger::Logger::instance().log(m_Logger::Level::ERROR, msg,__FILE__, __LINE__,__func__)
#define LOG_CRITICAL(msg) m_Logger::Logger::instance().log(m_Logger::Level::CRITICAL, msg,__FILE__, __LINE__,__func__)
}