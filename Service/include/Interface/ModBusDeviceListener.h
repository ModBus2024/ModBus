#pragma once
#include<Core/pch.h>
#include<ModBusConnectType.h>

class IModBusDeviceListener {
public:
    virtual ~IModBusDeviceListener() = default;

    virtual void onConnectStatusChanged(const EDeviceInfo&, const bool&) = 0;
    virtual void onCreateConnectionResponse(const EConnectionInfo&) = 0;
};
