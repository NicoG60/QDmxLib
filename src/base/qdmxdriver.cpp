#include <qdmxlib/private/qdmxdriver_p.h>
#include <qdmxlib/private/qdmxdriver.h>
#include <qdmxlib/private/qdmxmanager.h>

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

Q_LOGGING_CATEGORY(qdmxlibUnknownDriverCategory, "qmdxlib.driver.unknown")
Q_LOGGING_CATEGORY(qdmxlibDummyDriverCategory, "qmdxlib.driver.dummy")

class QDmxDummyDriverPrivate : public QDmxDriverPrivate
{
    Q_DECLARE_PUBLIC(QDmxDummyDriver)

public:
    QDmxDummyDriverPrivate(QDmxManager* manager) : QDmxDriverPrivate(manager) {}
    const QLoggingCategory& logCategory() const override { return qdmxlibDummyDriverCategory(); }

    QDmxDevice* _device = nullptr;
};

QDmxDriver::~QDmxDriver()
{
}

QDmxManager* QDmxDriver::manager() const
{
    return d_func()->_manager;
}

bool QDmxDriver::isEnabled() const
{
    Q_D(const QDmxDriver);
    return d->_enabled;
}

bool QDmxDriver::isLoaded() const
{
    Q_D(const QDmxDriver);
    return d->_loaded;
}

QVariantMap QDmxDriver::dumpConfig() const
{
    QVariantMap devs;
    for(auto d : availableDevices())
        devs.insert(d->name(), d->dumpConfig());

    return {
        { "enabled", d_func()->_enabled },
        { "devices", devs }
    };
}

bool QDmxDriver::loadConfig(const QVariantMap& data)
{
    bool success = true;

    auto devs = data.value("devices").toMap();
    for(auto it = devs.begin(); it != devs.end(); ++it)
    {
        auto data = it.value().toMap();
        auto dev = device(it.key());
        if(!dev)
            continue;

        success &= dev->loadConfig(data);
    }

    setEnabled(data.value("enabled", false).toBool());
    return success;
}

QDmxDevice* QDmxDriver::device(const QString& name) const
{
    auto devices = availableDevices();
    auto it = std::find_if(devices.begin(), devices.end(),
                           [&name](QDmxDevice* d){ return d->name() == name; });

    return it == devices.end() ? nullptr : *it;
}

void QDmxDriver::setEnabled(bool en)
{
    Q_D(QDmxDriver);

    qCDebug(d->logCategory) << "has been set to be" << (en ? "enabled" : "disabled");

    if(en != d->_enabled)
    {
        d->_enabled = en;

        if(d->_loaded)
        {
            if(en)
                enabledHook();
            else
                disabledHook();
        }

        emit enabledChanged(en);
    }
}

void QDmxDriver::setLoaded(bool loaded)
{
    Q_D(QDmxDriver);
    if(loaded != d->_loaded)
    {
        if(loaded)
            load();
        else
            unload();
    }
}

bool QDmxDriver::load()
{
    Q_D(QDmxDriver);

    qCDebug(d->logCategory) << "loading...";

    if(d->_loaded)
    {
        qCWarning(d->logCategory) << "driver is already loaded.";
        return true;
    }

    if(d->_enabled)
        enabledHook();

    d->_loaded = true;
    emit loadedChanged(true);
    return true;
}

bool QDmxDriver::unload()
{
    Q_D(QDmxDriver);

    qCDebug(d->logCategory) << "unloading...";

    if(!d->_loaded)
    {
        qCWarning(d->logCategory) << "driver is not loaded.";
        return true;
    }

    if(d->_enabled)
        disabledHook();

    d->_loaded = false;
    emit loadedChanged(false);
    return true;
}

QDmxDriver::QDmxDriver(QDmxDriverPrivate& d, QDmxManager* parent) :
    QObject(parent),
    d_ptr(&d)
{
    d.q_ptr = this;
}


QDmxDummyDriver::QDmxDummyDriver(QDmxManager* parent) :
    QDmxDriver(*new QDmxDummyDriverPrivate(parent), parent)
{
}

QList<QDmxDevice*> QDmxDummyDriver::availableDevices() const
{
    Q_D(const QDmxDummyDriver);
    if(d->_enabled)
        return { d->_device };
    else
        return {};
}

bool QDmxDummyDriver::enabledHook()
{
    d_func()->_device = new QDmxDummyDevice(this);
    emit availableDevicesChanged();
    return QDmxDriver::enabledHook();
}

bool QDmxDummyDriver::disabledHook()
{
    d_func()->_device->deleteLater();
    d_func()->_device = nullptr;
    emit availableDevicesChanged();
    return QDmxDriver::disabledHook();
}
