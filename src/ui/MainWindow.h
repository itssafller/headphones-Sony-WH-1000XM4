#pragma once

#include <QMainWindow>
#include "ControlWindow.h"
class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
   ControlWindow* controlWindow = nullptr;
private slots:
    void onClick();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};