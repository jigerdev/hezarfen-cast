// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef HEZARFEN_I18N_H
#define HEZARFEN_I18N_H

#include <QString>
#include <QStringList>
#include <QFile>
#include <QDir>
#include <QLocale>
#include <chrono>

namespace HezarfenI18n {

inline bool isTurkishLocale()
{
    static bool hasCache = false;
    static bool cachedValue = false;
    static std::chrono::steady_clock::time_point lastCheck;
    const auto now = std::chrono::steady_clock::now();
    if (hasCache && (now - lastCheck) < std::chrono::seconds(5)) {
        return cachedValue;
    }

    auto setCache = [&](bool val) {
        hasCache = true;
        cachedValue = val;
        lastCheck = now;
        return val;
    };

    // 1. Check ~/.config/locale.conf and /etc/default/locale (updated live by Deepin Control Center)
    const QStringList confPaths = {
        QDir::homePath() + QStringLiteral("/.config/locale.conf"),
        QStringLiteral("/etc/default/locale")
    };
    for (const QString &path : confPaths) {
        QFile localeConf(path);
        if (localeConf.open(QIODevice::ReadOnly | QIODevice::Text)) {
            const QString content = QString::fromUtf8(localeConf.readAll());
            for (const QString &line : content.split(QLatin1Char('\n'))) {
                const QString trimmed = line.trimmed();
                if (trimmed.startsWith(QStringLiteral("LANG=")) || trimmed.startsWith(QStringLiteral("LANGUAGE="))) {
                    QString val = trimmed.section(QLatin1Char('='), 1).trimmed().toLower();
                    val.remove(QLatin1Char('"'));
                    val.remove(QLatin1Char('\''));
                    if (!val.isEmpty()) {
                        return setCache(val.startsWith(QStringLiteral("tr")));
                    }
                }
            }
        }
    }

    // 2. Check environment variables (LANGUAGE, LC_ALL, LC_MESSAGES, LANG)
    for (const char *var : {"LANGUAGE", "LC_ALL", "LC_MESSAGES", "LANG"}) {
        const QString val = qEnvironmentVariable(var).trimmed().toLower();
        if (!val.isEmpty() && val != QStringLiteral("c") && val != QStringLiteral("posix")) {
            return setCache(val.startsWith(QStringLiteral("tr")));
        }
    }

    // 3. Fallback to QLocale::system()
    return setCache(QLocale::system().name().startsWith(QStringLiteral("tr"), Qt::CaseInsensitive));
}

inline QString trEn(const char *trText, const char *enText)
{
    return isTurkishLocale() ? QString::fromUtf8(trText) : QString::fromUtf8(enText);
}

} // namespace HezarfenI18n

#endif // HEZARFEN_I18N_H
