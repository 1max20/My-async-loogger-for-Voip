#include "Logger.h"

#include <iostream>
#include <fstream>
#include <ctime>
#include <cstring>
#include <sstream>
#include <chrono>
#include <iomanip>


static std::string levelToString(m_Logger::Level lvl) {
	switch (lvl)
	{
	case m_Logger::Level::DEBUG: return "DEBUG";
	case m_Logger::Level::INFO: return "INFO";
	case m_Logger::Level::WARN: return "WARN";
	case m_Logger::Level::ERROR: return "ERROR";
	case m_Logger::Level::CRITICAL: return "CRITICAL";
	default: return "UNKNOWN";
	}
}

static std::string currentTimeString() {
	using namespace std::chrono;
	auto now = system_clock::now();
	auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
	std::time_t t = system_clock::to_time_t(now);
	std::tm tm{};

	// кроссплатформенная поддержка
#ifdef _WIN32
	localtime_s(&tm, &t);
#else 
	localtime_r(&t, &tm);
#endif 

	std::ostringstream oss;
	oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << "."
		<< std::setw(3) << std::setfill('0') << ms.count();
	return oss.str();
}

m_Logger::Logger& m_Logger::Logger::instance() {
	static m_Logger::Logger inst;
	return inst;
}

void m_Logger::Logger::worker() {
	while (true) {
		std::unique_lock<std::mutex> lock(mutex_);
		cv_.wait(lock, [this] { return !logQueue_.empty() || !running_; });
		if (!running_ && logQueue_.empty()) break;

		while (!logQueue_.empty()) {
			std::string msg = logQueue_.front();
			logQueue_.pop();
			std::cout << msg;
			if (logFile_.is_open()) {
				logFile_ << msg;
				logFile_.flush();
			}
		}
	}
}

void m_Logger::Logger::init(const std::string& filename) {
	std::lock_guard<std::mutex> lock(mutex_);

	filename_ = filename;
	// Закрываем старый файл
	if (logFile_.is_open()) {
		logFile_.close();
	}
	// Открываем новый
	logFile_.open(filename_, std::ios::app);
	if (!logFile_) {
		std::cerr << "ERROR: Cannot open log file: " << filename << std::endl;
		return;
	}
	// Только теперь стартует поток
	running_ = true;
	workerThread_ = std::thread(&Logger::worker, this);
}

void m_Logger::Logger::log(Level level, const std::string& message, const char* file, int line, const char* func) {
	if (level < level_) return;

	std::ostringstream oss;
	oss << "[" << currentTimeString() << "] [" << levelToString(level) << "]";
	if (file) oss << " (" << file << ":" << line << "," << func << ")";
	oss << " " << message << "\n";
	std::string lineStr = oss.str();

	{
		std::lock_guard<std::mutex> lock(mutex_);
		logQueue_.push(lineStr);
	}
	cv_.notify_one();  // Уведомляем worker
}

void m_Logger::Logger::shutdown() {
	{
		std::lock_guard<std::mutex> lock(mutex_);
		running_ = false;
	}
	cv_.notify_one();
	if (workerThread_.joinable()) workerThread_.join();  

	if (logFile_.is_open()) {
		logFile_ << "[" << currentTimeString() << "] [INFO] Logger shutdown\n";
		logFile_.close();
	}
}


void m_Logger::Logger::setLevel(m_Logger::Level level) {
	level_ = level;
}