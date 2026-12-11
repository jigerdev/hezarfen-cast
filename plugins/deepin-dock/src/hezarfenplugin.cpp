// SPDX-License-Identifier: GPL-3.0-or-later
#include "hezarfenplugin.h"
#include "quicktilewidget.h"
#include "trayiconwidget.h"
#include "castpopupapplet.h"
#include "i18n.h"

#include <constants.h>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

DWIDGET_USE_NAMESPACE
using HezarfenI18n::trEn;

static const QString kItemKey = QStringLiteral("hezarfen-cast-key");

HezarfenPlugin::HezarfenPlugin(QObject *parent)
    : QObject(parent)
{
}

HezarfenPlugin::~HezarfenPlugin() = default;

const QString HezarfenPlugin::pluginName() const
{
    // Deepin 25 QuickPanelProxyModel filters QuickPanel items against the
    // org.deepin.ds.dock.tray quickPlugins whitelist. Using "media" with
    // sortKey=1 places our full-width 310x60 tile at pluginOrder 301 (right
    // above Music at 311, Brightness at 312, and Sound at 313) and ensures
    // SubPluginPage resolves getTitle("media") to our pluginDisplayName().
    return QStringLiteral("media");
}

const QString HezarfenPlugin::pluginDisplayName() const
{
    return trEn("Ekran Yansıtma", "Screen Mirroring");
}

Dock::PluginFlags HezarfenPlugin::flags() const
{
    // Deepin 25 libdde-trayplugin-interface.so.2 bitmask:
    //   0x0002 = Quick + Tray item creation in WidgetPlugin::itemAdded
    //   0x0100 = Full-width 310x60 QuickPanel card (surfaceLayoutType = 4)
    //   0x0e00 = Attribute_Normal (CanDrag | CanInsert | CanSetting)
    //   0x1000 = Attribute_ForceDock (pinned on Dock tray)
    return static_cast<Dock::PluginFlags>(0x1f02);
}

void HezarfenPlugin::init(PluginProxyInterface *proxyInter)
{
    m_proxyInter = proxyInter;

    m_quickTileWidget.reset(new QuickTileWidget());
    m_trayIconWidget.reset(new TrayIconWidget());
    m_popupApplet.reset(new CastPopupApplet());
    m_tipsLabel.reset(new DLabel(trEn("Ekran Yansıtma (Hazır)", "Screen Mirroring (Ready)")));
    m_tipsLabel->setContentsMargins(8, 4, 8, 4);

    connect(m_quickTileWidget.data(), &QuickTileWidget::iconClicked, this, [this]() {
        if (m_quickTileWidget->isCasting()) {
            m_popupApplet->stopCasting();
        } else if (m_proxyInter) {
            m_popupApplet->refreshAll();
            m_proxyInter->requestSetAppletVisible(this, kItemKey, true);
        }
    });

    connect(m_quickTileWidget.data(), &QuickTileWidget::panelClicked, this, [this]() {
        if (m_proxyInter) {
            m_popupApplet->refreshAll();
            m_proxyInter->requestSetAppletVisible(this, kItemKey, true);
        }
    });

    connect(m_popupApplet.data(), &CastPopupApplet::castingStateChanged,
            this, [this](bool active, const QString &subtitle, const QString &tooltip) {
                if (m_quickTileWidget) {
                    m_quickTileWidget->setCastingState(active, subtitle);
                }
                if (m_trayIconWidget) {
                    m_trayIconWidget->setCastingState(active);
                }
                if (m_tipsLabel) {
                    m_tipsLabel->setText(tooltip);
                }
                sendActiveStateToDock(active);
            });

    connect(m_popupApplet.data(), &CastPopupApplet::appletHeightChanged,
            this, &HezarfenPlugin::sendAppletMinHeightToDock);

    if (m_proxyInter && !m_isDisabled) {
        m_proxyInter->itemAdded(this, kItemKey);
    }

    sendAppletMinHeightToDock(450);
    sendActiveStateToDock(false);
}

QWidget *HezarfenPlugin::itemWidget(const QString &itemKey)
{
    if (itemKey == Dock::QUICK_ITEM_KEY) {
        return m_quickTileWidget.data();
    }
    if (itemKey == kItemKey) {
        return m_trayIconWidget.data();
    }
    return nullptr;
}

QWidget *HezarfenPlugin::itemTipsWidget(const QString &itemKey)
{
    if (itemKey == kItemKey) {
        return m_tipsLabel.data();
    }
    return nullptr;
}

QWidget *HezarfenPlugin::itemPopupApplet(const QString &itemKey)
{
    if (itemKey == kItemKey || itemKey == Dock::QUICK_ITEM_KEY) {
        return m_popupApplet.data();
    }
    return nullptr;
}

const QString HezarfenPlugin::itemCommand(const QString &itemKey)
{
    Q_UNUSED(itemKey)
    return QString();
}

