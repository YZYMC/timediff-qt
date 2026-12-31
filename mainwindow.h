/*
Copyright 2025-2026 ZiYuan Yang

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QString>

#include <timediff/timediff.hpp>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QEvent;
class SettingsDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void onSettingsButtonClicked();
    void updateTimeDiff();

private:
    void setDisplayText(const QString &text);
    QString formatMixedDuration(const timediff::MixedDuration &duration) const;
    void fitLabelFont();
    void loadDisplaySettings();
    void saveDisplaySettings() const;

    Ui::MainWindow *ui;
    SettingsDialog *settingsDialog;
    QTimer *updateTimer;
    QString time1Str;
    QString time2Str;
    bool useTime2;
    QString displayFormat;
    bool showZeroUnits;
    int maxFontSize;
    bool fittingFont;
};
#endif // MAINWINDOW_H
