// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef TRAYICONWIDGET_H
#define TRAYICONWIDGET_H

#include <QWidget>
#include <QString>

class TrayIconWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TrayIconWidget(QWidget *parent = nullptr);
    ~TrayIconWidget() override = default;

    void setCastingState(bool active);
    void setIconStyle(const QString &style, bool persist = true);
    QString iconStyle() const { return m_iconStyle; }
    void cycleIconStyle();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void loadSavedStyle();
    void saveStyle() const;

    bool m_isActive = false;
    QString m_iconStyle = QStringLiteral("hezarfen");
};

#endif // TRAYICONWIDGET_H
