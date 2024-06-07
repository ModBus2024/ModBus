#pragma once
#include<Common/ModBusDef.h>
#include<Event/ModBusEventReceiver.h>

/*
	These classes need to be defined! - Chu Quoc Vu noted
*/
class IModBusCreator;
class ModBusSceneController;
class ModBusPopupController;
class ModBusMethod;
class ModBusMethodEvent;
class MOD_API ModBusScreen : public IModBusEventReceiver
{
public:
	friend class ModBusMethodBase;
	ModBusScreen(const SCREEN_SIZE& _size);
	MOD_FORCE_INLINE virtual SCREEN_SIZE getScreenSize() = 0;
	virtual ~ModBusScreen() = default;
	virtual bool onInitialize(ModBusSceneController* _externalSceneController = nullptr) = 0;
	virtual void onFinalize() = 0;
	virtual void onUpdate() = 0;
	virtual void dispatchEvent(ModBusEventBase* _event) = 0;

	/* These methods will be implement later */
	//bool isExistedInSceneStack(const ecSceneId& _sceneId) = 0;
	//bool isExistedInPopupStack(const ecSceneId& _popupId) = 0;
	//ecSceneId getCurrentTopSceneId() = 0;
	//ecSceneId getCurrentBackSceneId() = 0;
	//ecSceneId getCurrentTopPopupId() = 0;

	// This function is for TCPWindow & SerialWindow
	//int getShowTabMenuDepth() = 0;

protected:
	virtual	void dispatchMethodEvent(ModBusMethodEvent* _methodEvent) = 0;

protected:
	SCREEN_SIZE m_nScreenSize;
	ModBusMethod* m_pModBusMethod;
	//ModBusSceneController* m_pSceneController;
	//ModBusPopupController* m_pPopupController;
	//bool m_bDisplayStatus;
	//bool m_bPlayingAnimation;
	//bool m_bCurrentLocalPopupState;
};

extern ModBusScreen* g_pScreen;