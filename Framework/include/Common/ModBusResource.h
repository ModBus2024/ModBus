#pragma once
#include<Core/pch.h>

class MOD_API ModBusResource
{
public:
	virtual ~ModBusResource() = default;
	static ModBusResource* getInstance();
	bool onInitialize(const std::string& _arg);

	MOD_FORCE_INLINE std::string getMainBGPath() const;
	MOD_FORCE_INLINE void setMainBGPath(const std::string& _filePath);

private:
	ModBusResource() = default;
	static ModBusResource* m_pInstance;
	std::string m_Resource_Path;
	std::string m_BG_Main_Path;
};