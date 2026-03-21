#pragma once

#include <QString>

struct ClientInfo {
    QString id;
    QString name;
    QString ipAddress;
    bool isOnline = false;
};
