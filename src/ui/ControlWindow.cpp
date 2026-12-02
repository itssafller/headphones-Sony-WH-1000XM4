#include "ProfileWindow.h"
#include "ControlWindow.h"

ControlWindow::ControlWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setMinimumWidth(600);
    setMinimumHeight(400);
    
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* coord = new QVBoxLayout(central);
    QLabel* Title = new QLabel(central);
    Title->setText("Sony WH-1000XM4");
    coord->addWidget(Title);

    // Текущая громкость
    QLabel* V1 = new QLabel(central);
    V1->setText("50%");
    coord->addWidget(V1);

    // Ползунок громкости
    QSlider* volume = new QSlider(Qt::Horizontal);
    volume->setRange(0, 100);
    volume->setValue(50);
    coord->addWidget(volume);

    
    coord->setContentsMargins(30, 25, 30, 25);
    coord->setSpacing(18);
    // Обновление процента громкости
    connect(volume, &QSlider::valueChanged, this, [V1](int value) {
        V1->setText(QString::number(value) + "%");
        });

    // Режимы звука
    QPushButton* standardBtn = new QPushButton("Стандартный");
    QPushButton* bassBtn = new QPushButton("Бас");
    QPushButton* vocalBtn = new QPushButton("Вокал");
    QHBoxLayout* soundLayout = new QHBoxLayout();

    soundLayout->addWidget(standardBtn);
    soundLayout->addWidget(bassBtn);
    soundLayout->addWidget(vocalBtn);

    coord->addLayout(soundLayout);
    standardBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    bassBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    vocalBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    // Управление шумоподавлением
    QPushButton* noiseBtn = new QPushButton("Шумоподавление: ВЫКЛЮЧЕНО", central);
    noiseBtn->setCheckable(true);

    connect(noiseBtn, &QPushButton::toggled, this, [noiseBtn](bool checked) {
        noiseBtn->setText(checked
            ? "Шумоподавление: ВКЛЮЧЕНО"
            : "Шумоподавление: ВЫКЛЮЧЕНО");
        });

    coord->addWidget(noiseBtn);
    QPushButton* profileBtn = new QPushButton("Выбор профиля", central);
    coord->addWidget(profileBtn);
    connect(profileBtn, &QPushButton::clicked, this, [this]() {

        if (profileWindow == nullptr) {
            profileWindow = new ProfileWindow(this);
        }
        profileWindow->show();
        profileWindow->raise();
        profileWindow->activateWindow();
        this->hide();

        });
    
       

    // Отключение наушников
    QPushButton* disconnectBtn = new QPushButton("Отключить наушники");

    coord->addWidget(disconnectBtn);
    setStyleSheet(R"(
        QMainWindow {
            background-color: #181A1F;
        }

        QLabel {
            color: #F2F2F2;
        }

        QPushButton {
            background-color: #292D35;
            color: white;
            border: 1px solid #3B404A;
            border-radius: 1px;
            padding: 13px 8px;
            font-size: 13px;
        }

        QPushButton:hover {
            background-color: #3A404B;
            border: 1px solid #D52B35;
        }

        QPushButton:pressed {
            background-color: #A82029;
        }

        QSlider::groove:horizontal {
            height: 7px;
            background: #3B404A;
            border-radius: 3px;
        }

        QSlider::sub-page:horizontal {
            background: #D52B35;
            border-radius: 9px;
        }

        QSlider::handle:horizontal {
            background: white;
            width: 17px;
            margin: -5px 0;
            border-radius: 10px;
        }
    )");
}
