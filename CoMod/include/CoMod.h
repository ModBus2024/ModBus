#pragma once
#include<Core/pch.h>

namespace CoMod
{
	namespace Algorithm
	{
		namespace Common
		{
			double stringToNumber(const std::string&);
			std::vector<std::string> spitString(const std::string&, const char&);
			void replaceSubString(std::string&, const std::string&, const std::string&);

			// This function is used for linear-gradient degree
			std::string angleToCoordinate(const std::string&);
		}
	}
}