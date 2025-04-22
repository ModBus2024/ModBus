#pragma once

#include<Core/pch.h>
#include<ModBusConnectType.h>

class IConnectEngineListener {
public:
    virtual ~IConnectEngineListener() = default;

    virtual void onConnectStatusChanged(const ModBusDeviceInfo& deviceInfo, const bool& status) = 0;

    virtual void onCreateConnectionResponse(const ModBusConnectionInfo& connInfo) = 0;
};
