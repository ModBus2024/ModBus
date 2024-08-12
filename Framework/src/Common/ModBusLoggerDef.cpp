#include<Common/ModBusLoggerDef.h>
#include<Factory/ModBusCreator.h>
#include<spdlog/spdlog.h>
#include<spdlog/common.h>

/*Get current time*/
std::string getCurrentTime()
{
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::string strTime(30, '\0');
    std::strftime(&strTime[0], strTime.size(), "%H:%M:%S", std::localtime(&now));
    return strTime;
}

bool ParseSingleLine(const char*& _pMultiLine, char* pBuffer, long _nLimitLen)
{
	const char* pPtr;
	int len;
	pPtr = strchr(_pMultiLine, '\n');
	if (pPtr)
	{
		len = (long)(pPtr - _pMultiLine + 1);
	}
	else
	{
		len = (long)strlen(_pMultiLine);
		if (len == 0)
		{
			return false;
		}
	}

	if (_nLimitLen <= 0)
	{
		return false;
	}
	else if (_nLimitLen < len)
	{
		len = _nLimitLen;
	}

	memcpy(pBuffer, _pMultiLine, len);
	_pMultiLine += len;

	if (pPtr == NULL)
	{
		pBuffer[len] = '\n';
		len++;
	}
	pBuffer[len] = static_cast<wchar_t>(0x00);
	return true;
}

bool ParseSingleLine(const wchar_t*& _pMultiLine, wchar_t* pBuffer, long _nLimitLen)
{
	const wchar_t* pPtr;
	int len;
	pPtr = wcschr(_pMultiLine, '\n');

	if (pPtr)
	{
		len = (long)(pPtr - _pMultiLine + 1);
	}
	else
	{
		len = (long)wcslen(_pMultiLine);
		if (len == 0)
		{
			return false;
		}
	}

	if (_nLimitLen <= 0)
	{
		return false;
	}
	else if (_nLimitLen < len)
	{
		len = _nLimitLen;
	}

	memcpy(pBuffer, _pMultiLine, len);
	_pMultiLine += len;

	if (pPtr == NULL)
	{
		pBuffer[len] = '\n';
		len++;
	}
	pBuffer[len] = static_cast<wchar_t>(0);
	return true;
}
void printModBusLog(ecModBusLevelType _level, const char* _file, const char* _function, uint32_t _line, const wchar_t* _format, ...)
{
	va_list varg;
	char LogHeaderA[2048] = { static_cast<char>(0), };
	wchar_t LogHeaderW[2048] = { static_cast<wchar_t>(0), };
	wchar_t LogMessageW[2048] = { static_cast<wchar_t>(0), };
	ecModBusLevelType eLevelTemp = _level;

    std::string currentTime = getCurrentTime();
    std::stringstream ss;
    ss << std::this_thread::get_id();
	if (_level >= ecModBusLevelType::LOG_LEVEL_WARNING)
	{
		spdlog::set_pattern("%^[%H:%M:%S] [%!:%#] [Thread id: %t] %v%$");
	}
	else
	{
		sprintf(LogHeaderA, "[%s][%s: %u][Thread id: %s]", currentTime.c_str(), _function, _line, ss.str().c_str());
	}

	va_start(varg, _format);
	_vsnwprintf(LogMessageW, 2046, _format, varg);
	va_end(varg);
	ModBusLogger::getInstance().printLog(_level, _file, _function, _line, LogMessageW);
}

void printModBusLog(ecModBusLevelType _level, const char* _file, const char* _function, uint32_t _line, const char* _format, ...)
{
	va_list varg;
	char   LogHeaderA[2048] = { static_cast<char>(0), };
	char   LogMessageA[2048] = { static_cast<wchar_t>(0), };
	long   HeaderLen;
	ecModBusLevelType eLevelTemp = _level;

    std::string currentTime = getCurrentTime();
    std::stringstream ss;
    ss << std::this_thread::get_id();
	if (_level >= ecModBusLevelType::LOG_LEVEL_WARNING)
	{
		spdlog::set_pattern("%^[%H:%M:%S] [%!:%#] [Thread id: %t] %v%$");
	}
	else
	{
		sprintf(LogHeaderA, "[%s][%s: %u][Thread id: %s]", currentTime.c_str(), _function, _line, ss.str().c_str());
	}
    

	HeaderLen = (long)strlen(LogHeaderA);

	if (ecModBusLevelType::LOG_LEVEL_FATAL == _level)
	{
		_level = ecModBusLevelType::LOG_LEVEL_ERROR;
	}

	va_start(varg, (char*)_format);
	_vsnprintf(LogMessageA, 2047, (char*)_format, varg);
	va_end(varg);

	const char* pMulti = LogMessageA;
	bool flag = ParseSingleLine(pMulti, LogHeaderA + HeaderLen, 2046 - HeaderLen);
	while (true == flag)
	{
		ModBusLogger::getInstance().printLog(_level, _file, _function, _line, LogHeaderA);
		flag = ParseSingleLine(pMulti, LogHeaderA + HeaderLen, 2046 - HeaderLen);
	}

}

