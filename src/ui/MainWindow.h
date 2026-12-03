#ifndef SMARTCLASSROOM_MAINWINDOW_H
#define SMARTCLASSROOM_MAINWINDOW_H

#include <QHash>
#include <QMainWindow>

#include <memory>

class QButtonGroup;
class QPushButton;

namespace Ui {
class MainWindow;
}

class MainWindow final : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    enum class PageId {
        Overview,
        Classrooms,
        DeviceControl,
        Scenes,
        ScheduledTasks,
        Timetable,
        CommunicationLog,
        AlertsAndHistory
    };

    void registerPage(PageId id, QPushButton *button, QWidget *page = nullptr);
    void showPage(PageId id);
    QWidget *createPlaceholderPage(const QString &title);

    std::unique_ptr<Ui::MainWindow> ui;
    QButtonGroup *navigationButtons;
    QHash<PageId, QWidget *> pages;
};

#endif
