#include "SonyHeadphones.h"
#include <QtConcurrent/QtConcurrentRun>
#include <cstring>
#ifdef Q_OS_WIN
#include <Windows.h>
#include <BluetoothAPIs.h>
#endif

SonyHeadphones::SonyHeadphones(QObject* parent)
    : QObject(parent),
    watcher(new QFutureWatcher<QVector<DeviceInfo>>(this))
{
    connect(watcher, &QFutureWatcher<QVector<DeviceInfo>>::finished, this, [this]() {
        foundDevices = watcher->result();

        QStringList names;

        for (const DeviceInfo& device : foundDevices) {
            names.append(device.name);
        }

        emit devicesFound(names);
        });
}

void SonyHeadphones::startDiscovery()
{
    if (watcher->isRunning()) {
        return;
    }

    watcher->setFuture(QtConcurrent::run([]() {
        return SonyHeadphones::findDevices();
        }));
}

QVector<SonyHeadphones::DeviceInfo> SonyHeadphones::findDevices()
{
    QVector<DeviceInfo> devices;

#ifdef Q_OS_WIN

    BLUETOOTH_DEVICE_SEARCH_PARAMS searchParams{};

    searchParams.dwSize = sizeof(searchParams);
    searchParams.fReturnAuthenticated = TRUE;
    searchParams.fReturnRemembered = TRUE;
    searchParams.fReturnUnknown = TRUE;
    searchParams.fReturnConnected = TRUE;
    searchParams.fIssueInquiry = TRUE;
    searchParams.cTimeoutMultiplier = 10;
    searchParams.hRadio = nullptr;

    BLUETOOTH_DEVICE_INFO deviceInfo{};
    deviceInfo.dwSize = sizeof(deviceInfo);

    HBLUETOOTH_DEVICE_FIND findHandle =
        BluetoothFindFirstDevice(&searchParams, &deviceInfo);

    if (findHandle == nullptr) {
        return devices;
    }

    do {
        QString name = QString::fromWCharArray(deviceInfo.szName);

        if (name.contains("WH-1000XM4", Qt::CaseInsensitive)) {
            QByteArray data(
                reinterpret_cast<const char*>(&deviceInfo),
                sizeof(deviceInfo)
            );

            devices.append({ name, data });
        }

        deviceInfo.dwSize = sizeof(deviceInfo);

    } while (BluetoothFindNextDevice(findHandle, &deviceInfo));

    BluetoothFindDeviceClose(findHandle);

#endif

    return devices;
}

bool SonyHeadphones::pairDevice(
    int index,
    quintptr parentWindow,
    QString& errorMessage)
{
#ifdef Q_OS_WIN

    if (index < 0 || index >= foundDevices.size()) {
        errorMessage = "Устройство не выбрано.";
        return false;
    }

    const DeviceInfo& device = foundDevices[index];

    BLUETOOTH_DEVICE_INFO info{};

    if (device.data.size() != sizeof(info)) {
        errorMessage = "Некорректные данные устройства.";
        return false;
    }

    std::memcpy(&info, device.data.constData(), sizeof(info));

    if (info.fAuthenticated) {
        return true;
    }

    DWORD result = BluetoothAuthenticateDevice(
        reinterpret_cast<HWND>(parentWindow),
        nullptr,
        &info,
        nullptr,
        0
    );

    if (result == ERROR_SUCCESS || result == ERROR_NO_MORE_ITEMS) {
        return true;
    }

    errorMessage = QString("Ошибка сопряжения Windows: %1").arg(result);
    return false;

#else

    errorMessage = "Поиск Bluetooth доступен только в Windows.";
    return false;

#endif
}
