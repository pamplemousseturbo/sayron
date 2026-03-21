#pragma once

#include <QObject>
#include <QVector>
#include "models/ClientInfo.h"

class ClientManager : public QObject {
    Q_OBJECT
public:
    explicit ClientManager(QObject* parent = nullptr);

    void addDummyClients(); // For testing
    
    QVector<ClientInfo> getClients() const;

signals:
    void clientAdded(const ClientInfo& client);
    void clientRemoved(const QString& clientId);
    void clientUpdated(const ClientInfo& client);

private:
    QVector<ClientInfo> m_clients;
};
