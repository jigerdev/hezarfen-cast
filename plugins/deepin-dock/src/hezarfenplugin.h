// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef HEZARFENPLUGIN_H
#define HEZARFENPLUGIN_H

#include <pluginsiteminterface_v2.h>
#include <DLabel>

#include <QObject>
#include <QScopedPointer>

class QuickTileWidget;
class TrayIconWidget;
class CastPopupApplet;

class HezarfenPlugin : public QObject, public PluginsItemInterfaceV2
{
    Q_OBJECT
    Q_INTERFACES(PluginsItemInterface PluginsItemInterfaceV2)
    Q_PLUGIN_METADATA(IID ModuleInterface_iid_V2 FILE "../metadata.json")

public:
    explicit HezarfenPlugin(QObject *parent = nullptr);
    ~HezarfenPlugin() override;

    const QString pluginName() const override;
    const QString pluginDisplayName() const override;
    void init(PluginProxyInterface *proxyInter) override;

    QWidget *itemWidget(const QString &itemKey) override;
    QWidget *itemTipsWidget(const QString &itemKey) override;
    QWidget *itemPopupApplet(const QString &itemKey) override;

    const QString itemCommand(const QString &itemKey) override;
    const QString itemContextMenu(const QString &itemKey) override;
    void invokedMenuItem(const QString &itemKey, const QString &menuId, const bool checked) override;

    int itemSortKey(const QString &itemKey) override;
    void setSortKey(const QString &itemKey, const int order) override;

    bool pluginIsAllowDisable() override { return true; }
    bool pluginIsDisable() override { return m_isDisabled; }
    void pluginStateSwitched() override;

    PluginSizePolicy pluginSizePolicy() const override { return PluginsItemInterface::Custom; }
    Dock::PluginFlags flags() const override;

    QString message(const QString &msg) override;
    void setMessageCallback(MessageCallbackFunc cb) override;

private:
    void sendActiveStateToDock(bool active);
    void sendAppletMinHeightToDock(int minHeight);

    bool m_isDisabled = false;
    MessageCallbackFunc m_msgCallback = nullptr;

    QScopedPointer<QuickTileWidget> m_quickTileWidget;
    QScopedPointer<TrayIconWidget> m_trayIconWidget;
    QScopedPointer<CastPopupApplet> m_popupApplet;
    QScopedPointer<Dtk::Widget::DLabel> m_tipsLabel;
};

#endif // HEZARFENPLUGIN_H
