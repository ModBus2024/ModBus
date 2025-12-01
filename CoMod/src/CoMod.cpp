#include<CoMod.h>
#include<Common/ModBusDef.h>
#include<Common/ModBusLoggerDef.h>

namespace CoMod
{
	namespace Algorithm
	{
		namespace Common
		{
			double stringToNumber(const std::string& _originString)
			{
				return std::stod(_originString.substr(0, _originString.find_first_not_of("0123456789.")));
			}

			std::vector<std::string> spitString(const std::string& _str, const char& _delimiter)
			{
				std::stringstream ss(_str);
				std::vector<std::string> result;
				std::string token = "";

				while (std::getline(ss, token, _delimiter))
				{
					result.emplace_back(QString(token.c_str()).trimmed().toStdString());
				}

				return result;
			}

			void replaceSubString(std::string& _originString, const std::string& _oldString, const std::string& _newString)
			{
				int nPos = 0;
				while (true)
				{
					nPos = _originString.find(_oldString, nPos);
					if (std::string::npos == nPos)
					{
						break;
					}
					_originString.replace(nPos, _oldString.length(), _newString);
					nPos += _oldString.length();
				}
			}

			std::string angleToCoordinate(const std::string& _angleStr)
			{
				// Init coordinate points
				double x1 = 0, y1 = 0, x2 = 0, y2 = 0;
                double angle = stringToNumber(_angleStr) * (3.14 / 180.0);
				std::stringstream result;

				// Calculate coordinate
				x1 = 0.5 + 0.5 * std::cos(angle);
				y1 = 0.5 - 0.5 * std::sin(angle);
				x2 = 0.5 - 0.5 * std::cos(angle);
				y2 = 0.5 + 0.5 * std::sin(angle);

				result	<< "x1:" << std::to_string(x1) << ", y1:" << std::to_string(y1) 
						<< ", x2:" << std::to_string(x2) << ", y2:" << std::to_string(y2);

				return result.str();
			}
		}

		namespace Timer
		{
            /*
             * Free Timer Id collection -> Id that contained in this collection is free to reuse. 
            */
            std::queue<int32_t> qReusedId;
            std::mutex generateIdLock;
			int32_t generateTemporaryTimerId()
			{
				/* This algorithm function need mutex to prevent data races */
                std::lock_guard<std::mutex> lock(generateIdLock);
                static int32_t nId = 1;
				// vu.chu: Default value is -1
                int32_t nRes = -1;
                if (!qReusedId.empty())
                {
					// Dequeue an available id (FIFO) and Reuse it
                    nRes = qReusedId.front();
                    qReusedId.pop();
                }
                else
                {
					// vu.chu: Check if it is possible to generate new Id
					if (nId < (INT32_MAX - static_cast<int32_t>(ecModBusTimerId::MAX)))
					{
						// Generate new Id by current nId + nBaseId
						nRes = nId + static_cast<int32_t>(ecModBusTimerId::MAX);
						// Monotonic increase nId
						nId++;
					}
					else MODBUSLOG_WARNING("New Temporary TimerId reached INT32_MAX: %d! Not generate new Id and RETURN -1!", INT32_MAX);
                }

                return nRes;
			}

			void enqueueTimerId(const int32_t& _timerId)
			{
				std::lock_guard<std::mutex> lock(generateIdLock);
				qReusedId.emplace(_timerId);
			}
		}
	}
}
