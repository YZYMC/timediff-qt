/*
Copyright 2025-2026 ZiYuan Yang

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/
#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QCoreApplication::setOrganizationName(QStringLiteral("YZYMC"));
    QCoreApplication::setApplicationName(QStringLiteral("timediff-qt"));
#ifdef TIMEDIFF_QT_VERSION
    QCoreApplication::setApplicationVersion(
        QString::fromLatin1(TIMEDIFF_QT_VERSION));
#endif

    MainWindow w;
    w.show();
    return a.exec();
}
