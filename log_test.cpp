#include "logger.hpp"
#include <thread>

void foo(){
	Logger* logger = Logger::getInstance("./logs/multi_thread_log_test.log");
	logger->info("Foo");
}

void bar(){
	Logger* logger = Logger::getInstance("./logs/bar.log");
	logger->info("Bar");
}

int main(){
	Logger* logger = Logger::getInstance("./logs/log_test.log");
	std::cout << logger->get_path() << "\n";
	logger->info("Info test");
	logger->warning("Warning test");
	logger->critical("Safety critical test");
	logger->console_log("Hello, man in the console.");

	// Try to create different logger
	Logger* other_logger = Logger::getInstance("./logs/different_log.log");
	other_logger->info("Different info");

	// Thread safety test, should both write to the same file again.
	std::thread t1(foo);
	std::thread t2(bar);

	t1.join();
	t2.join();
	return 0;
}
