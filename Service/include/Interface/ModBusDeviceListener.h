#pragma once
#include<Core/pch.h>
#include<ModBusConnectType.h>

class IModBusDeviceListener {
public:
    virtual ~IModBusDeviceListener() = default;

    virtual void onConnectStatusChanged(const EDeviceInfo& deviceInfo, const bool& status) = 0;
    virtual void onCreateConnectionResponse(const EConnectionInfo& connInfo) = 0;
};
