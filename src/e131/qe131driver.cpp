#include <qdmxlib/private/qe131driver.h>
#include <qdmxlib/private/qe131device.h>
#include <qdmxlib/private/qdmxgenericnetworkdriver_p.h>

#include <QLoggingCategory>

Q_LOGGING_CATEGORY(qdmxlibE313Driver, "qdmxlib.driver.e131");

class QE131DriverPrivate : public QDmxGenericNetworkDriverPrivate
{
    Q_DECLARE_PUBLIC(QE131Driver)

public:
    QE131DriverPrivate(QDmxManager* manager) :
        QDmxGenericNetworkDriverPrivate(manager)
    {}

    const QLoggingCategory& logCategory() const override { return qdmxlibE313Driver(); }

    QString _sourceName = "QDmxLib";
};

QE131Driver::QE131Driver(QDmxManager* parent) :
    QDmxGenericNetworkDriver(*new QE131DriverPrivate(parent), parent)
{

}

QVariantMap QE131Driver::dumpCongig() const
{
    auto data = QDmxGenericNetworkDriver::dumpCongig();
    data["source_name"] = d_func()->_sourceName;
    return data;
}

bool QE131Driver::loadConfig(const QVariantMap& data)
{
    setSourceName(data.value("source_name", sourceName()).toString());
    return QDmxGenericNetworkDriver::loadConfig(data);
}

QString QE131Driver::sourceName() const
{
    return d_func()->_sourceName;
}

void QE131Driver::setSourceName(const QString& n)
{
    Q_D(QE131Driver);
    if(d->_sourceName != n)
    {
        d->_sourceName = n;
        emit sourceNameChanged();
    }
}

QDmxGenericNetworkDevice* QE131Driver::createDevice(const QNetworkInterface& iface,
                                                    const QNetworkAddressEntry& entry)
{
    return new QE131Device(iface, entry, this);
}
