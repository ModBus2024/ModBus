#pragma once
#include<Core/pch.h>

class MOD_API ModBusResource
{
public:
	virtual ~ModBusResource() = default;
	static ModBusResource* getInstance();
	bool onInitialize(const std::string& _rootPath);

	std::string getMainBGPath() const;
	void setMainBGPath(const std::string& _filePath);
	
	std::string getCSSCardTCPPath() const;
	void setCSSCardTCPPath(const std::string& _filepath);

private:
	ModBusResource();
	static ModBusResource* m_pInstance;
	std::string m_Resource_Path;

private:
	// Background paths
	std::string m_BG_Main_Path;
	
private:
	// CSS paths
	std::string m_CSS_Card_TCP_Path;
};