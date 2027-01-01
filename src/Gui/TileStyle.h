/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef _GC_TileStyle_h
#define _GC_TileStyle_h 1

#include <QColor>
#include <QString>

// The look of the tiles on an Overview, in one place.
//
// Users can give a tile any background color, so nothing here is a fixed
// color: everything is derived from the background it is painted on. The
// text colors always meet the WCAG AA contrast ratio of 4.5:1.
namespace TileStyle
{
    // WCAG contrast ratio, from 1 (the same) to 21 (black on white)
    double contrast(const QColor &a, const QColor &b);

    // the wanted color, moved towards black or white only as far as is
    // needed to reach the minimum contrast with the background
    QColor legible(const QColor &wanted, const QColor &background, double minimum = 4.5);

    QColor text(const QColor &background);   // values
    QColor muted(const QColor &background);  // titles, units, axis labels
    QColor good(const QColor &background);   // moving the right way
    QColor bad(const QColor &background);    // moving the wrong way

    QColor track(const QColor &background);  // separators, unfilled part of a bar
    QColor edge(const QColor &background, bool hover); // outline of the tile

    // "+12%", or an empty string when there is nothing sensible to say
    QString percentChange(double value, double reference);

    // rounded, always with a sign unless it is zero
    QString signedNumber(double value);
}

#endif
