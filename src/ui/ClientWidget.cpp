#include "ClientWidget.h"
#include <QVBoxLayout>
#include <QMouseEvent>
#include <QPalette>

ClientWidget::ClientWidget(const ClientInfo& info, QWidget* parent)
    : QWidget(parent), m_info(info) {
    setupUi();
    updateInfo(info);
}

void ClientWidget::setupUi() {
    setFixedSize(200, 150);
    
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(240, 240, 240));
    setPalette(pal);
    
    QVBoxLayout* layout = new QVBoxLayout(this);
    
    m_nameLabel = new QLabel(this);
    m_nameLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    
    m_ipLabel = new QLabel(this);
    m_ipLabel->setStyleSheet("color: gray;");
    
    m_previewWidget = new QWidget(this);
    m_previewWidget->setStyleSheet("background-color: black; margin: 5px;");
    
    layout->addWidget(m_nameLabel);
    layout->addWidget(m_ipLabel);
    layout->addWidget(m_previewWidget, 1);
    
    setLayout(layout);
}

void ClientWidget::updateInfo(const ClientInfo& info) {
    m_info = info;
    m_nameLabel->setText(info.name);
    m_ipLabel->setText(info.ipAddress);
    updateStyle();
}

QString ClientWidget::getClientId() const {
    return m_info.id;
}

void ClientWidget::setSelected(bool selected) {
    m_selected = selected;
    updateStyle();
}

void ClientWidget::updateStyle() {
    if (m_selected) {
        setStyleSheet("ClientWidget { border: 3px solid blue; border-radius: 5px; background-color: #e0f0ff; }");
    } else if (m_info.isOnline) {
        setStyleSheet("ClientWidget { border: 2px solid green; border-radius: 5px; background-color: #ffffff; }");
    } else {
        setStyleSheet("ClientWidget { border: 2px solid red; border-radius: 5px; background-color: #ffeeee; }");
    }
}

void ClientWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        emit clicked(m_info.id);
    }
    QWidget::mousePressEvent(event);
}
