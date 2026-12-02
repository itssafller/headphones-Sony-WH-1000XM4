
#pragma once

#include <QObject>
#include <QFutureWatcher>
#include <QVector>
#include <QByteArray>
#include <QStringList>
#include <QtGlobal>

class SonyHeadphones : public QObject
{
    Q_OBJECT

public:
    explicit SonyHeadphones(QObject* parent = nullptr);

    void startDiscovery();
    bool pairDevice(int index, quintptr parentWindow, QString& errorMessage);

signals:
    void devicesFound(const QStringList& devices);

private:
    struct DeviceInfo {
        QString name;
        QByteArray data;
    };

    static QVector<DeviceInfo> findDevices();

    QFutureWatcher<QVector<DeviceInfo>>* watcher;
    QVector<DeviceInfo> foundDevices;
};
