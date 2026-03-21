#include "MainWindow.h"
#include "ClientWidget.h"
#include <QToolBar>
#include <QAction>
#include <QStatusBar>
#include <QMessageBox>
#include <QIcon>
#include <QApplication>
#include <QStyle>
#include <QResizeEvent>
#include <utility>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_clientManager(new ClientManager(this)) {
    setupUi();
    
    // Connect backend signals
    connect(m_clientManager, &ClientManager::clientAdded, this, &MainWindow::onClientAdded);
    connect(m_clientManager, &ClientManager::clientRemoved, this, &MainWindow::onClientRemoved);
    connect(m_clientManager, &ClientManager::clientUpdated, this, &MainWindow::onClientUpdated);
    
    // Add dummy data for demonstration
    m_clientManager->addDummyClients();
}

void MainWindow::setupUi() {
    setWindowTitle("Sayron");
    resize(1280, 720);
    
    setupToolbar();
    setupStatusBar();
    
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    
    m_gridLayoutWidget = new QWidget();
    m_gridLayout = new QGridLayout(m_gridLayoutWidget);
    m_gridLayout->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    
    m_scrollArea->setWidget(m_gridLayoutWidget);
    setCentralWidget(m_scrollArea);
}

void MainWindow::setupToolbar() {
    QToolBar* toolbar = addToolBar("Main Toolbar");
    toolbar->setMovable(false);
    
    // Using standard icons as placeholders
    QAction* viewAction = toolbar->addAction(style()->standardIcon(QStyle::SP_DesktopIcon), "View Screen");
    QAction* cmdAction = toolbar->addAction(style()->standardIcon(QStyle::SP_ComputerIcon), "Send Command");
    QAction* captureAction = toolbar->addAction(style()->standardIcon(QStyle::SP_DialogSaveButton), "Capture Screenshot");
    
    connect(viewAction, &QAction::triggered, this, &MainWindow::onViewScreen);
    connect(cmdAction, &QAction::triggered, this, &MainWindow::onSendCommand);
    connect(captureAction, &QAction::triggered, this, &MainWindow::onCaptureScreenshot);
}

void MainWindow::setupStatusBar() {
    statusBar()->showMessage("System Ready");
}

void MainWindow::onClientAdded(const ClientInfo& client) {
    ClientWidget* widget = new ClientWidget(client, m_gridLayoutWidget);
    connect(widget, &ClientWidget::clicked, this, &MainWindow::onClientClicked);
    
    m_clientWidgets.insert(client.id, widget);
    arrangeGrid();
    
    statusBar()->showMessage(QString("Added client %1").arg(client.name), 3000);
}

void MainWindow::onClientRemoved(const QString& clientId) {
    if (m_clientWidgets.contains(clientId)) {
        ClientWidget* widget = m_clientWidgets.take(clientId);
        m_gridLayout->removeWidget(widget);
        widget->deleteLater();
        arrangeGrid();
    }
}

void MainWindow::onClientUpdated(const ClientInfo& client) {
    if (m_clientWidgets.contains(client.id)) {
        m_clientWidgets[client.id]->updateInfo(client);
    }
}

void MainWindow::arrangeGrid() {
    if (m_clientWidgets.isEmpty()) return;
    
    // Clear existing items from layout without deleting widgets
    QLayoutItem *child;
    while ((child = m_gridLayout->takeAt(0)) != nullptr) {
        // Just remove from layout, don't delete the widget
        delete child;
    }

    int width = m_scrollArea->viewport()->width();
    int cols = qMax(1, width / 220); // 200 width + 20 margin
    int row = 0;
    int col = 0;

    for (ClientWidget* widget : std::as_const(m_clientWidgets)) {
        m_gridLayout->addWidget(widget, row, col);
        col++;
        if (col >= cols) {
            col = 0;
            row++;
        }
    }
}

void MainWindow::resizeEvent(QResizeEvent *event) {
    QMainWindow::resizeEvent(event);
    arrangeGrid();
}

void MainWindow::onClientClicked(const QString& clientId) {
    m_selectedClientId = clientId;
    statusBar()->showMessage(QString("Selected client: %1").arg(clientId));
    
    // Highlight selected widget
    for (auto it = m_clientWidgets.begin(); it != m_clientWidgets.end(); ++it) {
        it.value()->setSelected(it.key() == clientId);
    }
}

void MainWindow::onViewScreen() {
    if (m_selectedClientId.isEmpty()) {
        QMessageBox::warning(this, "Wait", "Select a client first.");
        return;
    }
    QMessageBox::information(this, "Action", "Viewing screen for " + m_selectedClientId);
}

void MainWindow::onSendCommand() {
     if (m_selectedClientId.isEmpty()) {
        QMessageBox::warning(this, "Wait", "Select a client first.");
        return;
    }
    QMessageBox::information(this, "Action", "Sending command to " + m_selectedClientId);
}

void MainWindow::onCaptureScreenshot() {
     if (m_selectedClientId.isEmpty()) {
        QMessageBox::warning(this, "Wait", "Select a client first.");
        return;
    }
    QMessageBox::information(this, "Action", "Capturing screenshot of " + m_selectedClientId);
}
