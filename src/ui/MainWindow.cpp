
#include "MainWindow.h"
#include "../device/SonyHeadphones.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDialog>
#include <QListWidget>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setMinimumWidth(600);
    setMinimumHeight(400);
    setStyleSheet(R"(
        QMainWindow{
            background-color: #7FFFD4;
        }
        QLabel{color: 1B263B}
        QPushButton{
            background-color:#F5EBE0;
            color: white;
            border: 1px solid #3B404A;
            border-radius: 1px;
            padding: 13px 8px;
            font-size: 13px;
        }
        QPushButton:hover{
            background-color:#E6CCB2;
            border: 1px solid #3B404A;
        }
        QPushButton:pressed{
            background-color:#E6CCB2;
        }
    )");

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    sonyHeadphones = new SonyHeadphones(this);

    QLabel* FirstWindow = new QLabel("ПО для наушников Sony WH-1000XM4", centralWidget);

    QPushButton* SearchBtn = new QPushButton("ПОИСК УСТРОЙСТВ", centralWidget);
    QPushButton* SonySearchBtn = new QPushButton("ПОИСК НАУШНИКОВ SONY", centralWidget);

    QVBoxLayout* centr = new QVBoxLayout(centralWidget);

    centr->addWidget(FirstWindow);
    centr->addWidget(SearchBtn);
    centr->addWidget(SonySearchBtn);

    // Настройки текста
    QFont font = FirstWindow->font();
    font.setPointSize(16);
    font.setBold(true);

    FirstWindow->setFont(font);
    FirstWindow->setAlignment(Qt::AlignCenter);

    // Нажатие на кнопку
    QObject::connect(SearchBtn, &QPushButton::clicked,
        this, &MainWindow::onClick);

    connect(SonySearchBtn, &QPushButton::clicked,
        this, &MainWindow::onSearchSony);
}

void MainWindow::onClick()
{
    // Создаём окно поиска
    QDialog dialog(this);
    dialog.setWindowTitle("Поиск устройств");
    dialog.setMinimumSize(350, 250);

    // Список устройств
    QListWidget* deviceList = new QListWidget(&dialog);

    deviceList->addItem("JBL Tune 770NC");
    deviceList->addItem("Sony WH-1000XM5");

    // Кнопка подключения
    QPushButton* ConnectBtn = new QPushButton("ПОДКЛЮЧИТЬ", &dialog);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    layout->addWidget(new QLabel("Выберите устройство:", &dialog));
    layout->addWidget(deviceList);
    layout->addWidget(ConnectBtn);

    // проверка выбранного устройства
    QObject::connect(ConnectBtn, &QPushButton::clicked, &dialog, [&]() {

        if (deviceList->currentRow() == -1) {
            QMessageBox::warning(&dialog, "Ошибка", "Выберите устройство!");
            return;
        }

        if (deviceList->currentRow() == 0) {
            QMessageBox::information(&dialog, "Результат", "ПОПЫТКА УСПЕШНА");
            controlWindow = new ControlWindow();
            controlWindow->show();
            dialog.accept();
            this->hide();

        }
        else {
            QMessageBox::warning(&dialog, "Результат", "ПОДКЛЮЧЕНИЕ невозможно");
        }

        });

    dialog.exec();
}

void MainWindow::onSearchSony()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Поиск Sony WH-1000XM4");
    dialog.setMinimumSize(400, 300);

    QLabel* instruction = new QLabel(
        "Включите наушники и удерживайте кнопку питания около 7 секунд, пока не услышите Bluetooth pairing.",
        &dialog
    );

    QLabel* statusLabel = new QLabel("Подготовка поиска...", &dialog);

    QListWidget* deviceList = new QListWidget(&dialog);

    QPushButton* searchButton = new QPushButton("ИСКАТЬ ЕЩЁ РАЗ", &dialog);
    QPushButton* connectButton = new QPushButton("ПОДКЛЮЧИТЬСЯ", &dialog);

    connectButton->setEnabled(false);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    layout->addWidget(instruction);
    layout->addWidget(statusLabel);
    layout->addWidget(deviceList);

    QHBoxLayout* buttons = new QHBoxLayout();

    buttons->addWidget(searchButton);
    buttons->addWidget(connectButton);

    layout->addLayout(buttons);

    connect(deviceList, &QListWidget::currentRowChanged,
        &dialog, [connectButton](int row) {
            connectButton->setEnabled(row >= 0);
        });

    connect(sonyHeadphones, &SonyHeadphones::devicesFound,
        &dialog, [deviceList, statusLabel, searchButton](const QStringList& devices) {

            deviceList->clear();

            searchButton->setEnabled(true);

            for (const QString& name : devices) {
                deviceList->addItem(name);
            }

            if (devices.isEmpty()) {
                statusLabel->setText("Наушники не найдены. Проверьте режим сопряжения.");
            }
            else {
                statusLabel->setText("Наушники найдены. Выберите устройство.");
            }
        });

    auto startSearch = [this, deviceList, statusLabel, connectButton, searchButton]() {
        deviceList->clear();
        connectButton->setEnabled(false);
        searchButton->setEnabled(false);

        statusLabel->setText("Идёт поиск наушников...");

        sonyHeadphones->startDiscovery();
        };

    connect(searchButton, &QPushButton::clicked, &dialog, startSearch);

    connect(connectButton, &QPushButton::clicked,
        &dialog, [this, &dialog, deviceList, statusLabel, connectButton]() {

            int index = deviceList->currentRow();
            QString errorMessage;

            connectButton->setEnabled(false);
            statusLabel->setText("Выполняется сопряжение...");

            bool success = sonyHeadphones->pairDevice(
                index,
                static_cast<quintptr>(dialog.winId()),
                errorMessage
            );
            if (!success) {
                QMessageBox::warning(&dialog, "Ошибка", errorMessage);
                connectButton->setEnabled(true);
                return;
            }

            QMessageBox::information(
                &dialog,
                "Результат",
                "Сопряжение с Sony WH-1000XM4 выполнено."
            );

            controlWindow = new ControlWindow();
            controlWindow->show();

            dialog.accept();
            this->hide();
        });

    startSearch();

    dialog.exec();
}
