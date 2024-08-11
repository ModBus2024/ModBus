#pragma once
#include<Core/pch.h>
#include<spdlog/fmt/ostr.h>
#include<spdlog/sinks/stdout_color_sinks.h>
#include<spdlog/sinks/msvc_sink.h>

enum ecModBusLevelType {
    LOG_LEVEL_TRACE,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL,
};

#define MODBUSLOG_TRACE(_message,...)    printModBusLog(ecModBusLevelType::LOG_LEVEL_TRACE,__FILE__,SPDLOG_FUNCTION,__LINE__,_message,##__VA_ARGS__)
#define MODBUSLOG_DEBUG(_message,...)    printModBusLog(ecModBusLevelType::LOG_LEVEL_DEBUG,__FILE__,SPDLOG_FUNCTION,__LINE__,_message, ##__VA_ARGS__)
#define MODBUSLOG_INFO(_message,...)     printModBusLog(ecModBusLevelType::LOG_LEVEL_INFO,__FILE__,SPDLOG_FUNCTION,__LINE__,_message,##__VA_ARGS__)
#define MODBUSLOG_WARNING(_message,...)  printModBusLog(ecModBusLevelType::LOG_LEVEL_WARNING, __FILE__,SPDLOG_FUNCTION,__LINE__,_message,##__VA_ARGS__)
#define MODBUSLOG_ERROR(_message,...)    printModBusLog(ecModBusLevelType::LOG_LEVEL_ERROR,__FILE__,SPDLOG_FUNCTION,__LINE__,_message,##__VA_ARGS__)
#define MODBUSLOG_FATAL(_message,...)    printModBusLog(ecModBusLevelType::LOG_LEVEL_FATAL, __FILE__,SPDLOG_FUNCTION,__LINE__,_message,##__VA_ARGS__)
//#define MODBUSLOG_ENTRY()ModBusFunctionEntryChecker entryChecker(__FILE__, Q_FUNC_INFO); entryChecker.writeLog();

void printModBusLog(ecModBusLevelType _level, const char* /*file*/, const char* _function, uint32_t _line, const wchar_t* _format, ...);
void printModBusLog(ecModBusLevelType _level, const char* /*file*/, const char* _function, uint32_t _line, const char* _format, ...);

class MOD_API IModBusExternalLogger
{
public:
    IModBusExternalLogger() {}
    virtual ~IModBusExternalLogger() {}
    virtual void initialize() = 0;
    virtual void printLog(ecModBusLevelType _level, const char* message) = 0;
    virtual void printLog(ecModBusLevelType _level, const wchar_t* message) = 0;
};

class MOD_API ModBusLogger
{
public:
    static ModBusLogger& getInstance();
    virtual ~ModBusLogger();
    bool initialize();
    static std::shared_ptr<spdlog::logger> getExternalLogger();
    int getLoggerCreatedTime()
    {
        return m_loggerCreatedTime;
    }
    void printLog(ecModBusLevelType _level, const char* _file, const char* _function, uint32_t _line, const char* message, ...);
    void printLog(ecModBusLevelType _level, const wchar_t* message);

    /* Use for detail debugging*/
    /*bool useDetailDebugLogging()
    {
        return m_useDetailDebugLogging;
    }

    void useDetailDebugLogging(bool _useDetailDebugLogging)
    {
        if (true == _useDetailDebugLogging || false == _useDetailDebugLogging)
        {
            m_useDetailDebugLogging = _useDetailDebugLogging;
        }
    }*/
private:
    ModBusLogger();
    IModBusExternalLogger* m_pExternalLogger;
    static std::shared_ptr<spdlog::logger> m_pspdExternalLogger;
    int m_loggerCreatedTime;
    bool m_useDetailDebugLogging;
};

//class MOD_API ModBusFunctionChecker
//{
//public:
//	ModBusFunctionChecker(const char* _file, const char* function);
//	virtual ~ModBusFunctionChecker();
//	void writeLog();
//	const char* m_fileName;
//	const char* m_functionName;
//};

