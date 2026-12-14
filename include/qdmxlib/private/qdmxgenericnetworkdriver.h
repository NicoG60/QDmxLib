#ifndef QDMXGENERICNETWORKDRIVER_H
#define QDMXGENERICNETWORKDRIVER_H

#include <QNetworkInterface>
#include <QNetworkAddressEntry>

#include "qdmxdriver.h"

class QDmxGenericNetworkDevice;
class QDmxGenericNetworkDriverPrivate;
class Q_DECL_EXPORT QDmxGenericNetworkDriver : public QDmxDriver
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxGenericNetworkDriver)

    Q_PROPERTY(QList<QDmxDevice*> availableDevices READ availableDevices FINAL)

public:
    ~QDmxGenericNetworkDriver() override = default;

    QList<QDmxDevice*> availableDevices() const override;

protected:
    bool enabledHook() override;
    bool disabledHook() override;

protected:
    QDmxGenericNetworkDriver(QDmxGenericNetworkDriverPrivate& d, QDmxManager* parent);

    virtual QDmxGenericNetworkDevice* createDevice(const QNetworkInterface& iface,
                                                   const QNetworkAddressEntry& entry) = 0;
};

#endif // QDMXGENERICNETWORKDRIVER_H
