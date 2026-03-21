#include "MainWindow.h"

#include "ClientWidget.h"

#include <QAction>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QShowEvent>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>
#include <utility>

namespace {

enum class ActionGlyph {
    Screen,
    Command,
    Capture
};

QIcon makeActionIcon(ActionGlyph glyph) {
    QPixmap pixmap(18, 18);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    switch (glyph) {
    case ActionGlyph::Screen:
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#55c7ff"));
        painter.drawRoundedRect(QRectF(2.0, 2.5, 14.0, 9.0), 1.3, 1.3);
        painter.setBrush(QColor("#b9efff"));
        painter.drawRect(QRectF(3.0, 3.5, 12.0, 7.0));
        painter.setBrush(QColor("#8fa4b5"));
        painter.drawRect(QRectF(7.0, 12.0, 4.0, 1.5));
        painter.drawRoundedRect(QRectF(5.5, 14.0, 7.0, 1.2), 0.6, 0.6);
        break;
    case ActionGlyph::Command:
        painter.setPen(QPen(QColor("#75a9ff"), 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(QPointF(3.5, 9.0), QPointF(7.4, 5.2));
        painter.drawLine(QPointF(3.5, 9.0), QPointF(7.4, 12.8));
        painter.drawLine(QPointF(9.5, 12.5), QPointF(14.2, 12.5));
        break;
    case ActionGlyph::Capture:
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#7d8b97"));
        painter.drawRoundedRect(QRectF(2.0, 5.5, 14.0, 8.5), 1.6, 1.6);
        painter.setBrush(QColor("#a2adb7"));
        painter.drawRoundedRect(QRectF(5.0, 3.8, 3.5, 2.0), 0.7, 0.7);
        painter.setBrush(QColor("#d7dee4"));
        painter.drawEllipse(QRectF(6.0, 7.0, 5.0, 5.0));
        painter.setBrush(QColor("#56616c"));
        painter.drawEllipse(QRectF(7.2, 8.2, 2.6, 2.6));
        break;
    }

    return QIcon(pixmap);
}

}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_clientManager(new ClientManager(this)) {
    setupUi();

    connect(m_clientManager, &ClientManager::clientAdded, this, &MainWindow::onClientAdded);
    connect(m_clientManager, &ClientManager::clientRemoved, this, &MainWindow::onClientRemoved);
    connect(m_clientManager, &ClientManager::clientUpdated, this, &MainWindow::onClientUpdated);

    m_clientManager->addDummyClients();
    updateSummaryCards();
    updateDetailPanel();
}

void MainWindow::setupUi() {
    setWindowTitle("Sayron");
    resize(1440, 900);
    setObjectName("mainWindow");

    setStyleSheet(QStringLiteral(
        "QMainWindow#mainWindow { background: #0d1117; }"
        "QWidget#centralCanvas { background: #0d1117; }"
        "QToolBar {"
        "  background: #0f141b;"
        "  border: none;"
        "  border-bottom: 1px solid #1c2633;"
        "  spacing: 10px;"
        "  padding: 14px 24px 12px 24px;"
        "}"
        "QToolButton {"
        "  background: #151c25;"
        "  color: #edf4fb;"
        "  border: 1px solid #233043;"
        "  border-radius: 14px;"
        "  padding: 10px 16px;"
        "  font-size: 13px;"
        "  font-weight: 600;"
        "}"
        "QToolButton:hover { background: #1a2230; border-color: #334560; }"
        "QToolButton:pressed { background: #121925; }"
        "QFrame#heroCard {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #15283d, stop:1 #101722);"
        "  border: 1px solid #223145;"
        "  border-radius: 26px;"
        "}"
        "QFrame#metricCard {"
        "  background: #131a24;"
        "  border: 1px solid #1f2b3b;"
        "  border-radius: 18px;"
        "}"
        "QFrame#detailPanel {"
        "  background: #121821;"
        "  border: 1px solid #202c3a;"
        "  border-radius: 24px;"
        "}"
        "QFrame#detailPreview {"
        "  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #203449, stop:1 #101822);"
        "  border: 1px solid #31445a;"
        "  border-radius: 18px;"
        "}"
        "QLabel#heroTitle { color: #f5f9ff; font-size: 30px; font-weight: 700; }"
        "QLabel#heroSubtitle { color: #9aacc0; font-size: 14px; }"
        "QLabel#metricTitle { color: #7f93a8; font-size: 11px; font-weight: 700; }"
        "QLabel#metricValue { color: #f5f9ff; font-size: 26px; font-weight: 700; }"
        "QLabel#sectionTitle { color: #edf4fb; font-size: 20px; font-weight: 700; }"
        "QLabel#detailTitle { color: #f6fbff; font-size: 22px; font-weight: 700; }"
        "QLabel#detailMeta { color: #91a2b6; font-size: 13px; }"
        "QLabel#detailStatus {"
        "  background: #17392d;"
        "  color: #7fe1b7;"
        "  border-radius: 12px;"
        "  padding: 6px 10px;"
        "  font-size: 12px;"
        "  font-weight: 700;"
        "}"
        "QLabel#detailStatus[offline='true'] {"
        "  background: #402d1b;"
        "  color: #ffcb93;"
        "}"
        "QLabel#detailPreviewLabel {"
        "  background: transparent;"
        "  color: #eef5ff;"
        "  font-size: 24px;"
        "  font-weight: 700;"
        "}"
        "QPushButton {"
        "  background: #171f2a;"
        "  color: #edf4fb;"
        "  border: 1px solid #263446;"
        "  border-radius: 14px;"
        "  padding: 12px 14px;"
        "  font-size: 13px;"
        "  font-weight: 600;"
        "  text-align: left;"
        "}"
        "QPushButton:hover { background: #1d2634; border-color: #355070; }"
        "QPushButton:pressed { background: #111823; }"
        "QPushButton:disabled { color: #607286; border-color: #1a2430; background: #10151c; }"
        "QScrollArea { border: none; background: transparent; }"
        "QScrollBar:vertical { background: #10151c; width: 10px; margin: 4px; }"
        "QScrollBar::handle:vertical { background: #314055; border-radius: 5px; min-height: 40px; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QStatusBar {"
        "  background: #0f141b;"
        "  color: #90a0b4;"
        "  border-top: 1px solid #1b2430;"
        "}"
    ));

    setupToolbar();
    setupStatusBar();

    auto* centralCanvas = new QWidget(this);
    centralCanvas->setObjectName("centralCanvas");
    auto* rootLayout = new QHBoxLayout(centralCanvas);
    rootLayout->setContentsMargins(24, 24, 24, 24);
    rootLayout->setSpacing(24);

    auto* leftColumn = new QWidget(centralCanvas);
    auto* leftLayout = new QVBoxLayout(leftColumn);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(24);

    auto* heroCard = new QFrame(leftColumn);
    heroCard->setObjectName("heroCard");
    auto* heroLayout = new QVBoxLayout(heroCard);
    heroLayout->setContentsMargins(26, 24, 26, 24);
    heroLayout->setSpacing(18);

    auto* heroTitle = new QLabel(tr("Classroom Overview"), heroCard);
    heroTitle->setObjectName("heroTitle");

    m_subtitleLabel = new QLabel(tr("Monitor activity, inspect stations, and keep the lab under control."), heroCard);
    m_subtitleLabel->setObjectName("heroSubtitle");
    m_subtitleLabel->setWordWrap(true);

    auto* metricsLayout = new QHBoxLayout();
    metricsLayout->setSpacing(14);
    metricsLayout->addWidget(createMetricCard(tr("ONLINE"), m_onlineCountLabel));
    metricsLayout->addWidget(createMetricCard(tr("OFFLINE"), m_offlineCountLabel));
    metricsLayout->addWidget(createMetricCard(tr("SELECTED"), m_selectedCountLabel));

    heroLayout->addWidget(heroTitle);
    heroLayout->addWidget(m_subtitleLabel);
    heroLayout->addLayout(metricsLayout);

    auto* stationsTitle = new QLabel(tr("Managed Stations"), leftColumn);
    stationsTitle->setObjectName("sectionTitle");

    m_scrollArea = new QScrollArea(leftColumn);
    m_scrollArea->setWidgetResizable(true);

    m_gridLayoutWidget = new QWidget();
    auto* gridHostLayout = new QVBoxLayout(m_gridLayoutWidget);
    gridHostLayout->setContentsMargins(0, 0, 0, 0);
    gridHostLayout->setSpacing(0);

    auto* gridContainer = new QWidget(m_gridLayoutWidget);
    m_gridLayout = new QGridLayout(gridContainer);
    m_gridLayout->setContentsMargins(0, 0, 0, 0);
    m_gridLayout->setHorizontalSpacing(18);
    m_gridLayout->setVerticalSpacing(18);
    m_gridLayout->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    gridHostLayout->addWidget(gridContainer, 0, Qt::AlignTop);
    gridHostLayout->addStretch();
    m_scrollArea->setWidget(m_gridLayoutWidget);

    leftLayout->addWidget(heroCard);
    leftLayout->addWidget(stationsTitle);
    leftLayout->addWidget(m_scrollArea, 1);

    auto* detailPanel = new QFrame(centralCanvas);
    detailPanel->setObjectName("detailPanel");
    detailPanel->setFixedWidth(320);
    auto* detailLayout = new QVBoxLayout(detailPanel);
    detailLayout->setContentsMargins(24, 24, 24, 24);
    detailLayout->setSpacing(18);

    auto* detailHeading = new QLabel(tr("Station Detail"), detailPanel);
    detailHeading->setObjectName("sectionTitle");

    m_detailNameLabel = new QLabel(tr("Select a station"), detailPanel);
    m_detailNameLabel->setObjectName("detailTitle");

    m_detailMetaLabel = new QLabel(tr("Choose a card from the grid to inspect it."), detailPanel);
    m_detailMetaLabel->setObjectName("detailMeta");
    m_detailMetaLabel->setWordWrap(true);

    m_detailStatusLabel = new QLabel(tr("No selection"), detailPanel);
    m_detailStatusLabel->setObjectName("detailStatus");
    m_detailStatusLabel->setAlignment(Qt::AlignCenter);

    auto* previewFrame = new QFrame(detailPanel);
    previewFrame->setObjectName("detailPreview");
    auto* previewFrameLayout = new QVBoxLayout(previewFrame);
    previewFrameLayout->setContentsMargins(20, 20, 20, 20);
    previewFrameLayout->setSpacing(10);

    auto* previewTag = new QLabel(tr("FOCUSED PREVIEW"), previewFrame);
    previewTag->setObjectName("metricTitle");

    m_detailPreviewLabel = new QLabel(tr("Nothing selected"), previewFrame);
    m_detailPreviewLabel->setObjectName("detailPreviewLabel");
    m_detailPreviewLabel->setWordWrap(true);
    m_detailPreviewLabel->setAlignment(Qt::AlignLeft | Qt::AlignBottom);

    previewFrameLayout->addWidget(previewTag, 0, Qt::AlignLeft);
    previewFrameLayout->addStretch();
    previewFrameLayout->addWidget(m_detailPreviewLabel);

    m_viewButton = new QPushButton(makeActionIcon(ActionGlyph::Screen), tr("Open screen view"), detailPanel);
    m_commandButton = new QPushButton(makeActionIcon(ActionGlyph::Command), tr("Send remote command"), detailPanel);
    m_captureButton = new QPushButton(makeActionIcon(ActionGlyph::Capture), tr("Capture screenshot"), detailPanel);

    connect(m_viewButton, &QPushButton::clicked, this, &MainWindow::onViewScreen);
    connect(m_commandButton, &QPushButton::clicked, this, &MainWindow::onSendCommand);
    connect(m_captureButton, &QPushButton::clicked, this, &MainWindow::onCaptureScreenshot);

    detailLayout->addWidget(detailHeading);
    detailLayout->addWidget(m_detailNameLabel);
    detailLayout->addWidget(m_detailMetaLabel);
    detailLayout->addWidget(m_detailStatusLabel, 0, Qt::AlignLeft);
    detailLayout->addWidget(previewFrame);
    detailLayout->addWidget(m_viewButton);
    detailLayout->addWidget(m_commandButton);
    detailLayout->addWidget(m_captureButton);
    detailLayout->addStretch();

    rootLayout->addWidget(leftColumn, 1);
    rootLayout->addWidget(detailPanel);

    setCentralWidget(centralCanvas);
}

void MainWindow::setupToolbar() {
    QToolBar* toolbar = addToolBar(tr("Main Toolbar"));
    toolbar->setMovable(false);
    toolbar->setIconSize(QSize(18, 18));
    toolbar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    QAction* viewAction = toolbar->addAction(makeActionIcon(ActionGlyph::Screen), tr("View Screen"));
    QAction* cmdAction = toolbar->addAction(makeActionIcon(ActionGlyph::Command), tr("Send Command"));
    QAction* captureAction = toolbar->addAction(makeActionIcon(ActionGlyph::Capture), tr("Capture"));

    connect(viewAction, &QAction::triggered, this, &MainWindow::onViewScreen);
    connect(cmdAction, &QAction::triggered, this, &MainWindow::onSendCommand);
    connect(captureAction, &QAction::triggered, this, &MainWindow::onCaptureScreenshot);
}

void MainWindow::setupStatusBar() {
    statusBar()->showMessage(tr("Ready for monitoring"));
}

QFrame* MainWindow::createMetricCard(const QString& title, QLabel*& valueLabel) {
    auto* card = new QFrame(this);
    card->setObjectName("metricCard");

    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(6);

    auto* titleLabel = new QLabel(title, card);
    titleLabel->setObjectName("metricTitle");

    valueLabel = new QLabel("0", card);
    valueLabel->setObjectName("metricValue");

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);

    return card;
}

void MainWindow::onClientAdded(const ClientInfo& client) {
    auto* widget = new ClientWidget(client, m_gridLayoutWidget);
    connect(widget, &ClientWidget::clicked, this, &MainWindow::onClientClicked);

    m_clientWidgets.insert(client.id, widget);
    arrangeGrid();
    updateSummaryCards();

    statusBar()->showMessage(tr("Added %1").arg(client.name), 2500);
}

void MainWindow::onClientRemoved(const QString& clientId) {
    if (!m_clientWidgets.contains(clientId)) {
        return;
    }

    ClientWidget* widget = m_clientWidgets.take(clientId);
    m_gridLayout->removeWidget(widget);
    widget->deleteLater();

    if (m_selectedClientId == clientId) {
        m_selectedClientId.clear();
    }

    arrangeGrid();
    updateSummaryCards();
    updateDetailPanel();
}

void MainWindow::onClientUpdated(const ClientInfo& client) {
    if (!m_clientWidgets.contains(client.id)) {
        return;
    }

    m_clientWidgets[client.id]->updateInfo(client);
    updateSummaryCards();
    updateDetailPanel();
}

void MainWindow::arrangeGrid() {
    while (QLayoutItem* child = m_gridLayout->takeAt(0)) {
        delete child;
    }

    if (m_clientWidgets.isEmpty()) {
        return;
    }

    const int availableWidth = qMax(1, m_scrollArea->viewport()->width() - 12);
    const int tileFootprint = 276;
    const int cols = qMax(1, availableWidth / tileFootprint);

    int row = 0;
    int col = 0;
    for (ClientWidget* widget : std::as_const(m_clientWidgets)) {
        m_gridLayout->addWidget(widget, row, col);
        ++col;
        if (col >= cols) {
            col = 0;
            ++row;
        }
    }

    for (int column = 0; column < cols; ++column) {
        m_gridLayout->setColumnStretch(column, 0);
    }
    m_gridLayout->setColumnStretch(cols, 1);
}

void MainWindow::updateSummaryCards() {
    int onlineCount = 0;
    int offlineCount = 0;

    for (ClientWidget* widget : std::as_const(m_clientWidgets)) {
        if (widget->clientInfo().isOnline) {
            ++onlineCount;
        } else {
            ++offlineCount;
        }
    }

    m_onlineCountLabel->setText(QString::number(onlineCount));
    m_offlineCountLabel->setText(QString::number(offlineCount));
    m_selectedCountLabel->setText(m_selectedClientId.isEmpty() ? tr("0") : tr("1"));
    m_subtitleLabel->setText(tr("%1 managed stations across your room. Clean spacing, quick scanning, and focused controls.")
                                 .arg(m_clientWidgets.size()));
}

void MainWindow::updateDetailPanel() {
    const ClientInfo* client = selectedClient();
    const bool hasSelection = client != nullptr;

    m_viewButton->setEnabled(hasSelection);
    m_commandButton->setEnabled(hasSelection);
    m_captureButton->setEnabled(hasSelection);

    if (!hasSelection) {
        m_detailNameLabel->setText(tr("Select a station"));
        m_detailMetaLabel->setText(tr("Choose a card from the grid to inspect its address and quick actions."));
        m_detailStatusLabel->setProperty("offline", false);
        m_detailStatusLabel->setText(tr("No selection"));
        m_detailPreviewLabel->setText(tr("Nothing selected"));
        m_detailStatusLabel->style()->unpolish(m_detailStatusLabel);
        m_detailStatusLabel->style()->polish(m_detailStatusLabel);
        return;
    }

    m_detailNameLabel->setText(client->name);
    m_detailMetaLabel->setText(tr("%1\nIdentifier: %2").arg(client->ipAddress, client->id));
    m_detailStatusLabel->setProperty("offline", !client->isOnline);
    m_detailStatusLabel->setText(client->isOnline ? tr("Online and responsive") : tr("Offline or unreachable"));
    m_detailPreviewLabel->setText(client->isOnline
                                      ? tr("Live station preview\n%1").arg(client->name)
                                      : tr("Offline station\n%1").arg(client->name));
    m_detailStatusLabel->style()->unpolish(m_detailStatusLabel);
    m_detailStatusLabel->style()->polish(m_detailStatusLabel);
}

void MainWindow::setSelectedClient(const QString& clientId) {
    m_selectedClientId = clientId;

    for (auto it = m_clientWidgets.begin(); it != m_clientWidgets.end(); ++it) {
        it.value()->setSelected(it.key() == clientId);
    }

    updateSummaryCards();
    updateDetailPanel();
}

const ClientInfo* MainWindow::selectedClient() const {
    const auto it = m_clientWidgets.constFind(m_selectedClientId);
    if (it == m_clientWidgets.constEnd()) {
        return nullptr;
    }

    return &it.value()->clientInfo();
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    arrangeGrid();
}

void MainWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    arrangeGrid();
}

