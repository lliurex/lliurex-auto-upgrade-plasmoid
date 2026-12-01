#ifndef PLASMA_LLIUREX_AUTO_UPGRADE_WIDGET_H
#define PLASMA_LLIUREX_AUTO_UPGRADE_WIDGET_H

#include <QObject>
#include <QPointer>
#include <QDBusInterface>
#include <QDBusMessage>
#include <QDBusError>

#include <QtQml/qqmlregistration.h>

#include "LliurexAutoUpgradeWidgetUtils.h"


class QTimer;
class KNotification;
class AsyncDbus;


class LliurexAutoUpgradeWidget : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    /**
     * System tray icon states.
     */
    enum TrayStatus {
        ActiveStatus=0,
        PassiveStatus,
        HiddenStatus
    };


    Q_PROPERTY(TrayStatus status READ status NOTIFY statusChanged)
    Q_PROPERTY(QString toolTip READ toolTip NOTIFY toolTipChanged)
    Q_PROPERTY(QString subToolTip READ subToolTip NOTIFY subToolTipChanged)
    Q_PROPERTY(QString iconName READ iconName NOTIFY iconNameChanged)
    Q_PROPERTY(QString iconNamePh READ iconNamePh NOTIFY iconNamePhChanged)
    Q_PROPERTY(QString messagePh READ messagePh NOTIFY messagePhChanged)
    Q_PROPERTY(bool showDetailsBtn READ showDetailsBtn NOTIFY showDetailsBtnChanged)
    Q_PROPERTY(int currentStackIndex READ currentStackIndex NOTIFY currentStackIndexChanged)
    Q_PROPERTY(QStringList lastInstalledPkg READ lastInstalledPkg NOTIFY lastInstalledPkgChanged)
    Q_ENUMS(TrayStatus)


    explicit LliurexAutoUpgradeWidget(QObject *parent = nullptr);
    ~LliurexAutoUpgradeWidget();

    TrayStatus status() const;
    void changeTryIconState (int state);
    void setStatus(TrayStatus status);

    QString toolTip() const;
    void setToolTip(const QString &toolTip);

    QString subToolTip() const;
    void setSubToolTip(const QString &subToolTip);

    QString iconName() const;
    void setIconName(const QString &name);

    QString iconNamePh() const;
    void setIconNamePh(const QString &name);

    QString messagePh() const;
    void setMessagePh(const QString &message);

    bool showDetailsBtn();
    void setShowDetailsBtn(bool);

    int currentStackIndex();
    void setCurrentStackIndex(int);

    QStringList lastInstalledPkg();
    void setLastInstalledPkg(QStringList lastInstalledPkgChanged);

public slots:

    void manageNavigation(int stackIndex);
    
signals:
   
    void toolTipChanged();
    void subToolTipChanged();
    void iconNameChanged();
    void iconNamePhChanged();
    void messagePhChanged();
    void statusChanged();
    void showDetailsBtnChanged();
    void currentStackIndexChanged();
    void lastInstalledPkgChanged();
 
private:

    TrayStatus m_status = PassiveStatus;

    int m_currentStackIndex = 0;
    bool m_showDetailsBtn = false;
    bool showUpdatedNotification = false;
    bool m_isSending = false;
    bool m_pendingClose = false;
    bool m_pendingResend = false;

    QString m_iconName = QStringLiteral("lliurex-auto-upgrade-warning");
    QString m_iconNamePh = QStringLiteral("lliurex-auto-upgrade-warning");
    QString m_messagePh;
    QString m_toolTip;
    QString m_subToolTip;
    QStringList m_lastInstalledPkg;
    QString notificationTitle;
    QString notificationBody;
    QString notificationHead;
    QString notificationFoot;
    QString updateFoot;
    QString restartFoot;
    QString updateLimitFoot;
    QString turnOffWarning;
    QString lastUpgradeDownloaded;
    QString lastUpgradeInstalled;
    QString lastUpgradeItem;
    uint lastNotificationId;

    LliurexAutoUpgradeWidgetUtils *m_utils;
    QPointer<KNotification> m_notification;
    
    void plasmoidMode();
    void disableApplet();
    void closeAllNotifications();
    void sendNotification();
    void closeNotificationForced();

private slots:
    
    void handleStartFinished(bool showWidget,bool startOk);
    void manageState(LliurexAutoUpgradeWidgetUtils::UpgradeAction actionCode,const QString& lastExecutionTime,const QString& waitTime,const QString& upgradeItem,const QString& lliurexVersion);
    void enableWidget(bool success,QString error);
    void onNotificationClosed (uint id, uint reason);
    void onNotificationSent (const QDBusMessage &reply);
    void onNotificationError (const QDBusError &error);

};


#endif // PLASMA_LLIUREX_AUTO_UPGRADE_WIDGET_H
