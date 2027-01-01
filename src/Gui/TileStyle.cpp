/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "TileStyle.h"

#include <cmath>

static double linear(double channel)
{
    return channel <= 0.04045 ? channel / 12.92 : std::pow((channel + 0.055) / 1.055, 2.4);
}

static double relativeLuminance(const QColor &color)
{
    return 0.2126 * linear(color.redF()) + 0.7152 * linear(color.greenF()) + 0.0722 * linear(color.blueF());
}

static QColor mix(const QColor &from, const QColor &to, double amount)
{
    return QColor(qRound(from.red() + (to.red() - from.red()) * amount),
                  qRound(from.green() + (to.green() - from.green()) * amount),
                  qRound(from.blue() + (to.blue() - from.blue()) * amount));
}

// black or white, whichever stands out most
static QColor opposite(const QColor &background)
{
    return TileStyle::contrast(Qt::white, background) >= TileStyle::contrast(Qt::black, background)
           ? QColor(Qt::white) : QColor(Qt::black);
}

double
TileStyle::contrast(const QColor &a, const QColor &b)
{
    double la = relativeLuminance(a), lb = relativeLuminance(b);
    return (qMax(la, lb) + 0.05) / (qMin(la, lb) + 0.05);
}

QColor
TileStyle::legible(const QColor &wanted, const QColor &background, double minimum)
{
    const QColor target = opposite(background);
    for (int step = 0; step < 20; step++) {
        QColor color = step ? mix(wanted, target, step / 20.0) : wanted;
        if (contrast(color, background) >= minimum) return color;
    }
    return target;
}

QColor TileStyle::text(const QColor &background) { return legible(mix(background, opposite(background), 0.92), background); }
QColor TileStyle::muted(const QColor &background) { return legible(mix(background, opposite(background), 0.58), background); }
QColor TileStyle::good(const QColor &background) { return legible(QColor(52,199,123), background); }
QColor TileStyle::bad(const QColor &background) { return legible(QColor(240,90,90), background); }
QColor TileStyle::track(const QColor &background) { return mix(background, opposite(background), 0.14); }

QColor
TileStyle::edge(const QColor &background, bool hover)
{
    return mix(background, opposite(background), hover ? 0.25 : 0.07);
}

static QString withSign(double rounded, const QString &suffix)
{
    if (rounded == 0) return "0" + suffix;
    return QString(rounded > 0 ? QChar('+') : QChar(0x2212)) + QString::number(std::fabs(rounded), 'f', 0) + suffix;
}

QString
TileStyle::percentChange(double value, double reference)
{
    if (!std::isfinite(value) || !std::isfinite(reference) || reference == 0) return "";

    double percent = std::round((value - reference) / std::fabs(reference) * 100.0);
    if (std::fabs(percent) > 999) return percent > 0 ? ">999%" : "<" + QString(QChar(0x2212)) + "999%";
    return withSign(percent, "%");
}

QString
TileStyle::signedNumber(double value)
{
    return std::isfinite(value) ? withSign(std::round(value), "") : "";
}
