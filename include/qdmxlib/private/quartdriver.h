#ifndef QUARTDRIVER_H
#define QUARTDRIVER_H

#include "qdmxdriver.h"

class QUartDriverPrivate;
class QUartDriver : public QDmxDriver
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QUartDriver)

    Q_PROPERTY(QString name READ name FINAL)
    Q_PROPERTY(QList<QDmxDevice*> availableDevices READ availableDevices FINAL)

public:
    QUartDriver(QDmxManager* parent = nullptr);

    QString name() const override { return "uart"; }

    QList<QDmxDevice*> availableDevices() const override;

protected:
    bool enabledHook() override;
    bool disabledHook() override;
};

#endif // QUARTDRIVER_H
