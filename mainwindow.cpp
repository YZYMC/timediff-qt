/*
Copyright 2025-2026 ZiYuan Yang

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "formatter.h"
#include "settingsdialog.h"

#include <QEvent>
#include <QFontMetrics>
#include <QSettings>
#include <QSizePolicy>
#include <QtGlobal>
#include <exception>

namespace {
constexpr int kMinFontSize = 6;
constexpr int kMaxFontSize = 300;
constexpr int kDefaultFontSize = 72;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , settingsDialog(nullptr)
    , updateTimer(new QTimer(this))
    , useTime2(false)
    , displayFormat(defaultDurationFormat())
    , showZeroUnits(false)
    , maxFontSize(kDefaultFontSize)
    , fittingFont(false)
{
    ui->setupUi(this);
    setWindowTitle("TimeDiff - UTC Time Difference");

    /* 让标签占满可用空间，字体由 fitLabelFont() 自动缩放。 */
    ui->labelDiff->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    ui->labelDiff->setMinimumSize(0, 0);
    ui->labelDiff->setAlignment(Qt::AlignCenter);
    ui->labelDiff->installEventFilter(this);

    loadDisplaySettings();

    /* 初始化 time1 为当前 UTC 时间，使用 RFC 3339 格式。 */
    time1Str = QString::fromStdString(
        timediff::format_rfc3339(timediff::now_utc()));

    connect(ui->settingsButton, &QPushButton::clicked,
            this, &MainWindow::onSettingsButtonClicked);

    connect(updateTimer, &QTimer::timeout,
            this, &MainWindow::updateTimeDiff);
    updateTimer->start(1000);

    updateTimeDiff();
}

MainWindow::~MainWindow()
{
    delete settingsDialog;
    delete ui;
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->labelDiff && event->type() == QEvent::Resize)
        fitLabelFont();

    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::onSettingsButtonClicked()
{
    if (!settingsDialog)
        settingsDialog = new SettingsDialog(this);

    settingsDialog->setTime1(time1Str);
    settingsDialog->setTime2(time2Str);
    settingsDialog->setUseTime2(useTime2);
    settingsDialog->setFormat(displayFormat);
    settingsDialog->setShowZeroUnits(showZeroUnits);
    settingsDialog->setFontSize(maxFontSize);

    if (settingsDialog->exec() == QDialog::Accepted) {
        time1Str = settingsDialog->getTime1().trimmed();
        time2Str = settingsDialog->getTime2().trimmed();
        useTime2 = settingsDialog->getUseTime2();

        displayFormat = settingsDialog->getFormat().trimmed();
        if (displayFormat.isEmpty())
            displayFormat = defaultDurationFormat();
        showZeroUnits = settingsDialog->getShowZeroUnits();
        maxFontSize = qBound(kMinFontSize,
                             settingsDialog->getFontSize(),
                             kMaxFontSize);

        saveDisplaySettings();
        updateTimeDiff();
        fitLabelFont();
    }
}

void MainWindow::updateTimeDiff()
{
    if (time1Str.isEmpty()) {
        setDisplayText(QStringLiteral("Error: Time 1 is required"));
        return;
    }

    try {
        const timediff::DateTime time1 =
            timediff::parse_rfc3339(time1Str.toStdString());
        const timediff::DateTime time2 =
            (useTime2 && !time2Str.isEmpty())
                ? timediff::parse_rfc3339(time2Str.toStdString())
                : timediff::now_utc();

        const timediff::MixedDuration duration =
            timediff::diff_mixed(time1, time2, false);

        setDisplayText(formatMixedDuration(duration));
    } catch (const std::exception &e) {
        setDisplayText(QStringLiteral("Error: %1")
                           .arg(QString::fromStdString(e.what())));
    } catch (...) {
        setDisplayText(
            QStringLiteral("Error: unable to calculate time difference"));
    }
}

void MainWindow::setDisplayText(const QString &text)
{
    if (ui->labelDiff->text() == text)
        return;

    ui->labelDiff->setText(text);
    fitLabelFont();
}

QString MainWindow::formatMixedDuration(
    const timediff::MixedDuration &duration) const
{
    return formatDuration(duration, displayFormat, showZeroUnits);
}

void MainWindow::fitLabelFont()
{
    if (fittingFont)
        return;
    fittingFont = true;

    const QSize available = ui->labelDiff->contentsRect().size();
    const QString text = ui->labelDiff->text();

    QFont font = ui->labelDiff->font();
    int size = maxFontSize;

    if (available.width() > 0 && available.height() > 0 && !text.isEmpty()) {
        for (; size > 1; --size) {
            font.setPointSize(size);
            const QFontMetrics metrics(font, ui->labelDiff);
            const QSize textSize = metrics.size(Qt::TextSingleLine, text);
            if (textSize.width() <= available.width() &&
                textSize.height() <= available.height())
                break;
        }
    }

    font.setPointSize(size);
    if (ui->labelDiff->font() != font)
        ui->labelDiff->setFont(font);

    fittingFont = false;
}

void MainWindow::loadDisplaySettings()
{
    QSettings settings;

    displayFormat = settings
        .value(QStringLiteral("display/format"), defaultDurationFormat())
        .toString()
        .trimmed();
    if (displayFormat.isEmpty())
        displayFormat = defaultDurationFormat();

    showZeroUnits = settings
        .value(QStringLiteral("display/showZeroUnits"), false)
        .toBool();

    maxFontSize = qBound(
        kMinFontSize,
        settings.value(QStringLiteral("display/maxFontSize"), kDefaultFontSize)
            .toInt(),
        kMaxFontSize);
}

void MainWindow::saveDisplaySettings() const
{
    QSettings settings;

    settings.setValue(QStringLiteral("display/format"), displayFormat);
    settings.setValue(QStringLiteral("display/showZeroUnits"), showZeroUnits);
    settings.setValue(QStringLiteral("display/maxFontSize"), maxFontSize);
}
