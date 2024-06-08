#pragma once
#include<Core/pch.h>
#include<Common/ModBusDef.h>

class MOD_API ModBusEnumDeclare
{
public:
	virtual ~ModBusEnumDeclare() = default;
	static ModBusEnumDeclare* getInstance();
	
public:
	bool onInitialize();
	bool initializeSceneId();
	bool initializeMethodId();
	std::string convertToSceneString(const ecSceneId& _sceneId);
	ecSceneId convertToSceneId(std::string _sceneString);
	std::string convertToMethodString(const ecMethodId& _methodId);
	ecMethodId convertToMethodId(const std::string& _methodString);

protected:
	std::unordered_map<ecSceneId, std::string> m_mapSceneString;
	std::unordered_map<std::string, ecSceneId> m_mapSceneId;
	std::unordered_map<ecMethodId, std::string> m_mapMethodString;
	std::unordered_map<std::string, ecMethodId> m_mapMethodId;

private:
	static ModBusEnumDeclare* m_pInstance;
	ModBusEnumDeclare();
};