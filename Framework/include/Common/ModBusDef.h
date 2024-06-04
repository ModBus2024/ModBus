#pragma once
#include<Core/pch.h>

#define MODBUS_FPS 85
#define MODBUS_MAIN_DELAYTIME 1/MODBUS_FPS

enum class ecMethodId
{
	None = -1,
	Read_VoltAmpeValue,
	Read_RegisterAddress,
	Read_RegisterName
};

enum class ecReceiverId
{
	None = -1,
	Screen,
	Scene,
	Service
};
