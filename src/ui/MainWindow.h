#pragma once

#include <QMainWindow>
#include <QScrollArea>
#include <QGridLayout>
#include <QMap>
#include "../backend/ClientManager.h"

class ClientWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onClientAdded(const ClientInfo& client);
    void onClientRemoved(const QString& clientId);
    void onClientUpdated(const ClientInfo& client);
    void onClientClicked(const QString& clientId);
    
    // Action slots
    void onViewScreen();
    void onSendCommand();
    void onCaptureScreenshot();

private:
    void setupUi();
    void setupToolbar();
    void setupStatusBar();
    void arrangeGrid();
    void resizeEvent(QResizeEvent *event) override;

    ClientManager* m_clientManager;
    
    QWidget* m_centralWidget;
    QScrollArea* m_scrollArea;
    QWidget* m_gridLayoutWidget;
    QGridLayout* m_gridLayout;
    
    QMap<QString, ClientWidget*> m_clientWidgets;
    QString m_selectedClientId;
};