const QString HezarfenPlugin::itemContextMenu(const QString &itemKey)
{
    if (itemKey != kItemKey) {
        return QString();
    }

    QJsonArray items;
    {
        QJsonObject scanItem;
        scanItem[QStringLiteral("itemId")] = QStringLiteral("scan");
        scanItem[QStringLiteral("itemText")] = trEn("TV ve Alıcıları Yeniden Tara", "Rescan TVs & Receivers");
        scanItem[QStringLiteral("isActive")] = true;
        items.append(scanItem);
    }
    {
        QJsonObject webItem;
        webItem[QStringLiteral("itemId")] = QStringLiteral("web");
        webItem[QStringLiteral("itemText")] = trEn("Akıllı TV Tarayıcı Alıcısını Aç", "Open Smart TV Web Receiver");
        webItem[QStringLiteral("isActive")] = true;
        items.append(webItem);
    }
    {
        const QString cur = m_trayIconWidget ? m_trayIconWidget->iconStyle() : QStringLiteral("hezarfen");
        QJsonObject iconItem;
        iconItem[QStringLiteral("itemId")] = QStringLiteral("cycle-icon");
        iconItem[QStringLiteral("itemText")] = trEn("Tepsi İkonunu Değiştir (%1)", "Switch Tray Icon (%1)").arg(cur);
        iconItem[QStringLiteral("isActive")] = true;
        items.append(iconItem);
    }
    if (m_quickTileWidget && m_quickTileWidget->isCasting()) {
        QJsonObject stopItem;
        stopItem[QStringLiteral("itemId")] = QStringLiteral("stop");
        stopItem[QStringLiteral("itemText")] = trEn("Ekran Yansıtmayı Durdur", "Stop Screen Mirroring");
        stopItem[QStringLiteral("isActive")] = true;
        items.append(stopItem);
    }

    QJsonObject menu;
    menu[QStringLiteral("items")] = items;
    menu[QStringLiteral("checkableMenu")] = false;
    menu[QStringLiteral("singleCheck")] = false;

    return QString::fromUtf8(QJsonDocument(menu).toJson(QJsonDocument::Compact));
}

void HezarfenPlugin::invokedMenuItem(const QString &itemKey, const QString &menuId, const bool checked)
{
    Q_UNUSED(itemKey)
    Q_UNUSED(checked)

    if (!m_popupApplet) {
        return;
    }

    if (menuId == Dock::QUICK_TOP_ACTION || menuId == QStringLiteral("scan")) {
        m_popupApplet->triggerScan();
    } else if (menuId == QStringLiteral("web")) {
        m_popupApplet->openWebReceiver();
    } else if (menuId == QStringLiteral("cycle-icon")) {
        if (m_trayIconWidget) {
            m_trayIconWidget->cycleIconStyle();
        }
    } else if (menuId == QStringLiteral("stop")) {
        m_popupApplet->stopCasting();
    }
}

int HezarfenPlugin::itemSortKey(const QString &itemKey)
{
    Q_UNUSED(itemKey)
    return 1;
}

void HezarfenPlugin::setSortKey(const QString &itemKey, const int order)
{
    if (!m_proxyInter) {
        return;
    }
    const QString key = QStringLiteral("pos_%1_%2").arg(itemKey).arg(Dock::Efficient);
    m_proxyInter->saveValue(this, key, order);
}

void HezarfenPlugin::pluginStateSwitched()
{
    m_isDisabled = !m_isDisabled;
    if (!m_proxyInter) {
        return;
    }
    if (m_isDisabled) {
        m_proxyInter->itemRemoved(this, kItemKey);
    } else {
        m_proxyInter->itemAdded(this, kItemKey);
    }
}

QString HezarfenPlugin::message(const QString &msg)
{
    const QJsonDocument doc = QJsonDocument::fromJson(msg.toUtf8());
    if (!doc.isObject()) {
        return QStringLiteral("{}");
    }
    const QJsonObject obj = doc.object();
    const QString msgType = obj.value(Dock::MSG_TYPE).toString();

    if (msgType == Dock::MSG_GET_SUPPORT_FLAG) {
        QJsonObject ret;
        ret[Dock::MSG_TYPE] = Dock::MSG_GET_SUPPORT_FLAG;
        ret[Dock::MSG_DATA] = true;
        return QString::fromUtf8(QJsonDocument(ret).toJson(QJsonDocument::Compact));
    }

    if (msgType == Dock::MSG_APPLET_CONTAINER) {
        if (m_popupApplet) {
            m_popupApplet->refreshAll();
        }
    } else if (msgType == Dock::MSG_SET_APPLET_MIN_HEIGHT) {
        const int minHeight = obj.value(Dock::MSG_DATA).toInt(520);
        if (m_popupApplet && minHeight > 300) {
            m_popupApplet->updateEmbedMinHeight(minHeight);
        }
    }

    return QStringLiteral("{}");
}

void HezarfenPlugin::setMessageCallback(MessageCallbackFunc cb)
{
    m_msgCallback = cb;
}

void HezarfenPlugin::sendActiveStateToDock(bool active)
{
    if (!m_msgCallback) {
        return;
    }
    QJsonObject msg;
    msg[Dock::MSG_TYPE] = Dock::MSG_ITEM_ACTIVE_STATE;
    msg[Dock::MSG_DATA] = active;
    m_msgCallback(this, QString::fromUtf8(QJsonDocument(msg).toJson(QJsonDocument::Compact)));
}

void HezarfenPlugin::sendAppletMinHeightToDock(int minHeight)
{
    if (!m_msgCallback) {
        return;
    }
    QJsonObject msg;
    msg[Dock::MSG_TYPE] = Dock::MSG_SET_APPLET_MIN_HEIGHT;
    msg[Dock::MSG_DATA] = minHeight;
    m_msgCallback(this, QString::fromUtf8(QJsonDocument(msg).toJson(QJsonDocument::Compact)));
}
