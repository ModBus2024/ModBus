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
class ModBusTabMenu;
class ModBusMethodEvent;
class MOD_API ModBusScreen : public IModBusEventReceiver
{
public:
	friend class ModBusMethodBase;
	ModBusScreen(const SCREEN_SIZE& _size);
	MOD_FORCE_INLINE virtual SCREEN_SIZE getScreenSize();
	virtual ~ModBusScreen() = default;
	virtual bool onInitialize(ModBusSceneController* _externalSceneController = nullptr);
	virtual void onFinalize();
	virtual void onUpdate();
	virtual void dispatchEvent(ModBusEventBase* _event) override;

	/* These methods will be implement later */
	//bool isExistedInSceneStack(const ecSceneId& _sceneId);
	//bool isExistedInPopupStack(const ecSceneId& _popupId);
	//ecSceneId getCurrentTopSceneId();
	//ecSceneId getCurrentBackSceneId();
	//ecSceneId getCurrentTopPopupId();

	// This function is for TCPWindow & SerialWindow
	//int getShowTabMenuDepth();

protected:
	virtual void dispatcheMethodEvent(ModBusMethodEvent* _methodEvent);

protected:
	SCREEN_SIZE m_nScreenSize;
	ModBusMethod* m_pModBusMethod;
	//ModBusSceneController* m_pSceneController;
	//ModBusPopupController* m_pPopupController;
	//ModBusTabMenu* m_pTabMenu;
	//bool m_bDisplayStatus;
	//bool m_bPlayingAnimation;
	//bool m_bCurrentLocalPopupState;
};