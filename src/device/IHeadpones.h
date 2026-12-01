#pragma once
#include <QObject>
#include <QString>

class IHeadpones : public QObject {
	Q_OBJECT
public:
	explicit IHeadpones(QObject* parent=nullptr):QObject(parent){}
    virtual ~IHeadpones() = default;
    virtual void startDiscovery() = 0;

signals:
    void deviceFound(const QString& name, const QString& address);
    void discoveryFinished(bool  flag);
};
class RealHeadphones : public IHeadpones {
    Q_OBJECT
public:
    void startDiscovery() override {
        emit discoveryFinished(true);
    }
};
class DemoHeadphones :public IHeadpones {
    Q_OBJECT
public:
     void startDiscovery() override;
};