#include <qdmxlib/private/qartnetdriver.h>
#include <qdmxlib/private/qartnetdevice.h>
#include <qdmxlib/private/qdmxgenericnetworkdriver_p.h>

Q_LOGGING_CATEGORY(qdmxlibArtnetDriverCategory, "qdmxlib.driver.artnet");

class QArtnetDriverPrivate : public QDmxGenericNetworkDriverPrivate
{
    Q_DECLARE_PUBLIC(QArtnetDriver)

public:
    QArtnetDriverPrivate(QDmxManager* manager) :
        QDmxGenericNetworkDriverPrivate(manager) {}

    const QLoggingCategory& logCategory() const override { return qdmxlibArtnetDriverCategory(); }

    void sendPollReply();

    QString _shortName = "QDmxLib";
    QString _longName = "QDmxLib - ArtNet Driver";

    QArtnetDriver::StyleCode _style = QArtnetDriver::Controller;

    QMap<QString, quint16> _artnetAddresses;
};

void QArtnetDriverPrivate::sendPollReply()
{
    for(auto dev : std::as_const(_ifaces))
    {
        if(dev->isStarted())
            static_cast<QArtnetDevice*>(dev)->sendPollReply();
    }
}

QArtnetDriver::QArtnetDriver(QDmxManager* parent) :
    QDmxGenericNetworkDriver(*new QArtnetDriverPrivate(parent), parent)
{

}

QVariantMap QArtnetDriver::dumpCongig() const
{
    Q_D(const QArtnetDriver);

    auto data = QDmxGenericNetworkDriver::dumpCongig();
    data["short_name"] = d->_shortName;
    data["long_name"] = d->_longName;

    switch(d->_style)
    {
    default:
    case QArtnetDriver::Node:
        data["style"] = "node";
        break;

    case QArtnetDriver::Controller:
        data["style"] = "controller";
        break;

    case QArtnetDriver::Media:
        data["style"] = "media";
        break;

    case QArtnetDriver::Route:
        data["style"] = "route";
        break;

    case QArtnetDriver::Backup:
        data["style"] = "backup";
        break;

    case QArtnetDriver::Config:
        data["style"] = "config";
        break;

    case QArtnetDriver::Visual:
        data["style"] = "visual";
        break;
    }

    QVariantMap addresses;
    for(auto it = d->_artnetAddresses.begin(); it != d->_artnetAddresses.end(); ++it)
        addresses[it.key()] = it.value();

    data["addresses"] = addresses;

    return data;
}

bool QArtnetDriver::loadConfig(const QVariantMap& data)
{
    Q_D(QArtnetDriver);

    setShortName(data.value("short_name", d->_shortName).toString());
    setLongName(data.value("long_name", d->_longName).toString());

    auto s = data.value("style").toString();
    if(s == "controller")
        setStyle(QArtnetDriver::Controller);
    else if(s == "media")
        setStyle(QArtnetDriver::Media);
    else if(s == "route")
        setStyle(QArtnetDriver::Route);
    else if(s == "backup")
        setStyle(QArtnetDriver::Backup);
    else if(s == "config")
        setStyle(QArtnetDriver::Config);
    else if(s == "visual")
        setStyle(QArtnetDriver::Visual);
    else if(s == "node")
        setStyle(QArtnetDriver::Node);

    auto addresses = data.value("addresses").toMap();
    d->_artnetAddresses.clear();
    for(auto it = addresses.begin(); it != addresses.end(); ++it)
        d->_artnetAddresses.insert(it.key(), it.value().toInt());

    return QDmxGenericNetworkDriver::loadConfig(data);
}

quint16 QArtnetDriver::artnetAddress(const QString& iface) const
{
    return d_func()->_artnetAddresses.value(iface, 0);
}

QString QArtnetDriver::shortName() const
{
    return d_func()->_shortName;
}

void QArtnetDriver::setShortName(const QString& n)
{
    Q_D(QArtnetDriver);
    if(n != d->_shortName)
    {
        d->_shortName = n;
        d->sendPollReply();
        emit shortNameChanged();
    }
}

QString QArtnetDriver::longName() const
{
    return d_func()->_longName;
}

void QArtnetDriver::setLongName(const QString& n)
{
    Q_D(QArtnetDriver);
    if(n != d->_longName)
    {
        d->_longName = n;
        d->sendPollReply();
        emit longNameChanged();
    }
}

QArtnetDriver::StyleCode QArtnetDriver::style() const
{
    return d_func()->_style;
}

void QArtnetDriver::setStyle(StyleCode c)
{
    Q_D(QArtnetDriver);
    if(c != d->_style)
    {
        d->_style = c;
        d->sendPollReply();
        emit styleChanged();
    }
}

QDmxGenericNetworkDevice* QArtnetDriver::createDevice(const QNetworkInterface& iface,
                                                      const QNetworkAddressEntry& entry)
{
    return new QArtnetDevice(iface, entry, this);
}
