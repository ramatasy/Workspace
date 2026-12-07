#include "SettingsPage.h"
#include <QVBoxLayout>
#include <QLabel>

SettingsPage::SettingsPage()
{
    QVBoxLayout *settingsLayout = new QVBoxLayout(this);
    QLabel *settingsTitle = new QLabel("Settings");
    settingsLayout->addWidget(settingsTitle);
    settingsTitle->setStyleSheet("font-size: 32px; font-weight: bold; color: #394039");
}