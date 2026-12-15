#include <qdmxlib/private/qdmxgenericnetworkdriver.h>
#include <qdmxlib/private/qdmxgenericnetworkdevice.h>
#include <qdmxlib/private/qdmxgenericnetworkdriver_p.h>

QList<QDmxDevice*> QDmxGenericNetworkDriver::availableDevices() const
{
    Q_D(const QDmxGenericNetworkDriver);
    return d->convert(d->_ifaces);
}

bool QDmxGenericNetworkDriver::enabledHook()
{
    Q_D(QDmxGenericNetworkDriver);

    Q_ASSERT(d->_ifaces.isEmpty());

    for(const QNetworkInterface& iface : QNetworkInterface::allInterfaces())
    {
        for(const QNetworkAddressEntry& entry : iface.addressEntries())
        {
            //for each ip address of this computer, if it is a valid address for that protocol
            if(entry.ip().protocol() != QAbstractSocket::IPv6Protocol && !entry.ip().isLoopback())
                d->_ifaces << createDevice(iface, entry);
        }
    }

    emit availableDevicesChanged();

    return QDmxDriver::enabledHook();
}

bool QDmxGenericNetworkDriver::disabledHook()
{
    Q_D(QDmxGenericNetworkDriver);

    for(auto i : std::as_const(d->_ifaces))
        i->deleteLater();
    d->_ifaces.clear();

    emit availableDevicesChanged();

    return QDmxDriver::disabledHook();
}

QDmxGenericNetworkDriver::QDmxGenericNetworkDriver(QDmxGenericNetworkDriverPrivate& d,
                                                   QDmxManager* parent) :
    QDmxDriver(d, parent)
{
}
