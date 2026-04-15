#ifndef LOGGER
#define LOGGER

#include <fstream>
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <mutex>

/**
 * Logger class. Implemented as singleton. Currently only supports single datetime format.
 * Version: 1.0.0
 */
class Logger{
	
	private:
		std::string filepath_;
		std::ofstream FILE_; 

		Logger(const std::string &filepath){
			filepath_ = filepath;
			FILE_.open( filepath );
		}
		
		~Logger(){
			FILE_.close();
		}

		static Logger* logger_;
		static std::mutex mutex_;

	public:
		// Do not allow cloning
		Logger(Logger &other) = delete;
		
		// Invalidate assignment
		void operator=(const Logger &) = delete;

		// First call creates and returns object, subsequent calls return it
		static Logger *getInstance(const std::string &filepath);


		void info(const std::string &message);
		void warning(const std::string &message);
		void critical(const std::string &message);
		
		void console_log(const std::string &message); 	

		// Returns formatted (dd.mm.yyyy hh:mm:ss) local time	
		std::string date_time(tm* localtime){
			std::ostringstream out;
			out << std::setw( 2 ) << std::setfill( '0' ) << localtime -> tm_mday << "."
				<< std::setw( 2 ) << std::setfill( '0' ) << 1 + localtime -> tm_mon << "."
				<< 1900 + localtime -> tm_year << " "
				<< std::setw( 2 ) << std::setfill( '0' ) << localtime -> tm_hour << ":"
				<< std::setw( 2 ) << std::setfill( '0' ) << localtime -> tm_min << ":"
				<< std::setw( 2 ) << std::setfill( '0' ) << localtime -> tm_sec;

			return out.str();
		}

		std::string get_path(){ return filepath_; }
};

Logger* Logger::logger_{nullptr};
std::mutex Logger::mutex_;

void Logger::info(const std::string &message){
	// Get system time
	time_t now = time(&now);
	auto t = std::localtime(&now);
	if ( FILE_.is_open() ) {
		FILE_ << date_time(t) << "  " << "INFO: " << message << "\n";
		FILE_.flush();
	}
	else { throw std::runtime_error("Logger file not open"); }
}

void Logger::warning(const std::string &message){
	// Get system time
	time_t now = time(&now);
	auto t = std::localtime(&now);
	if ( FILE_.is_open() ) {
		FILE_ << date_time(t) << "  " << "WARNING: " << message << "\n"; 
		FILE_.flush();
	}
	else { throw std::runtime_error("Logger file not open"); }
}

void Logger::critical(const std::string &message){
	// Get system time
	time_t now = time(&now);
	auto t = std::localtime(&now);
	if ( FILE_.is_open() ) {
		FILE_ << date_time(t) << "  " << "CRITICAL: " << message << "\n"; 
		FILE_.flush();
	}
	else { throw std::runtime_error("Logger file not open"); }
}

Logger *Logger::getInstance(const std::string &filepath){
	std::lock_guard<std::mutex> lock(mutex_);
	if ( logger_ == nullptr ) {
		logger_ = new Logger( filepath );
	}
	return logger_;
}

void Logger::console_log(const std::string &message){
	time_t now = time(&now);
	auto t = std::localtime(&now);

	std::cout << date_time(t) << "  " << message;
}

#endif
