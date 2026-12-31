/*
Copyright 2025-2026 ZiYuan Yang

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/
#include "formatter.h"

#include <timediff/timediff.hpp>

#include <QRegularExpression>
#include <cstdint>

namespace {

struct UnitText {
    QString abbreviated;
    QString full;
};

int64_t magnitude(int64_t value)
{
    return value < 0 ? -value : value;
}

UnitText unitText(int64_t value, bool showZeroUnits,
                  const char *abbreviation,
                  const char *singular, const char *plural)
{
    if (value == 0 && !showZeroUnits)
        return {};

    const int64_t abs = magnitude(value);
    const QString number = QString::number(abs);

    return {
        number + QLatin1Char(' ') + QString::fromLatin1(abbreviation),
        number + QLatin1Char(' ') +
            QString::fromLatin1(abs == 1 ? singular : plural)
    };
}

bool usesUnit(const QString &format,
              const char *abbreviatedToken, const char *fullToken)
{
    return format.contains(QString::fromLatin1(abbreviatedToken)) ||
           format.contains(QString::fromLatin1(fullToken));
}

} // namespace

QString defaultDurationFormat()
{
    return QStringLiteral("{y} {mo} {d} {h} {mi} {s}");
}

QString formatDuration(const timediff::MixedDuration &duration,
                       const QString &format,
                       bool showZeroUnits)
{
    const bool negative =
        duration.years < 0 || duration.months < 0 || duration.days < 0 ||
        duration.hours < 0 || duration.minutes < 0 || duration.seconds < 0;

    const UnitText years =
        unitText(duration.years, showZeroUnits, "y", "year", "years");
    const UnitText months =
        unitText(duration.months, showZeroUnits, "mo", "month", "months");
    const UnitText days =
        unitText(duration.days, showZeroUnits, "d", "day", "days");
    const UnitText hours =
        unitText(duration.hours, showZeroUnits, "h", "hour", "hours");
    const UnitText minutes =
        unitText(duration.minutes, showZeroUnits, "mi", "minute", "minutes");
    const UnitText seconds =
        unitText(duration.seconds, showZeroUnits, "s", "second", "seconds");

    /* Only show a sign when the format actually displays a non-zero unit. */
    const bool includesNonZero =
        (duration.years != 0 && usesUnit(format, "{y}", "{years}")) ||
        (duration.months != 0 && usesUnit(format, "{mo}", "{months}")) ||
        (duration.days != 0 && usesUnit(format, "{d}", "{days}")) ||
        (duration.hours != 0 && usesUnit(format, "{h}", "{hours}")) ||
        (duration.minutes != 0 && usesUnit(format, "{mi}", "{minutes}")) ||
        (duration.seconds != 0 && usesUnit(format, "{s}", "{seconds}"));

    QString text = format;

    text.replace(QStringLiteral("{y}"), years.abbreviated);
    text.replace(QStringLiteral("{years}"), years.full);
    text.replace(QStringLiteral("{mo}"), months.abbreviated);
    text.replace(QStringLiteral("{months}"), months.full);
    text.replace(QStringLiteral("{d}"), days.abbreviated);
    text.replace(QStringLiteral("{days}"), days.full);
    text.replace(QStringLiteral("{h}"), hours.abbreviated);
    text.replace(QStringLiteral("{hours}"), hours.full);
    text.replace(QStringLiteral("{mi}"), minutes.abbreviated);
    text.replace(QStringLiteral("{minutes}"), minutes.full);
    text.replace(QStringLiteral("{s}"), seconds.abbreviated);
    text.replace(QStringLiteral("{seconds}"), seconds.full);

    text.replace(QRegularExpression(QStringLiteral("\\s+")),
                 QStringLiteral(" "));
    text = text.trimmed();

    /* Drop separators that were only next to units hidden because they were
       zero, e.g. "1 year, , 2 months" becomes "1 year, 2 months". */
    text.replace(QRegularExpression(QStringLiteral("(?:\\s*[,;|]\\s*){2,}")),
                 QStringLiteral(", "));
    text.remove(QRegularExpression(QStringLiteral("^[\\s,;|]+")));
    text.remove(QRegularExpression(QStringLiteral("[\\s,;|]+$")));
    text = text.trimmed();

    if (text.isEmpty())
        text = QStringLiteral("0 seconds");

    if (negative && includesNonZero)
        text.prepend(QLatin1Char('-'));

    return text;
}
