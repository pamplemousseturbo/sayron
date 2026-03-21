#pragma once

#include <QMainWindow>
#include <QMap>

#include "../backend/ClientManager.h"

class QAction;
class ClientWidget;
class QFrame;
class QGridLayout;
class QLabel;
class QPushButton;
class QResizeEvent;
class QScrollArea;
class QShowEvent;
class QWidget;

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
    void onViewScreen();
    void onSendCommand();
    void onCaptureScreenshot();

private:
    void setupUi();
    void setupToolbar();
    void setupStatusBar();
    void arrangeGrid();
    void updateSummaryCards();
    void updateDetailPanel();
    void setSelectedClient(const QString& clientId);
    const ClientInfo* selectedClient() const;
    QFrame* createMetricCard(const QString& title, QLabel*& valueLabel);
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

    ClientManager* m_clientManager = nullptr;
    QScrollArea* m_scrollArea = nullptr;
    QWidget* m_gridLayoutWidget = nullptr;
    QGridLayout* m_gridLayout = nullptr;
    QLabel* m_subtitleLabel = nullptr;
    QLabel* m_onlineCountLabel = nullptr;
    QLabel* m_offlineCountLabel = nullptr;
    QLabel* m_selectedCountLabel = nullptr;
    QLabel* m_detailNameLabel = nullptr;
    QLabel* m_detailMetaLabel = nullptr;
    QLabel* m_detailStatusLabel = nullptr;
    QLabel* m_detailPreviewLabel = nullptr;
    QPushButton* m_viewButton = nullptr;
    QPushButton* m_commandButton = nullptr;
    QPushButton* m_captureButton = nullptr;

    QMap<QString, ClientWidget*> m_clientWidgets;
    QString m_selectedClientId;
};
