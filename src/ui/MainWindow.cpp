#include "MainWindow.h"

#include <QPushButton>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QDialog>
#include <QListWidget>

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
            color white;
            border 1px solid #3B404A;
            border-radius: 1px;
            padding: 13px 8px;
            font-size: 13px;
}       QPushButton:hover{  
            background-color:#E6CCB2;
            border 1px solid #3B404A;
}       QPushButton:pressed{  
            background-color:#E6CCB2;
}

        )");

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QLabel* FirstWindow = new QLabel("ПО для наушников Sony WH-1000XM4", centralWidget);

    QPushButton* SearchBtn = new QPushButton("ПОИСК УСТРОЙСТВ", centralWidget);

    QVBoxLayout* centr = new QVBoxLayout(centralWidget);

    centr->addWidget(FirstWindow);
    centr->addWidget(SearchBtn);

    // Настройки текста
    QFont font = FirstWindow->font();
    font.setPointSize(16);
    font.setBold(true);

    FirstWindow->setFont(font);
    FirstWindow->setAlignment(Qt::AlignCenter);

    // Нажатие на кнопку
    QObject::connect(SearchBtn, &QPushButton::clicked,
        this, &MainWindow::onClick);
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

