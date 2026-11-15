#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <ctime>
#include "loggingHelpers.h"
#include "globals.h"


class LoggingManager
{
    std::string mLogFileName = "LotusLog.txt";
    std::ofstream mLogFile;
    std::stringstream mCurLog;

    LoggingManager(const LoggingManager&) = delete;
    LoggingManager& operator=(const LoggingManager&) = delete;
    LoggingManager(LoggingManager&&) = delete;
    LoggingManager* operator=(LoggingManager&&) = delete;

private:
    LoggingManager();

    ~LoggingManager();

public:

    static LoggingManager& get();

    void Log(ELogType type, ELogCategory cat, std::string log);

    void writeToFile();
};