#include "ClientManager.h"

ClientManager::ClientManager(QObject* parent) : QObject(parent) {
}

void ClientManager::addDummyClients() {
    m_clients.clear();

    for (int i = 1; i <= 12; ++i) {
        ClientInfo client;
        client.id = QString("client_%1").arg(i);
        client.name = QString("Station %1").arg(i, 2, 10, QChar('0'));
        client.ipAddress = QString("192.168.1.%1").arg(100 + i);
        client.isOnline = (i % 4 != 0);
        
        m_clients.append(client);
        emit clientAdded(client);
    }
}

QVector<ClientInfo> ClientManager::getClients() const {
    return m_clients;
}
