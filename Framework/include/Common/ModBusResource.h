#pragma once
#include<Core/pch.h>

class MOD_API ModBusResource
{
public:
	virtual ~ModBusResource() = default;
	static ModBusResource* getInstance();
	bool onInitialize(const std::string& _arg);

	std::string getMainBGPath();
	void setMainBGPath(const std::string& _filePath);

private:
	ModBusResource() = default;
	static ModBusResource* m_pInstance;
	std::string m_Resource_Path;
	std::string m_BG_Main_Path;
};