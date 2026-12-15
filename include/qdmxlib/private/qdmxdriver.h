#ifndef QDMXDRIVER_H
#define QDMXDRIVER_H

#include "qdmxdevice.h"
#include "qdmxlib_global.h"

#include <QVariantMap>

class QDmxManager;
class QDmxDriverPrivate;
class Q_DECL_EXPORT QDmxDriver : public QObject
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxDriver)

    Q_PROPERTY(QString name READ name FINAL CONSTANT)
    Q_PROPERTY(QString displayName READ displayName FINAL CONSTANT)
    Q_PROPERTY(bool enabled READ isEnabled WRITE setEnabled NOTIFY enabledChanged FINAL)
    Q_PROPERTY(bool loaded READ isLoaded WRITE setLoaded NOTIFY loadedChanged FINAL)
    Q_PROPERTY(QList<QDmxDevice*> availableDevices READ availableDevices NOTIFY availableDevicesChanged FINAL)

public:
    ~QDmxDriver() override;

    virtual QString name() const = 0;
    virtual QString displayName() const { return name(); }

    QDmxManager* manager() const;

    bool isEnabled() const;
    bool isLoaded() const;

    Q_INVOKABLE virtual QVariantMap dumpCongig() const;
    Q_INVOKABLE virtual bool loadConfig(const QVariantMap& data);

    virtual QList<QDmxDevice*> availableDevices() const = 0;

    QDmxDevice* device(const QString& name) const;

public slots:
    void setEnabled(bool en);
    void setLoaded(bool loaded);
    bool load();
    bool unload();

signals:
    void availableDevicesChanged();
    void enabledChanged(bool en);
    void loadedChanged(bool st);

protected:
    QDmxDriver(QDmxDriverPrivate& d, QDmxManager* parent);

    std::unique_ptr<QDmxDriverPrivate> d_ptr;

    virtual bool enabledHook() { return true; }
    virtual bool disabledHook() { return true; }
};

class QDmxDummyDriverPrivate;
class Q_DECL_EXPORT QDmxDummyDriver : public QDmxDriver
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxDummyDriver)

public:
    QDmxDummyDriver(QDmxManager* parent = nullptr);
    ~QDmxDummyDriver() override = default;

    QString name() const override { return "dummy"; };

    QList<QDmxDevice*> availableDevices() const override;

protected:
    bool enabledHook() override;
    bool disabledHook() override;
};

#endif // QDMXDRIVER_H
