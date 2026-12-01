#pragma once

#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT

private slots:
    void onClick();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};