void MainWindow::onClientClicked(const QString& clientId) {
    setSelectedClient(clientId);

    const ClientInfo* client = selectedClient();
    if (client) {
        statusBar()->showMessage(tr("Selected %1").arg(client->name), 2000);
    }
}

void MainWindow::onViewScreen() {
    const ClientInfo* client = selectedClient();
    if (!client) {
        QMessageBox::information(this, tr("Select a station"), tr("Pick a station card before opening a focused screen."));
        return;
    }

    QMessageBox::information(this, tr("View Screen"), tr("Focused screen view for %1 will connect here later.").arg(client->name));
}

void MainWindow::onSendCommand() {
    const ClientInfo* client = selectedClient();
    if (!client) {
        QMessageBox::information(this, tr("Select a station"), tr("Pick a station card before sending a command."));
        return;
    }

    QMessageBox::information(this, tr("Send Command"), tr("Remote command flow for %1 will be connected to your backend later.").arg(client->name));
}

void MainWindow::onCaptureScreenshot() {
    const ClientInfo* client = selectedClient();
    if (!client) {
        QMessageBox::information(this, tr("Select a station"), tr("Pick a station card before capturing a screenshot."));
        return;
    }

    QMessageBox::information(this, tr("Capture Screenshot"), tr("Screenshot capture for %1 will be wired to your backend later.").arg(client->name));
}
