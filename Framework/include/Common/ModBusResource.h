#pragma once
#include<Core/pch.h>

/* Image path */
const std::string g_sPathToMainBG = "\\Image\\Background\\frame-main-context1.png";

/* CSS format path */
const std::string g_sPathToTCPCardFormat = "\\StyleSheet\\Card\\card-TCP.css";
const std::string g_sPathToMainWindowFormat = "\\StyleSheet\\Window\\main-window.css";
const std::string g_sPathToMainWindowButtonNext = "\\StyleSheet\\Button\\Main_Window_Next_Next_Button.css";

enum class ecComponentType;
enum MOD_ERROR;
class MOD_API ModBusResource
{
public:
	virtual ~ModBusResource() = default;
	static ModBusResource* getInstance();
	bool onInitialize(const std::string& _rootPath);

	MOD_FORCE_INLINE std::string getResourcePath() { return m_Resource_Path; }

	// Get image path of widget
	MOD_ERROR getImagePath(const std::string&, const ecComponentType&, std::string*);
	MOD_ERROR getStylePath(const std::string&, const ecComponentType&, std::string&);

private:
	ModBusResource();
	static ModBusResource* m_pInstance;
	std::string m_Resource_Path;
};