#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QButtonGroup>
#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(std::make_unique<Ui::MainWindow>())
    , navigationButtons(new QButtonGroup(this))
{
    ui->setupUi(this);
    navigationButtons->setExclusive(true);
    registerPage(PageId::Overview, ui->overviewNav, ui->dashboardPage);
    registerPage(PageId::Classrooms, ui->classroomNav);
    registerPage(PageId::DeviceControl, ui->deviceNav);
    registerPage(PageId::Scenes, ui->sceneNav);
    registerPage(PageId::ScheduledTasks, ui->scheduleNav);
    registerPage(PageId::Timetable, ui->timetableNav);
    registerPage(PageId::CommunicationLog, ui->logNav);
    registerPage(PageId::AlertsAndHistory, ui->alarmHistoryNav);

    connect(navigationButtons, &QButtonGroup::idClicked, this, [this](int id) {
        showPage(static_cast<PageId>(id));
    });
    showPage(PageId::Overview);

    // 从 Qt 资源读取样式，保持从任意工作目录启动时的外观一致。
    QFile styleFile(QStringLiteral(":/styles/main-window.qss"));
    if (styleFile.open(QIODevice::ReadOnly)) {
        setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    } else {
        qWarning("Unable to load the main window stylesheet");
    }
}

MainWindow::~MainWindow() = default;

void MainWindow::registerPage(PageId id, QPushButton *button, QWidget *page)
{
    button->setCheckable(true);
    navigationButtons->addButton(button, static_cast<int>(id));

    // 已有页面直接注册，后续切换复用页面实例及其内部状态。
    if (!page) {
        page = createPlaceholderPage(button->text());
    }
    if (ui->pageStack->indexOf(page) < 0) {
        ui->pageStack->addWidget(page);
    }
    pages.insert(id, page);
}

void MainWindow::showPage(PageId id)
{
    QWidget *page = pages.value(id);
    QAbstractButton *button = navigationButtons->button(static_cast<int>(id));
    if (!page || !button) {
        return;
    }

    ui->pageStack->setCurrentWidget(page);
    button->setChecked(true);
    ui->headerPageTitle->setText(button->text());
}

QWidget *MainWindow::createPlaceholderPage(const QString &title)
{
    auto *page = new QWidget(ui->pageStack);
    page->setAccessibleName(title);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 24, 30, 24);
    layout->setSpacing(14);

    auto *heading = new QLabel(title, page);
    heading->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(heading);

    auto *panel = new QFrame(page);
    panel->setObjectName(QStringLiteral("pagePlaceholder"));
    auto *panelLayout = new QVBoxLayout(panel);
    panelLayout->setContentsMargins(16, 16, 16, 16);
    auto *message = new QLabel(tr("此页面待实现，相关功能将在后续阶段加入。"), panel);
    message->setObjectName(QStringLiteral("placeholderMessage"));
    message->setAlignment(Qt::AlignCenter);
    message->setWordWrap(true);
    panelLayout->addWidget(message);
    layout->addWidget(panel, 1);

    return page;
}
