// SPDX-License-Identifier: GPL-3.0-or-later
#include "quicktilewidget.h"
#include "i18n.h"

#include <DGuiApplicationHelper>
#include <DFontSizeManager>

#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QFontMetrics>

DGUI_USE_NAMESPACE
DWIDGET_USE_NAMESPACE
using HezarfenI18n::trEn;

QuickTileWidget::QuickTileWidget(QWidget *parent)
    : QWidget(parent)
    , m_title(trEn("Ekran Yansıtma", "Screen Mirroring"))
    , m_subtitle(QStringLiteral("LG · Samsung · Android TV · AirPlay"))
{
    setMinimumSize(150, 60);
    setMaximumSize(310, 60);
    resize(310, 60);
    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);
    setCursor(Qt::PointingHandCursor);

    connect(DGuiApplicationHelper::instance(), &DGuiApplicationHelper::themeTypeChanged,
            this, QOverload<>::of(&QuickTileWidget::update));
}

void QuickTileWidget::setCastingState(bool active, const QString &subtitle)
{
    m_isActive = active;
    m_title = trEn("Ekran Yansıtma", "Screen Mirroring");
    m_subtitle = subtitle.isEmpty()
                     ? (active ? trEn("Yayında", "Casting") : QStringLiteral("LG · Samsung · Android TV · AirPlay"))
                     : subtitle;
    update();
}

void QuickTileWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);

    const bool isDark = (DGuiApplicationHelper::instance()->themeType() == DGuiApplicationHelper::DarkType);
    const QColor fgColor = isDark ? QColor(245, 247, 250) : QColor(25, 28, 34);
    const QColor subColor = isDark ? QColor(245, 247, 250, 165) : QColor(25, 28, 34, 150);
    const QColor accentColor = QColor(0, 129, 255);

    // 1. Left circular icon button (36x36 at x=10, y=12)
    const QRectF circleRect(10.0, 12.0, 36.0, 36.0);
    p.setPen(Qt::NoPen);
    if (m_isActive) {
        p.setBrush(accentColor);
    } else {
        p.setBrush(isDark ? QColor(255, 255, 255, 28) : QColor(0, 0, 0, 18));
    }
    p.drawEllipse(circleRect);

    // Draw crisp vector wireless screen-cast icon inside circleRect
    const QColor iconColor = m_isActive ? QColor(255, 255, 255) : fgColor;
    QPen iconPen(iconColor, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(iconPen);
    p.setBrush(Qt::NoBrush);

    // TV outer frame (x: 19..37, y: 23..36)
    QPainterPath tvPath;
    tvPath.moveTo(19.5, 27.5);
    tvPath.lineTo(19.5, 24.5);
    tvPath.quadTo(19.5, 23.0, 21.0, 23.0);
    tvPath.lineTo(35.0, 23.0);
    tvPath.quadTo(36.5, 23.0, 36.5, 24.5);
    tvPath.lineTo(36.5, 34.5);
    tvPath.quadTo(36.5, 36.0, 35.0, 36.0);
    tvPath.lineTo(28.5, 36.0);
    p.drawPath(tvPath);

    // Cast radio arcs at bottom-left (center around 19.5, 36.0)
    p.drawArc(QRectF(16.5, 33.0, 6.0, 6.0), 0 * 16, 90 * 16);
    p.drawArc(QRectF(14.0, 30.5, 11.0, 11.0), 0 * 16, 90 * 16);
    p.setPen(Qt::NoPen);
    p.setBrush(iconColor);
    p.drawEllipse(QPointF(19.5, 36.0), 1.2, 1.2);

    // 2. Title & Subtitle labels (dynamic width up to right pill/chevron)
    const int textLeft = 56;
    const int textWidth = (width() >= 240) ? (width() - 138) : qMax(74, width() - 82);

    QFont titleFont = DFontSizeManager::instance()->t6();
    titleFont.setWeight(QFont::DemiBold);
    p.setFont(titleFont);
    p.setPen(fgColor);
    QFontMetrics fmTitle(titleFont);
    const QString elidedTitle = fmTitle.elidedText(m_title, Qt::ElideRight, textWidth);
    p.drawText(QRect(textLeft, 11, textWidth, 20), Qt::AlignLeft | Qt::AlignVCenter, elidedTitle);

    QFont subFont = DFontSizeManager::instance()->t9();
    p.setFont(subFont);
    p.setPen(m_isActive ? accentColor : subColor);
    QFontMetrics fmSub(subFont);
    const QString elidedSub = fmSub.elidedText(m_subtitle, Qt::ElideRight, textWidth);
    p.drawText(QRect(textLeft, 31, textWidth, 18), Qt::AlignLeft | Qt::AlignVCenter, elidedSub);

    // 3. Right status pill & chevron arrow '>'
    const qreal arrowX = width() - 18.0;
    if (width() >= 240) {
        const QString badgeText = m_isActive ? trEn("CANLI", "LIVE") : trEn("Hazır", "Ready");
        QFont badgeFont = DFontSizeManager::instance()->t10();
        badgeFont.setWeight(QFont::Medium);
        p.setFont(badgeFont);
        QFontMetrics fmBadge(badgeFont);
        const int bw = fmBadge.horizontalAdvance(badgeText) + 14;
        const QRectF badgeRect(arrowX - bw - 10.0, 20.0, bw, 20.0);
        p.setPen(Qt::NoPen);
        p.setBrush(m_isActive ? QColor(0, 129, 255, 45) : (isDark ? QColor(255, 255, 255, 20) : QColor(0, 0, 0, 14)));
        p.drawRoundedRect(badgeRect, 10.0, 10.0);
        p.setPen(m_isActive ? accentColor : subColor);
        p.drawText(badgeRect, Qt::AlignCenter, badgeText);
    }

    QPen arrowPen(subColor, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(arrowPen);
    p.setBrush(Qt::NoBrush);
    QPainterPath arrow;
    arrow.moveTo(arrowX, 25.5);
    arrow.lineTo(arrowX + 4.5, 30.0);
    arrow.lineTo(arrowX, 34.5);
    p.drawPath(arrow);
}

void QuickTileWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        const QRect iconHitRect(6, 8, 44, 44);
        m_pressedOnIcon = iconHitRect.contains(event->pos());
        event->accept();
        return;
    }
    QWidget::mousePressEvent(event);
}

void QuickTileWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && rect().contains(event->pos())) {
        const QRect iconHitRect(6, 8, 44, 44);
        if (m_pressedOnIcon && iconHitRect.contains(event->pos())) {
            emit iconClicked();
        } else {
            emit panelClicked();
        }
        event->accept();
        return;
    }
    QWidget::mouseReleaseEvent(event);
}

void QuickTileWidget::enterEvent(QEnterEvent *event)
{
    m_isHovered = true;
    update();
    QWidget::enterEvent(event);
}

void QuickTileWidget::leaveEvent(QEvent *event)
{
    m_isHovered = false;
    update();
    QWidget::leaveEvent(event);
}
