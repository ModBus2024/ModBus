#include<CoMod.h>

namespace CoMod
{
	namespace Algorithm
	{
		namespace Common
		{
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
		}
	}
}
