#pragma once
#include <QMainWindow>
#include <QObject>
#include <QWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QString>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSizePolicy>


class ProfileWindow;

class ControlWindow:public QMainWindow {
	Q_OBJECT
private:
	ProfileWindow* profileWindow = nullptr;
public:
	ControlWindow(QWidget* parent = nullptr);
};