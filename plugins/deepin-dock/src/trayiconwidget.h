// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef TRAYICONWIDGET_H
#define TRAYICONWIDGET_H

#include <QWidget>

class TrayIconWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TrayIconWidget(QWidget *parent = nullptr);
    ~TrayIconWidget() override = default;

    void setCastingState(bool active);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    bool m_isActive = false;
};

#endif // TRAYICONWIDGET_H
