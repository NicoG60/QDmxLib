#ifndef QDMXDEVICE_H
#define QDMXDEVICE_H

#include <QObject>
#include <QVariantMap>

class QDmxDriver;
class QDmxManager;
class QDmxDevicePrivate;
class Q_DECL_EXPORT QDmxDevice : public QObject
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxDevice)

    friend class QDmxDriver;
    friend class QDmxManager;

    Q_PROPERTY(QString name READ name FINAL CONSTANT)
    Q_PROPERTY(QString displayName READ displayName FINAL CONSTANT)
    Q_PROPERTY(QDmxDriver* driver READ driver FINAL CONSTANT)
    Q_PROPERTY(bool started READ isStarted NOTIFY startedChanged FINAL)
    Q_PROPERTY(quint8 inputCount READ inputCount FINAL CONSTANT)
    Q_PROPERTY(quint8 outputCount READ outputCount FINAL CONSTANT)

public:
    QDmxDevice(QDmxDriver* parent = nullptr);
    ~QDmxDevice() override;

    virtual QString name() const = 0;
    virtual QString displayName() const { return name(); }

    QDmxDriver* driver() const;
    QDmxManager* manager() const;

    bool isStarted() const;

    Q_INVOKABLE virtual QVariantMap dumpConfig();
    Q_INVOKABLE virtual bool loadConfig(const QVariantMap& data);

    quint8 inputCount() const;
    quint8 outputCount() const;

    virtual QByteArray readInputData(quint8 port);
    virtual QByteArray readOutputData(quint8 port);

protected slots:
    bool start();
    bool stop();

    virtual void setData(quint8 port, quint16 channel, quint8 data);
    virtual void setData(quint8 port, quint16 channel, const QByteArray& data);
    virtual void setData(quint8 port, const QByteArray& data);

signals:
    void inputDataChanged(quint8 port, const QByteArray& data);
    void startedChanged(bool started);

protected:
    QDmxDevice(QDmxDevicePrivate& d, QDmxDriver* parent);

    virtual bool startHook() { return true; }
    virtual bool stopHook() { return true; }

    std::unique_ptr<QDmxDevicePrivate> d_ptr;
};

class QDmxDummyDevicePrivate;
class QDmxDummyDevice : public QDmxDevice
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxDummyDevice)

public:
    QDmxDummyDevice(QDmxDriver* parent = nullptr);

    QString name() const override { return "dummy"; }

    void setData(quint8 port, quint16 channel, quint8 data) override;
    void setData(quint8 port, quint16 channel, const QByteArray& data) override;
    void setData(quint8 port, const QByteArray& data) override;
};

#endif // QDMXDEVICE_H
