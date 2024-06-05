#pragma once
#include<Common/ModBusDef.h>
#include<Event/ModBusEventReceiver.h>

/*
	These classes need to be defined! - Chu Quoc Vu noted
*/
class ModBusSceneController;
class ModBusPopupController;
class ModBusMethod;
class ModBusTabMenu;
class ModBusScreen : public IModBusEventReceiver
{
public:
	ModBusScreen(const SCREEN_SIZE& _size);
	virtual ~ModBusScreen();

	virtual bool onInitialize(ModBusSceneController* _externalSceneController = nullptr);
	virtual void onFinalize();
	virtual SCREEN_SIZE getScreenSize();

	virtual void onUpdate();
	virtual void dispatchEvent(ModBusEventBase* _event) override;

	bool isExistedInSceneStack(const ecSceneId& _sceneId);
	bool isExistedInPopupStack(const ecSceneId& _popupId);
	ecSceneId getCurrentTopSceneId();
	ecSceneId getCurrentBackSceneId();
	ecSceneId getCurrentTopPopupId();

	// This function is for TCPWindow & SerialWindow
	int getShowTabMenuDepth();

protected:
	ModBusMethod* m_pModBusMethod;
	ModBusSceneController* m_pSceneController;
	ModBusPopupController* m_pPopupController;
	ModBusTabMenu* m_pTabMenu;

	bool m_bDisplayStatus;
	bool m_bPlayingAnimation;
	bool m_bCurrentLocalPopupState;
};