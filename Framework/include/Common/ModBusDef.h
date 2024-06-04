#pragma once
#include<Core/pch.h>

#define MODBUS_FPS 85
#define MODBUS_MAIN_DELAYTIME 1/MODBUS_FPS

std::string convertReceiverIdToString(const ecReceiverId& _receiverId)
{
	std::string result = "";
	switch ((int)_receiverId)
	{
	case (int)ecReceiverId::Service:
		result = "Service";
		break;
	case (int)ecReceiverId::Screen:
		result = "Screen";
		break;
	case (int)ecReceiverId::Scene:
		result = "Scene";
		break;
	default:
		qDebug() << "ReceiverId is None or not supported";
		break;
	}

	return result;
}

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

enum class ecEventRun
{
	None = -1,
	AddBack,
	AddFront,
	RunNow,
	SingleShot
};
