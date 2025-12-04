#include "Logger.h"

#include <iostream>
#include <thread>
#include <stdexcept>
#include <sstream> 


int main() {

	setlocale(LC_ALL, "Rus");

	m_Logger::Logger::instance().init("app.log");

	LOG_INFO("Приложение запущено");
	LOG_DEBUG("Начало инициализации");
	LOG_WARN("Используется устаревший параметр");

	try {
		throw std::runtime_error("Ошибка соединения с сервером");
	}

	catch (const std::exception& e) {
		std::ostringstream oss;
		oss << "Исключение: " << e.what();
		LOG_ERROR(oss.str());
	}

	LOG_CRITICAL("Критическая ошибка - завершение работы");

	m_Logger::Logger::instance().shutdown();

	return 0;
}