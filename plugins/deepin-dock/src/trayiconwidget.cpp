// SPDX-License-Identifier: GPL-3.0-or-later
#include "trayiconwidget.h"

#include <DGuiApplicationHelper>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>

DGUI_USE_NAMESPACE

static QString settingsFilePath()
{
    return QDir::homePath() + QStringLiteral("/.config/hezarfen-cast/settings.json");
}

TrayIconWidget::TrayIconWidget(QWidget *parent)
    : QWidget(parent)
{
    // Exact Deepin 25 TRAY_PLUGIN_ITEM_FIXED_WIDTH / HEIGHT (16x16)
    setFixedSize(16, 16);
    setAttribute(Qt::WA_TranslucentBackground);
    setAutoFillBackground(false);
    loadSavedStyle();

    connect(DGuiApplicationHelper::instance(), &DGuiApplicationHelper::themeTypeChanged,
            this, QOverload<>::of(&TrayIconWidget::update));
}

void TrayIconWidget::loadSavedStyle()
{
    QFile f(settingsFilePath());
    if (f.open(QIODevice::ReadOnly)) {
        const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
        const QString s = doc.object().value(QStringLiteral("tray_icon")).toString();
        if (s == QLatin1String("hezarfen") || s == QLatin1String("minimal")
            || s == QLatin1String("wing") || s == QLatin1String("classic")) {
            m_iconStyle = s;
        }
    }
}

void TrayIconWidget::saveStyle() const
{
    const QString path = settingsFilePath();
    QDir().mkpath(QFileInfo(path).absolutePath());
    QJsonObject obj;
    QFile rf(path);
    if (rf.open(QIODevice::ReadOnly)) {
        obj = QJsonDocument::fromJson(rf.readAll()).object();
        rf.close();
    }
    obj[QStringLiteral("tray_icon")] = m_iconStyle;
    QFile wf(path);
    if (wf.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        wf.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    }
}

void TrayIconWidget::setCastingState(bool active)
{
    if (m_isActive != active) {
        m_isActive = active;
        update();
    }
}

void TrayIconWidget::setIconStyle(const QString &style, bool persist)
{
    if (style != QLatin1String("hezarfen") && style != QLatin1String("minimal")
        && style != QLatin1String("wing") && style != QLatin1String("classic")) {
        return;
    }
    if (m_iconStyle != style) {
        m_iconStyle = style;
        if (persist) {
            saveStyle();
        }
        update();
    }
}

void TrayIconWidget::cycleIconStyle()
{
    static const QStringList kOrder = {
        QStringLiteral("hezarfen"),
        QStringLiteral("minimal"),
        QStringLiteral("wing"),
        QStringLiteral("classic"),
    };
    const int idx = kOrder.indexOf(m_iconStyle);
    setIconStyle(kOrder.at((idx + 1) % kOrder.size()), true);
}

void TrayIconWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    const bool isDark = (DGuiApplicationHelper::instance()->themeType() == DGuiApplicationHelper::DarkType);
    const QColor monoColor = m_isActive
                                 ? QColor(0, 129, 255)
                                 : (isDark ? QColor(245, 247, 250, 235) : QColor(30, 35, 42, 235));

    const qreal side = qMin(width(), height());
    p.translate((width() - side) * 0.5, (height() - side) * 0.5);
    p.scale(side / 16.0, side / 16.0);

    if (m_iconStyle == QLatin1String("hezarfen")) {
        // Signature Hezarfen Cast Ottoman sapphire-blue gradient rounded badge (turns emerald when casting)
        QLinearGradient grad(0.6, 0.6, 15.4, 15.4);
        if (m_isActive) {
            grad.setColorAt(0.0, QColor(12, 123, 89));
            grad.setColorAt(0.55, QColor(25, 184, 121));
            grad.setColorAt(1.0, QColor(46, 204, 113));
        } else {
            grad.setColorAt(0.0, QColor(15, 43, 91));
            grad.setColorAt(0.55, QColor(10, 88, 202));
            grad.setColorAt(1.0, QColor(0, 168, 232));
        }
        p.setPen(Qt::NoPen);
        p.setBrush(grad);
        p.drawRoundedRect(QRectF(0.6, 0.6, 14.8, 14.8), 3.6, 3.6);

        p.setPen(QPen(Qt::white, 1.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        QPainterPath tv;
        tv.moveTo(3.1, 7.1);
        tv.lineTo(3.1, 4.8);
        tv.quadTo(3.1, 3.7, 4.2, 3.7);
        tv.lineTo(11.8, 3.7);
        tv.quadTo(12.9, 3.7, 12.9, 4.8);
        tv.lineTo(12.9, 10.7);
        tv.quadTo(12.9, 11.8, 11.8, 11.8);
        tv.lineTo(8.4, 11.8);
        p.drawPath(tv);

        const QColor arcCol = m_isActive ? QColor(234, 255, 244) : QColor(158, 232, 255);
        p.setPen(QPen(arcCol, 1.15, Qt::SolidLine, Qt::RoundCap));
        p.drawArc(QRectF(1.4, 10.0, 3.6, 3.6), 0 * 16, 90 * 16);
        p.drawArc(QRectF(-0.4, 8.2, 7.2, 7.2), 0 * 16, 90 * 16);
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.drawEllipse(QPointF(3.3, 11.7), 0.85, 0.85);
        return;
    }

    if (m_iconStyle == QLatin1String("wing")) {
        const QColor c1 = m_isActive ? QColor(0, 168, 232) : monoColor;
        const QColor c2 = m_isActive ? QColor(46, 204, 113) : monoColor;
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(c1, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPainterPath w1;
        w1.moveTo(2.2, 12.8);
        w1.cubicTo(3.6, 7.5, 7.6, 3.4, 13.8, 2.4);
        w1.cubicTo(11.8, 5.2, 9.6, 7.2, 6.4, 8.2);
        p.drawPath(w1);

        p.setPen(QPen(c1, 1.3, Qt::SolidLine, Qt::RoundCap));
        QPainterPath w2;
        w2.moveTo(4.2, 12.8);
        w2.cubicTo(5.5, 9.2, 8.2, 6.8, 13.0, 5.8);
        p.drawPath(w2);

        p.setPen(QPen(c2, 1.25, Qt::SolidLine, Qt::RoundCap));
        QPainterPath w3;
        w3.moveTo(6.8, 12.8);
        w3.cubicTo(8.0, 10.6, 10.0, 9.3, 12.8, 9.0);
        p.drawPath(w3);

        p.setPen(Qt::NoPen);
        p.setBrush(c2);
        p.drawEllipse(QPointF(2.6, 13.0), 1.05, 1.05);
        return;
    }

    if (m_iconStyle == QLatin1String("classic")) {
        p.setPen(QPen(monoColor, 1.35, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(QRectF(1.5, 2.2, 13.0, 9.2), 1.6, 1.6);
        QColor fill = monoColor;
        fill.setAlphaF(m_isActive ? 0.55 : 0.30);
        p.setPen(Qt::NoPen);
        p.setBrush(fill);
        p.drawRoundedRect(QRectF(3.4, 4.1, 9.2, 5.4), 0.6, 0.6);
        p.setPen(QPen(monoColor, 1.4, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(5.3, 13.8), QPointF(10.7, 13.8));
        p.drawLine(QPointF(8.0, 11.4), QPointF(8.0, 13.6));
        return;
    }

    // "minimal" monochrome outline cast icon
    p.setPen(QPen(monoColor, 1.35, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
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
    p.drawArc(QRectF(-0.5, 11.1, 4.4, 4.4), 0 * 16, 90 * 16);
    p.drawArc(QRectF(-2.2, 9.4, 7.8, 7.8), 0 * 16, 90 * 16);
    p.setPen(Qt::NoPen);
    p.setBrush(monoColor);
    p.drawEllipse(QPointF(1.7, 13.3), 0.95, 0.95);
}
