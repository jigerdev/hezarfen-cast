// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef QUICKTILEWIDGET_H
#define QUICKTILEWIDGET_H

#include <QWidget>
#include <QString>

class QuickTileWidget : public QWidget
{
    Q_OBJECT
public:
    explicit QuickTileWidget(QWidget *parent = nullptr);
    ~QuickTileWidget() override = default;

    void setCastingState(bool active, const QString &subtitle);
    bool isCasting() const { return m_isActive; }

signals:
    void iconClicked();
    void panelClicked();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool m_isActive = false;
    bool m_isHovered = false;
    bool m_pressedOnIcon = false;
    QString m_title;
    QString m_subtitle;
};

#endif // QUICKTILEWIDGET_H
