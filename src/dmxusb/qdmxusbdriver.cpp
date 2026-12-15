#include <qdmxlib/private/qdmxusbdriver.h>
#include <qdmxlib/private/qdmxusbdevice.h>
#include <qdmxlib/private/qdmxmanager.h>
#include <qdmxlib/private/qdmxdriver_p.h>

#include <QTimer>
#include <QPointer>
#include <QLoggingCategory>

#ifdef QDMXLIB_HAS_FTDI
#include <qdmxlib/private/qdmxftdibackend_p.h>
#endif

#ifdef QDMXLIB_HAS_FTD2XX
#include <qdmxlib/private/qdmxftd2xxbackend_p.h>
#endif

#ifdef QDMXLIB_HAS_QTSERIAL
#include <qdmxlib/private/qdmxserialbackend_p.h>
#endif

Q_LOGGING_CATEGORY(qdmxlibUsbDriver, "qdmxlib.driver.usb");

class QDmxUsbDriverPrivate : public QDmxDriverPrivate
{
    Q_DECLARE_PUBLIC(QDmxUsbDriver);

public:
    QDmxUsbDriverPrivate(QDmxManager* manager) :
        QDmxDriverPrivate(manager),
        _pollTimer(new QTimer)
    {}

    const QLoggingCategory& logCategory() const override { return qdmxlibUsbDriver(); }

    // got to have that as a pointer otherwise it gets deleted twice...
    // the reasoning being that it gets clears by QCoreApplication when it's
    // deleting all its children (or all the object created without a parent)
    // and then gets cleared up again when this very object gets destructed
    // therefor we must use a dynamically allocated obejct
    // i dont like how that means theres  a window of execution where this has
    // been cleared by the application cleanup process but still can be accessed
    QTimer* _pollTimer = nullptr;
    QList<QDmxUsbDevice*> _devices;
};

QDmxUsbDriver::QDmxUsbDriver(QDmxManager* parent) :
    QDmxDriver(*new QDmxUsbDriverPrivate(parent), parent)
{
    Q_D(QDmxUsbDriver);
    d->_pollTimer->setInterval(2000);
    d->_pollTimer->setTimerType(Qt::VeryCoarseTimer);

    connect(d->_pollTimer, &QTimer::timeout,
            this, &QDmxUsbDriver::pollDevices);
}

QList<QDmxDevice*> QDmxUsbDriver::availableDevices() const
{
    Q_D(const QDmxUsbDriver);
    return d->convert(d->_devices);
}

QList<QDmxUsbDriver::Backend> QDmxUsbDriver::availableBackends() const
{
    QList<QDmxUsbDriver::Backend> backends;

#ifdef QDMXLIB_HAS_FTDI
    backends << LibFTDI;
#endif

#ifdef QDMXLIB_HAS_FTD2XX
    backends << FTD2XX;
#endif

#ifdef QDMXLIB_HAS_QTSERIAL
    backends << Serial;
#endif

    return backends;
}

void QDmxUsbDriver::pollDevices()
{
    Q_D(QDmxUsbDriver);

    bool shouldEmit = false;

#ifdef QDMXLIB_HAS_FTDI
    shouldEmit |= QDmxFTDIBackend::pollDevices(d->_devices, this);
#endif

#ifdef QDMXLIB_HAS_FTD2XX
    shouldEmit |= QDmxFTD2XXBackend::pollDevices(d->_devices, this);
#endif

#ifdef QDMXLIB_HAS_QTSERIAL
    shouldEmit |= QDmxSerialBackend::pollDevices(d->_devices, this);
#endif

    if(shouldEmit)
        emit availableDevicesChanged();
}

QDmxUsbDriver::QDmxUsbDriver(QDmxUsbDriverPrivate& d, QDmxManager* parent) :
    QDmxDriver(d, parent)
{
}

bool QDmxUsbDriver::enabledHook()
{
    pollDevices();

    d_func()->_pollTimer->start();

    return true;
}

bool QDmxUsbDriver::disabledHook()
{
    Q_D(QDmxUsbDriver);

    d->_pollTimer->stop();

    for(auto dev : std::as_const(d->_devices))
        delete dev;
    d->_devices.clear();

    emit availableDevicesChanged();

    return true;
}
