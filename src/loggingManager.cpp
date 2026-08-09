#include "loggingManager.h"

LoggingManager::LoggingManager()
{
    mLogFile = std::ofstream(mLogFileName);
}

LoggingManager::~LoggingManager()
{
    writeToFile();
    mLogFile.close();
}

LoggingManager& LoggingManager::get() 
{
    static LoggingManager instance;
    return instance; 
}

void LoggingManager::Log(ELogType type, ELogCategory cat, std::string log)
{ 
    std::time_t timestamp;
    time(&timestamp);
    char buffer[26];
    ctime_s(buffer, sizeof(buffer), &timestamp); // Weekday Month Day Hr:Min:Sec Year \n
    buffer[24] = '\0'; // remove the newline char
    mCurLog << LogTypeToString(type) << " " << LogCategoryToString(cat) << " " << buffer << " " << log << "\n";
}

void LoggingManager::writeToFile() 
{ 
    mLogFile << mCurLog.str(); 
    if (DEBUG)
    {
        std::cout << mCurLog.str();
    }
    mCurLog.str("");
    mCurLog.clear();
}