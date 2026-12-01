#include "IHeadpones.h"
#include <QTimer>
#include <QObject>
void DemoHeadphones::startDiscovery() {
	QTimer::singleShot(2000, this, [this]() {
		emit deviceFound("JBL Tune 770NC", "11:22:33:44:55:66");
		emit deviceFound("Sony WH-1000XM5", "AA:BB:CC:DD:EE:FF");
		emit discoveryFinished(true);
		});
}
