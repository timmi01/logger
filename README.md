# Simple C++ Logger
## Functionality
Singleton logger class. Creates a log file at the specified location. To change the formatting of the messages edit the `Logger::date_time()` and respective logging methods `Logger::info(), Logger::warning(), Logger::critical()` to your liking (at that point implementing your own logger is probably faster).

**Note that the logger will always create a fresh file, i.e. old logs will be overwritten if the filepath remains unchanged.**

## How to use
Download the header file `logger.hpp`. Create an object using the `Logger::getInstance()` method: `Logger* logger = Logger::getInstance(path)`. To write your messages to a file then simply call, e.g. `logger->info(msg)`. As an example I included some tests in `log_test.cpp`. 

## Purpose
Mainly as an exercise for myself to explore thread safe singleton in C++.
