#pragma once

// Logging macro definition
#ifndef MAIN_CPP_LOG_MACRO
#define MAIN_CPP_LOG_MACRO
#include <sstream>
#include <iostream>
#include <fstream>
#include <chrono>
// Helper function to ensure log directory exists
inline bool EnsureLogDir() {
	try {
		std::filesystem::create_directories("res/logs");
		return true;
	}
	catch (const std::exception& e) {
		std::cerr << "Failed to create log directory: " << e.what() << std::endl;
		return false;
	}
}

// Helper function for formatted timestamp
inline std::string GetTimestamp() {
	auto now = std::chrono::system_clock::now();
	auto time = std::chrono::system_clock::to_time_t(now);
	char buffer[20];
	std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&time));
	return std::string(buffer);
}

// Helper function to write to log file
inline void WriteToLogFile(const std::string& message) {
	EnsureLogDir();
	std::ofstream logFile("res/logs/game_log.txt", std::ios::app);
	if (logFile.is_open()) {
		logFile << "[" << GetTimestamp() << "] " << message << "\n";
		logFile.close();
	}
}

#ifdef _WIN32
#include <Windows.h>
#include <tuple>
#define LOG(x) do { \
    std::ostringstream _oss; _oss << (x); \
    std::string _s = _oss.str(); \
    OutputDebugStringA(("[" + GetTimestamp() + "] " + _s + "\n").c_str()); \
    WriteToLogFile(_s); \
} while (0)
#else
#define LOG(x) do { \
    std::ostringstream _oss; _oss << (x); \
    std::string _s = _oss.str(); \
    std::cerr << "[" << GetTimestamp() << "] " << _s << "\n"; \
    WriteToLogFile(_s); \
} while (0)
#endif

#endif