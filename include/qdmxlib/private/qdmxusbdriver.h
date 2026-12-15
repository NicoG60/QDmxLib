#ifndef QDMXUSBDRIVER_H
#define QDMXUSBDRIVER_H

#include <qdmxlib/QDmxDriver>

class QDmxUsbDriverPrivate;
class Q_DECL_EXPORT QDmxUsbDriver : public QDmxDriver
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxUsbDriver)

    Q_PROPERTY(QList<QDmxUsbDriver::Backend> availableBackends READ availableBackends FINAL CONSTANT)

public:
    enum Backend
    {
        LibFTDI,
        FTD2XX,
        Serial
    };
    Q_ENUM(Backend)

public:
    QDmxUsbDriver(QDmxManager* parent = nullptr);
    ~QDmxUsbDriver() override = default;

    QString name() const override { return "dmxusb"; }

    QList<QDmxDevice*> availableDevices() const override;
    QList<Backend> availableBackends() const;

protected slots:
    void pollDevices();

protected:
    QDmxUsbDriver(QDmxUsbDriverPrivate& d, QDmxManager* parent);

    bool enabledHook() override;
    bool disabledHook() override;
};

#endif // QDMXUSBDRIVER_H
