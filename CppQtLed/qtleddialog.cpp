//---------------------------------------------------------------------------
/*
QtLedWidget, Qt led for displaying the Led class
Copyright (C) 2011-2015 Richel Bilderbeek

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.
You should have received a copy of the GNU General Public License
along with this program. If not, see <http://www.gnu.org/licenses/>.
*/
//---------------------------------------------------------------------------
//From http://www.richelbilderbeek.nl/CppQtLedWidget.htm
//---------------------------------------------------------------------------
#include "qtleddialog.h"





#include <cassert>
#include <sstream>

#include <boost/lambda/bind.hpp>
#include <boost/lambda/lambda.hpp>

#include "led.h"
#include "trace.h"
#include "ui_qtleddialog.h"


ribi::QtLedDialog::QtLedDialog(QWidget *parent)
  : QtHideAndShowDialog(parent),
    ui(new Ui::QtLedDialog),
    m_led{}
{
  #ifndef NDEBUG
  Test();
  #endif
  ui->setupUi(this);
}

ribi::QtLedDialog::~QtLedDialog() noexcept
{
  delete ui;
}

void ribi::QtLedDialog::on_box_intensity_valueChanged(double arg1)
{
  m_led.SetIntensity(arg1);
  emit on_led_changed(m_led);
}

void ribi::QtLedDialog::on_box_blue_valueChanged(int arg1)
{
  m_led.SetBlue(arg1);
  emit on_led_changed(m_led);
}

void ribi::QtLedDialog::on_box_green_valueChanged(int arg1)
{
  m_led.SetGreen(arg1);
  emit on_led_changed(m_led);
}

void ribi::QtLedDialog::on_box_red_valueChanged(int arg1)
{
  m_led.SetRed(arg1);
  emit on_led_changed(m_led);
}

void ribi::QtLedDialog::OnColorChanged(Led * const led) noexcept
{
  assert(led);
  ui->box_red->setValue(led->GetRed());
  ui->box_green->setValue(led->GetGreen());
  ui->box_blue->setValue(led->GetBlue());
}

void ribi::QtLedDialog::OnIntensityChanged(Led * const led) noexcept
{
  assert(led);
  ui->box_intensity->setValue(led->GetIntensity());
}

void ribi::QtLedDialog::SetLed(const Led& led) noexcept
{
  if (m_led == led)
  {
    return;
  }
  //Changing the value of a box changes m_led and emits on_led_changed
  ui->box_intensity->setValue(led.GetIntensity());
  ui->box_red->setValue(led.GetRed());
  ui->box_green->setValue(led.GetGreen());
  ui->box_blue->setValue(led.GetBlue());

  //The intensity box rounds its value, hence use the exact value here
  m_led = led;
  emit on_led_changed(m_led);
  assert(led == m_led);
}

#ifndef NDEBUG
void ribi::QtLedDialog::Test() noexcept
{
  {
    static bool is_tested{false};
    if (is_tested) return;
    is_tested = true;
  }
  {
    Led();
  }
  QtLedDialog d;
  const Led led;
  d.SetLed(led);
  assert(d.GetLed() == led);
}
#endif
