#pragma once

#include<Core/pch.h>
#include<ModBusConnectType.h>

class IConnectEngineListener {
public:
    virtual ~IConnectEngineListener() = default;

    virtual void onConnectStatusChanged(const ModBusDeviceInfo&, const bool&) = 0;

    virtual void onCreateConnectionResponse(const ModBusConnectionInfo&) = 0;
};
