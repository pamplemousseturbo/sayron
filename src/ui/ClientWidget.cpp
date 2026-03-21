#include "ClientWidget.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QStyle>
#include <QVBoxLayout>
#include <QWidget>

ClientWidget::ClientWidget(const ClientInfo& info, QWidget* parent)
    : QFrame(parent), m_info(info) {
    setupUi();
    updateInfo(info);
}

void ClientWidget::setupUi() {
    setObjectName("clientCard");
    setFixedSize(258, 198);
    setCursor(Qt::PointingHandCursor);
    setFrameShape(QFrame::NoFrame);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(16, 16, 16, 16);
    rootLayout->setSpacing(12);

    m_previewWidget = new QWidget(this);
    m_previewWidget->setObjectName("previewPanel");
    m_previewWidget->setMinimumHeight(116);

    auto* previewLayout = new QVBoxLayout(m_previewWidget);
    previewLayout->setContentsMargins(14, 14, 14, 14);
    previewLayout->setSpacing(4);

    auto* liveTag = new QLabel(tr("LIVE FEED"), m_previewWidget);
    liveTag->setObjectName("liveTag");

    m_previewLabel = new QLabel(tr("Preview unavailable"), m_previewWidget);
    m_previewLabel->setObjectName("previewLabel");
    m_previewLabel->setWordWrap(true);
    m_previewLabel->setAlignment(Qt::AlignLeft | Qt::AlignBottom);

    previewLayout->addWidget(liveTag, 0, Qt::AlignLeft);
    previewLayout->addStretch();
    previewLayout->addWidget(m_previewLabel);

    auto* titleRow = new QHBoxLayout();
    titleRow->setContentsMargins(0, 0, 0, 0);
    titleRow->setSpacing(8);

    m_nameLabel = new QLabel(this);
    m_nameLabel->setObjectName("titleLabel");

    m_statusLabel = new QLabel(this);
    m_statusLabel->setObjectName("statusBadge");
    m_statusLabel->setAlignment(Qt::AlignCenter);

    titleRow->addWidget(m_nameLabel, 1);
    titleRow->addWidget(m_statusLabel, 0, Qt::AlignRight);

    m_ipLabel = new QLabel(this);
    m_ipLabel->setObjectName("ipLabel");

    rootLayout->addWidget(m_previewWidget);
    rootLayout->addLayout(titleRow);
    rootLayout->addWidget(m_ipLabel);

    setStyleSheet(QStringLiteral(
        "QFrame#clientCard {"
        "  background: #151b23;"
        "  border: 1px solid #273240;"
        "  border-radius: 20px;"
        "}"
        "QFrame#clientCard[selected='true'] {"
        "  background: #182335;"
        "  border: 1px solid #66a4ff;"
        "}"
        "QWidget#previewPanel {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #24374d, stop:1 #101720);"
        "  border: 1px solid #32465c;"
        "  border-radius: 14px;"
        "}"
        "QWidget#previewPanel[online='false'] {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #3e322a, stop:1 #1b1713);"
        "  border: 1px solid #594739;"
        "}"
        "QLabel#liveTag {"
        "  background: rgba(12, 18, 27, 0.52);"
        "  color: #8cc7ff;"
        "  border-radius: 8px;"
        "  padding: 4px 8px;"
        "  font-size: 10px;"
        "  font-weight: 700;"
        "}"
        "QLabel#previewLabel {"
        "  color: #eef5ff;"
        "  background: transparent;"
        "  font-size: 14px;"
        "  font-weight: 600;"
        "}"
        "QLabel#titleLabel {"
        "  color: #f7fbff;"
        "  background: transparent;"
        "  font-size: 16px;"
        "  font-weight: 700;"
        "}"
        "QLabel#ipLabel {"
        "  color: #8fa1b4;"
        "  background: transparent;"
        "  font-size: 12px;"
        "}"
        "QLabel#statusBadge {"
        "  background: #183b2f;"
        "  color: #7fe5b8;"
        "  border-radius: 10px;"
        "  padding: 4px 10px;"
        "  font-size: 11px;"
        "  font-weight: 700;"
        "}"
        "QLabel#statusBadge[online='false'] {"
        "  background: #412d1b;"
        "  color: #ffc68b;"
        "}"
    ));
}

void ClientWidget::updateInfo(const ClientInfo& info) {
    m_info = info;
    m_nameLabel->setText(info.name);
    m_ipLabel->setText(info.ipAddress);
    m_previewLabel->setText(info.isOnline ? tr("Preview ready\n%1").arg(info.name)
                                          : tr("Station offline\nReconnect required"));
    updateStyle();
}

QString ClientWidget::getClientId() const {
    return m_info.id;
}

const ClientInfo& ClientWidget::clientInfo() const {
    return m_info;
}

void ClientWidget::setSelected(bool selected) {
    m_selected = selected;
    updateStyle();
}

void ClientWidget::updateStyle() {
    setProperty("selected", m_selected);
    m_previewWidget->setProperty("online", m_info.isOnline);
    m_statusLabel->setProperty("online", m_info.isOnline);
    m_statusLabel->setText(m_info.isOnline ? tr("Online") : tr("Offline"));

    style()->unpolish(this);
    style()->polish(this);
    m_previewWidget->style()->unpolish(m_previewWidget);
    m_previewWidget->style()->polish(m_previewWidget);
    m_statusLabel->style()->unpolish(m_statusLabel);
    m_statusLabel->style()->polish(m_statusLabel);
    update();
}

void ClientWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        emit clicked(m_info.id);
    }

    QFrame::mousePressEvent(event);
}
