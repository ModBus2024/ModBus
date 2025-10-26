#include<CoMod.h>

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
			int32_t generateTemporaryTimerId(const int32_t& _nBaseId)
			{
				/* This algorithm function need mutex to prevent data races */
                std::lock_guard<std::mutex> lock(generateIdLock);
                static int32_t nId = 1;
                int32_t nRes = 0;
                if (!qReusedId.empty())
                {
					// Reuse an available id (FIFO).
                    nRes = qReusedId.front();
                    qReusedId.pop();
                }
                else
                {
                    // Generate new Id by current nId + nBaseId
                    nRes = nId + _nBaseId;
                    // Monotonic increase nId
                    nId++;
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
