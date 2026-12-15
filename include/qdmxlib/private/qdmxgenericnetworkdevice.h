#ifndef QDMXGENERICNETWORKDEVICE_H
#define QDMXGENERICNETWORKDEVICE_H

#include <QNetworkInterface>
#include <QNetworkAddressEntry>

#include "qdmxdevice.h"

class QDmxGenericNetworkDriver;
class QDmxGenericNetworkDevicePrivate;
class QDmxGenericNetworkDevice : public QDmxDevice
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxGenericNetworkDevice);

    Q_PROPERTY(QNetworkInterface interface READ interface FINAL CONSTANT)
    Q_PROPERTY(QNetworkAddressEntry entry READ entry FINAL CONSTANT)
    Q_PROPERTY(QHostAddress broadcast READ broadcast FINAL CONSTANT)
    Q_PROPERTY(QHostAddress address READ address FINAL CONSTANT)
    Q_PROPERTY(QString addressString READ addressString FINAL CONSTANT)
    Q_PROPERTY(QString macAddress READ macAddress FINAL CONSTANT)

public:
    explicit QDmxGenericNetworkDevice(const QNetworkInterface& interface,
                                      const QNetworkAddressEntry& entry,
                                      QDmxGenericNetworkDriver *parent = nullptr);
    ~QDmxGenericNetworkDevice() override = default;

    QString name() const override;
    QNetworkInterface interface() const;
    QNetworkAddressEntry entry() const;
    QHostAddress broadcast() const;
    QHostAddress address() const;
    QString addressString() const;
    QString macAddress() const;

protected:
    QDmxGenericNetworkDevice(QDmxGenericNetworkDevicePrivate& d, QDmxGenericNetworkDriver* parent);
};

#endif // QDMXGENERICNETWORKCONTROLER_H
