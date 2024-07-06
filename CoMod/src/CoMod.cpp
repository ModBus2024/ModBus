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
		}
	}
}
