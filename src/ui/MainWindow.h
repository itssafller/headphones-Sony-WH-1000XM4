
#pragma once

#include <QMainWindow>
#include "ControlWindow.h"

class SonyHeadphones;

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    ControlWindow* controlWindow = nullptr;
    SonyHeadphones* sonyHeadphones = nullptr;

private slots:
    void onClick();
    void onSearchSony();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};
