#pragma once
#include<Core/pch.h>

/*
	This header file contain all dataType belong to ModbusConnect
*/

enum class ecConnectActionID
{
	None = -1,
	MAX
};

struct ModBusDeviceInfo
{
	std::string name{""};
};

struct ModBusConnectionInfo
{
	std::string id{""};
};

struct EDeviceInfo
{
	std::string name{""};
};

struct EConnectionInfo
{
	std::string id{""};
};
