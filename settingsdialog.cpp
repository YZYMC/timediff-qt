/*
Copyright 2025-2026 ZiYuan Yang

This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License along with this program. If not, see <https://www.gnu.org/licenses/>.
*/
#include "settingsdialog.h"
#include "formatter.h"
#include "ui_settingsdialog.h"

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);
    setWindowTitle("Settings - TimeDiff");

    connect(ui->checkBoxUseTime2, &QCheckBox::toggled,
            this, &SettingsDialog::onUseTime2Toggled);
    ui->Time2Edit->setEnabled(false);

    ui->formatEdit->setText(defaultDurationFormat());
    ui->checkBoxShowZero->setChecked(false);
    ui->fontSizeSpin->setValue(72);
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

QString SettingsDialog::getTime1() const
{
    return ui->Time1Edit->text();
}

void SettingsDialog::setTime1(const QString &time1)
{
    ui->Time1Edit->setText(time1);
}

QString SettingsDialog::getTime2() const
{
    return ui->Time2Edit->text();
}

void SettingsDialog::setTime2(const QString &time2)
{
    ui->Time2Edit->setText(time2);
}

bool SettingsDialog::getUseTime2() const
{
    return ui->checkBoxUseTime2->isChecked();
}

void SettingsDialog::setUseTime2(bool use)
{
    ui->checkBoxUseTime2->setChecked(use);
    ui->Time2Edit->setEnabled(use);
}

QString SettingsDialog::getFormat() const
{
    return ui->formatEdit->text();
}

void SettingsDialog::setFormat(const QString &format)
{
    ui->formatEdit->setText(format);
}

bool SettingsDialog::getShowZeroUnits() const
{
    return ui->checkBoxShowZero->isChecked();
}

void SettingsDialog::setShowZeroUnits(bool show)
{
    ui->checkBoxShowZero->setChecked(show);
}

int SettingsDialog::getFontSize() const
{
    return ui->fontSizeSpin->value();
}

void SettingsDialog::setFontSize(int size)
{
    ui->fontSizeSpin->setValue(size);
}

void SettingsDialog::onUseTime2Toggled(bool checked)
{
    ui->Time2Edit->setEnabled(checked);
}
