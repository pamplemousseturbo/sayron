#pragma once

#include <QFrame>

#include "../models/ClientInfo.h"

class QLabel;
class QMouseEvent;
class QWidget;

class ClientWidget : public QFrame {
    Q_OBJECT
public:
    explicit ClientWidget(const ClientInfo& info, QWidget* parent = nullptr);

    void updateInfo(const ClientInfo& info);
    QString getClientId() const;
    const ClientInfo& clientInfo() const;
    void setSelected(bool selected);

protected:
    void mousePressEvent(QMouseEvent* event) override;

signals:
    void clicked(const QString& clientId);

private:
    void setupUi();
    void updateStyle();

    ClientInfo m_info;
    bool m_selected = false;
    QLabel* m_nameLabel = nullptr;
    QLabel* m_ipLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QLabel* m_previewLabel = nullptr;
    QWidget* m_previewWidget = nullptr;
};
