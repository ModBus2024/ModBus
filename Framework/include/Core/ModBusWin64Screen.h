#pragma once
#include<Core/ModBusScreen.h>

class MOD_API ModBusWin64Screen : public ModBusScreen
{
public:
	ModBusWin64Screen(const SCREEN_SIZE& _size);
	virtual ~ModBusWin64Screen() = default;
	MOD_FORCE_INLINE virtual SCREEN_SIZE getScreenSize() override;
	virtual bool onInitialize(ModBusSceneController* _externalSceneController = nullptr) override;
	virtual void onFinalize() override;
	virtual void onUpdate() override;
	virtual void dispatchEvent(ModBusEventBase* _event) override;

	/* These methods will be implement later */
	//bool isExistedInSceneStack(const ecSceneId& _sceneId) override;
	//bool isExistedInPopupStack(const ecSceneId& _popupId) override;
	//ecSceneId getCurrentTopSceneId() override;
	//ecSceneId getCurrentBackSceneId() override;
	//ecSceneId getCurrentTopPopupId() override;

	// This function is for TCPWindow & SerialWindow
	//int getShowTabMenuDepth() override;

protected:
	virtual	void dispatchMethodEvent(ModBusMethodEvent* _methodEvent) override;
};
