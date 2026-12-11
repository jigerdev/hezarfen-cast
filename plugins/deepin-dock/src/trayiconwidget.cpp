// SPDX-License-Identifier: GPL-3.0-or-later
#include "trayiconwidget.h"

#include <DGuiApplicationHelper>
#include <QPainter>
#include <QPainterPath>

DGUI_USE_NAMESPACE

TrayIconWidget::TrayIconWidget(QWidget *parent)
    : QWidget(parent)
{
    // Match Deepin 25 TRAY_PLUGIN_ITEM_FIXED_WIDTH / HEIGHT (16x16) so the icon aligns evenly with native tray items
    setFixedSize(16, 16);
    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);

    connect(DGuiApplicationHelper::instance(), &DGuiApplicationHelper::themeTypeChanged,
            this, QOverload<>::of(&TrayIconWidget::update));
}

void TrayIconWidget::setCastingState(bool active)
{
    if (m_isActive != active) {
        m_isActive = active;
        update();
    }
}

void TrayIconWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    const bool isDark = (DGuiApplicationHelper::instance()->themeType() == DGuiApplicationHelper::DarkType);
    const QColor iconColor = m_isActive
                                 ? QColor(0, 129, 255)
                                 : (isDark ? QColor(245, 247, 250, 230) : QColor(30, 35, 42, 230));

    // Scale vector art centered inside the actual widget rect (16x16 standard)
    const qreal side = qMin(width(), height());
    const qreal ox = (width() - side) * 0.5;
    const qreal oy = (height() - side) * 0.5;
    p.translate(ox, oy);
    p.scale(side / 16.0, side / 16.0);

    QPen pen(iconColor, 1.35, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);

    // Centered TV Screen outline inside 16x16 (x: 1.5..14.5, y: 2.5..13.5)
    QPainterPath tv;
    tv.moveTo(1.5, 6.4);
    tv.lineTo(1.5, 3.8);
    tv.quadTo(1.5, 2.5, 2.8, 2.5);
    tv.lineTo(13.2, 2.5);
    tv.quadTo(14.5, 2.5, 14.5, 3.8);
    tv.lineTo(14.5, 12.2);
    tv.quadTo(14.5, 13.5, 13.2, 13.5);
    tv.lineTo(8.8, 13.5);
    p.drawPath(tv);

    // Wireless cast arcs at bottom-left (within 1.5..13.5 bounds, zero clipping)
    p.drawArc(QRectF(-0.5, 11.1, 4.4, 4.4), 0 * 16, 90 * 16);
    p.drawArc(QRectF(-2.2, 9.4, 7.8, 7.8), 0 * 16, 90 * 16);
    p.setPen(Qt::NoPen);
    p.setBrush(iconColor);
    p.drawEllipse(QPointF(1.7, 13.3), 0.95, 0.95);
}
