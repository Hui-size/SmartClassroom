#ifndef SMARTCLASSROOM_DASHBOARDPAGE_H
#define SMARTCLASSROOM_DASHBOARDPAGE_H

#include <QDateTime>
#include <QList>
#include <QString>
#include <QWidget>

#include <memory>
#include <optional>

class QStandardItemModel;

namespace Ui {
class DashboardPage;
}

struct ClassroomStatus
{
    QString name;
    QString status;
};

struct RecentOperation
{
    QDateTime occurredAt;
    QString description;
};

struct DashboardSnapshot
{
    int classroomCount = 0;
    int deviceCount = 0;
    int onlineDeviceCount = 0;
    int offlineDeviceCount = 0;
    int unhandledAlertCount = 0;
    QList<ClassroomStatus> classrooms;
    QList<RecentOperation> operations;
};

class DashboardPage final : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardPage(QWidget *parent = nullptr);
    ~DashboardPage() override;

    // std::nullopt 表示当前没有可用数据源，各统计值显示未知。
    void setSnapshot(const std::optional<DashboardSnapshot> &snapshot);

private:
    std::unique_ptr<Ui::DashboardPage> ui;
    QStandardItemModel *classroomModel;
    QStandardItemModel *operationModel;
};

#endif
