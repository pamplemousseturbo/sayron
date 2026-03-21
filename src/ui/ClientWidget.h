#pragma once

#include <QWidget>
#include <QLabel>
#include "../models/ClientInfo.h"

class ClientWidget : public QWidget {
    Q_OBJECT
public:
    explicit ClientWidget(const ClientInfo& info, QWidget* parent = nullptr);
    
    void updateInfo(const ClientInfo& info);
    QString getClientId() const;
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
    QLabel* m_nameLabel;
    QLabel* m_ipLabel;
    QWidget* m_previewWidget;
};