std::shared_ptr<spdlog::logger> ModBusLogger::getExternalLogger()
{
	return m_pspdExternalLogger;
}

std::shared_ptr<spdlog::logger> ModBusLogger::m_pspdExternalLogger = NULL;

ModBusLogger& ModBusLogger::getInstance()
{
	static ModBusLogger m_instance;
	return m_instance;
}


ModBusLogger::ModBusLogger() : m_useDetailDebugLogging(false)
{
	m_loggerCreatedTime = static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::time_point_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()).time_since_epoch()).count());
}

ModBusLogger::~ModBusLogger()
{
}

bool ModBusLogger::initialize()
{
	spdlog::set_pattern("%^[%H:%M:%S] [%!:%#] [Thread id: %t] %v%$");

	m_pspdExternalLogger = spdlog::stdout_color_mt("ModBusLogger");
	if (!m_pspdExternalLogger)
	{
		return false;
	}

	return true;
}

void ModBusLogger::printLog(ecModBusLevelType _level, const char* _file, const char* _function, uint32_t _line, const wchar_t* _message, ...)
{
	if (_level >= ecModBusLevelType::LOG_LEVEL_WARNING)
	{
		if (nullptr != m_pspdExternalLogger)
		{
			va_list args;
			va_start(args, _message);
			va_end(args);
			int m_bufferSize = WideCharToMultiByte(CP_UTF8, 0, _message, -1, nullptr, 0, nullptr, nullptr);
			std::string _charMessage(m_bufferSize - 1, '\0');
			WideCharToMultiByte(CP_UTF8, 0, _message, -1, &_charMessage[0], m_bufferSize, nullptr, nullptr);
			m_pspdExternalLogger->log(spdlog::source_loc{ _file, static_cast<int>(_line), _function }, static_cast<spdlog::level::level_enum>(_level), _charMessage, args);
		}
	}
	else
	{
		OutputDebugString(_message);
	}
}

void ModBusLogger::printLog(ecModBusLevelType _level, const char* _file, const char* _function, uint32_t _line, const char* _message, ...)
{
	if (_level >= ecModBusLevelType::LOG_LEVEL_WARNING)
	{
		if (nullptr != m_pspdExternalLogger)
		{
			va_list args;
			va_start(args, _message);
			va_end(args);
			m_pspdExternalLogger->log(spdlog::source_loc{ _file, static_cast<int>(_line), _function },static_cast<spdlog::level::level_enum>(_level), _message, args);
		}
	}
	else
	{
		OutputDebugStringA(_message);
	}
}

//ModBusFunctionChecker::ModBusFunctionChecker(const char* _file, const char* _function) : m_fileName(nullptr), m_functionName(nullptr)
//{
//	if (ModBusLogger::getInstance().useDetailDebugLogging())
//	{
//		m_fileName = _file;
//		m_functionName = _function;
//	}
//}
//
//ModBusFunctionChecker::~ModBusFunctionChecker()
//{
//	if (ModBusLogger::getInstance().useDetailDebugLogging())
//	{
//		if ((nullptr != m_fileName) && (nullptr != m_functionName))
//		{
//			char logMessage[2048] = { static_cast<char>(0), };
//			sprintf(logMessage, "Function Exit - %s, %s", m_fileName, m_functionName);
//			ModBusLogger::getInstance().printLog(ecModBusLevelType::LOG_LEVEL_INFO, logMessage);
//		}
//	}
//}
//
//void ModBusFunctionChecker::writeLog()
//{
//	if (ModBusLogger::getInstance().useDetailDebugLogging())
//	{
//		if ((nullptr != m_fileName) && (nullptr != m_functionName))
//		{
//			char logMessage[2048] = { static_cast<char>(0), };
//			sprintf(logMessage, "Function Entry - %s, %s", m_fileName, m_functionName);
//			ModBusLogger::getInstance().printLog(ecModBusLevelType::LOG_LEVEL_INFO, logMessage);
//		}
//	}
//}
//

