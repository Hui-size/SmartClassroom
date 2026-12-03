#include "DashboardPage.h"
#include "ui_DashboardPage.h"

#include <QHeaderView>
#include <QStandardItemModel>

DashboardPage::DashboardPage(QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::DashboardPage>())
    , classroomModel(new QStandardItemModel(this))
    , operationModel(new QStandardItemModel(this))
{
    ui->setupUi(this);

    classroomModel->setHorizontalHeaderLabels({tr("教室"), tr("状态")});
    ui->classroomStatusTable->setModel(classroomModel);
    ui->classroomStatusTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    operationModel->setHorizontalHeaderLabels({tr("时间"), tr("内容")});
    ui->recentActivityTable->setModel(operationModel);
    ui->recentActivityTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->recentActivityTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    setSnapshot(std::nullopt);
}

DashboardPage::~DashboardPage() = default;

void DashboardPage::setSnapshot(const std::optional<DashboardSnapshot> &snapshot)
{
    classroomModel->removeRows(0, classroomModel->rowCount());
    operationModel->removeRows(0, operationModel->rowCount());

    if (snapshot) {
        for (const auto &classroom : snapshot->classrooms) {
            classroomModel->appendRow({new QStandardItem(classroom.name), new QStandardItem(classroom.status)});
        }
        for (const auto &operation : snapshot->operations) {
            const QString time = operation.occurredAt.isValid()
                ? operation.occurredAt.toLocalTime().toString(QStringLiteral("MM-dd HH:mm"))
                : QStringLiteral("—");
            operationModel->appendRow({new QStandardItem(time), new QStandardItem(operation.description)});
        }
    }

    const auto updateCount = [&snapshot](QLabel *label, const QLabel *caption, int DashboardSnapshot::*member) {
        const QString value = snapshot ? QString::number((*snapshot).*member) : QStringLiteral("—");
        label->setText(value);
        label->setAccessibleName(tr("%1：%2").arg(caption->text(), snapshot ? value : tr("未知")));
    };
    updateCount(ui->classroomValue, ui->classroomMetricTitle, &DashboardSnapshot::classroomCount);
    updateCount(ui->deviceValue, ui->deviceMetricTitle, &DashboardSnapshot::deviceCount);
    updateCount(ui->onlineValue, ui->onlineMetricTitle, &DashboardSnapshot::onlineDeviceCount);
    updateCount(ui->offlineValue, ui->offlineMetricTitle, &DashboardSnapshot::offlineDeviceCount);
    updateCount(ui->alertValue, ui->alertMetricTitle, &DashboardSnapshot::unhandledAlertCount);
    ui->dashboardDataState->setText(snapshot ? tr("已载入总览数据") : tr("数据源未接入"));

    ui->classroomStatusStack->setCurrentWidget(classroomModel->rowCount() == 0
        ? ui->classroomStatusEmptyPage : ui->classroomStatusTable);
    ui->recentActivityStack->setCurrentWidget(operationModel->rowCount() == 0
        ? ui->recentActivityEmptyPage : ui->recentActivityTable);
}
