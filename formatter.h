/*
Copyright 2025-2026 ZiYuan Yang

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/
#ifndef FORMATTER_H
#define FORMATTER_H

#include <QString>

namespace timediff {
struct MixedDuration;
}

QString defaultDurationFormat();

QString formatDuration(const timediff::MixedDuration &duration,
                       const QString &format,
                       bool showZeroUnits);

#endif // FORMATTER_H
