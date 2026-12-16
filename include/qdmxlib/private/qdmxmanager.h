#ifndef QDMXMANAGER_H
#define QDMXMANAGER_H

#include <QObject>
#include <QList>
#include <QLoggingCategory>

#include "qdmxlib_global.h"
#include "qdmxdriver.h"
#include "qdmxdevice.h"

struct QDmxPatchInfo
{
    Q_GADGET

public:
    quint8 universe;
    QDmxDevice* device;
    quint8 port;

    Q_PROPERTY(quint8 universe MEMBER universe)
    Q_PROPERTY(QDmxDevice* device MEMBER device)
    Q_PROPERTY(quint8 port MEMBER port)
};

class QDmxManagerPrivate;
class QDMXLIB_EXPORT QDmxManager : public QObject
{
    Q_OBJECT

    Q_DECLARE_PRIVATE(QDmxManager);

public:
    enum MergeType
    {
        HTP,
        LTP,
        LoTP
    };
    Q_ENUM(MergeType)

    enum PortType
    {
        Input,
        Output
    };
    Q_ENUM(PortType)

protected:
    QDmxManager(QObject* parent = nullptr);

public:
    ~QDmxManager() override;

    static QDmxManager* instance();

    Q_INVOKABLE bool init();
    Q_INVOKABLE bool isInitialised() const;
    Q_INVOKABLE bool teardown();

    Q_INVOKABLE QVariantMap dumpConfig() const;
    Q_INVOKABLE bool loadConfig(const QVariantMap& data);

    Q_INVOKABLE QList<QDmxDriver*> availableDrivers() const;
    Q_INVOKABLE QList<QDmxDevice*> availableDevices() const;

    template<class T = QDmxDriver>
    T* driver(const QString& name) const
    {
        auto drivers = availableDrivers();
        auto it = std::find_if(drivers.begin(), drivers.end(),
                               [&name](QDmxDriver* dr){ return dr->name() == name; });

        return it == drivers.end() ? nullptr :
                                     dynamic_cast<T*>(*it);
    }

    template<class T = QDmxDevice>
    T* device(const QString& driver, const QString& name) const
    {
        auto dr = this->driver(driver);

        return dr ? dynamic_cast<T*>(dr->device(name))
                  : nullptr;
    }

    Q_INVOKABLE QDmxDriver* getDriver(const QString& name) const { return driver(name); }
    Q_INVOKABLE QDmxDevice* getDevice(const QString& driver, const QString& name) const { return device(driver, name); }

    Q_INVOKABLE bool patch(QDmxDevice* device, quint8 port, quint8 universe, MergeType type = LTP);
    Q_INVOKABLE bool patch(const QString& driver, const QString& name, quint8 port, quint8 universe, MergeType type = LTP);

    Q_INVOKABLE bool patch(PortType portType, QDmxDevice* device, quint8 port, quint8 universe, MergeType type = LTP);
    Q_INVOKABLE bool patch(PortType portType, const QString& driver, const QString& name, quint8 port, quint8 universe, MergeType type = LTP);

    Q_INVOKABLE void setMergeType(quint8 universe, MergeType type);

    Q_INVOKABLE bool isPatched(quint8 universe) const;
    Q_INVOKABLE bool isPatched(QDmxDevice* device, quint8 port) const;
    Q_INVOKABLE bool isPatched(QDmxDevice* device) const;
    Q_INVOKABLE bool isPatched(const QString& driver, const QString& name, quint8 port) const;
    Q_INVOKABLE bool isPatched(const QString& driver, const QString& name) const;
    Q_INVOKABLE bool isPatched(const QString& driver) const;
    Q_INVOKABLE bool isPatched(QDmxDriver* driver) const;

    Q_INVOKABLE bool isPatched(PortType portType, quint8 universe) const;
    Q_INVOKABLE bool isPatched(PortType portType, QDmxDevice* device, quint8 port) const;
    Q_INVOKABLE bool isPatched(PortType portType, QDmxDevice* device) const;
    Q_INVOKABLE bool isPatched(PortType portType, const QString& driver, const QString& name, quint8 port) const;
    Q_INVOKABLE bool isPatched(PortType portType, const QString& driver, const QString& name) const;
    Q_INVOKABLE bool isPatched(PortType portType, const QString& driver) const;
    Q_INVOKABLE bool isPatched(PortType portType, QDmxDriver* driver) const;

    Q_INVOKABLE bool patchedUniverse(PortType portType, QDmxDevice* device, quint8 port, quint8& universe) const;
    Q_INVOKABLE bool patchedUniverse(PortType portType, const QString& driver, const QString& name, quint8 port, quint8& universe) const;

    Q_INVOKABLE bool unpatch(quint8 universe);
    Q_INVOKABLE bool unpatch(QDmxDevice* device, quint8 port);
    Q_INVOKABLE bool unpatch(QDmxDevice* device);
    Q_INVOKABLE bool unpatch(const QString& driver, const QString& name, quint8 port);
    Q_INVOKABLE bool unpatch(const QString& driver, const QString& name);
    Q_INVOKABLE bool unpatch(const QString& driver);
    Q_INVOKABLE bool unpatch(QDmxDriver* driver);

    Q_INVOKABLE bool unpatch(PortType portType, quint8 universe);
    Q_INVOKABLE bool unpatch(PortType portType, QDmxDevice* device, quint8 port);
    Q_INVOKABLE bool unpatch(PortType portType, QDmxDevice* device);
    Q_INVOKABLE bool unpatch(PortType portType, const QString& driver, const QString& name, quint8 port);
    Q_INVOKABLE bool unpatch(PortType portType, const QString& driver, const QString& name);
    Q_INVOKABLE bool unpatch(PortType portType, const QString& driver);
    Q_INVOKABLE bool unpatch(PortType portType, QDmxDriver* driver);

    Q_INVOKABLE QList<QDmxPatchInfo> patchInfo(PortType portType) const;
    Q_INVOKABLE QList<QDmxPatchInfo> patchInfo(PortType portType, quint8 universe) const;

    Q_INVOKABLE QByteArray readInputData(quint8 universe) const;
    Q_INVOKABLE QByteArray readOutputData(quint8 universe) const;

    Q_INVOKABLE QList<quint8> patchedUniverses(PortType portType) const;

public slots:
    bool writeData(quint8 universe, quint16 channel, quint8 data);
    bool writeData(quint8 universe, quint16 channel, const QByteArray& data);
    bool writeData(quint8 universe, const QByteArray& data);

protected slots:
    void deviceInputDataChanged(quint8 port, const QByteArray& data);

signals:
    void patchChanged(QDmxManager::PortType portType);
    void availableDevicesChanged();
    void inputDataChanged(quint8 universe, const QByteArray& data);
    void outputDataChanged(quint8 universe, const QByteArray& data);

protected:
    std::unique_ptr<QDmxManagerPrivate> d_ptr;
};

#endif // QDMXMANAGER_H
