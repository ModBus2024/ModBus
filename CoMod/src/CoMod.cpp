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
	}
}
