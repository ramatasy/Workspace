
#include "HabitDialog.h"

#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>

HabitDialog::HabitDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Add Habit");
    setFixedSize(460, 310);

    setStyleSheet(
        "QDialog {"
        "background-color: #FFFFFF;"
        "}"

        "QLabel {"
        "color: #394039;"
        "background: transparent;"
        "border: none;"
        "font-size: 14px;"
        "}"

        "QLineEdit {"
        "background-color: #F7F9F6;"
        "color: #394039;"
        "border: 1px solid #E5E5E5;"
        "border-radius: 9px;"
        "padding: 10px;"
        "font-size: 14px;"
        "}"

        "QLineEdit:focus {"
        "border: 1px solid #8CA08C;"
        "}"

        "QPushButton {"
        "border: none;"
        "border-radius: 9px;"
        "padding: 11px 18px;"
        "font-size: 14px;"
        "font-weight: 600;"
        "}"
    );

    QVBoxLayout* habitLayout = new QVBoxLayout(this);
    habitLayout->setContentsMargins(25, 25, 25, 25);
    habitLayout->setSpacing(12);

    // Header
    QLabel* heading = new QLabel("Add Habit");
    heading->setObjectName("dialogHeading");
    heading->setAlignment(Qt::AlignCenter);
    heading->setStyleSheet(
        "font-size: 21px;"
        "font-weight: 650;"
        "color: #394039;"
    );

    QLabel* subtitle = new QLabel(
        "Build better routines, one day at a time."
    );
    subtitle->setObjectName("dialogSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #8CA08C;"
    );

    habitLayout->addWidget(heading);
    habitLayout->addWidget(subtitle);
    habitLayout->addSpacing(14);

    // Habit name
    QLabel* habitName = new QLabel("Habit Name");
    habitName->setStyleSheet(
        "font-size: 14px;"
        "font-weight: 600;"
    );

    nameInput = new QLineEdit(this);
    nameInput->setPlaceholderText(
        "Enter habit name..."
    );
    nameInput->setMinimumHeight(43);
    nameInput->setMaxLength(100);

    habitLayout->addWidget(habitName);
    habitLayout->addWidget(nameInput);

    habitLayout->addStretch();

    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->setSpacing(10);

    QPushButton* cancelHabitButton =
        new QPushButton("Cancel");

    saveButton = new QPushButton("Add Habit");

    cancelHabitButton->setCursor(Qt::PointingHandCursor);
    saveButton->setCursor(Qt::PointingHandCursor);

    cancelHabitButton->setStyleSheet(
        "QPushButton {"
        "background-color: #E8EFE5;"
        "color: #394039;"
        "}"

        "QPushButton:hover {"
        "background-color: #D7E4D2;"
        "}"
    );

    saveButton->setStyleSheet(
        "QPushButton {"
        "background-color: #647264;"
        "color: #FFFFFF;"
        "}"

        "QPushButton:hover {"
        "background-color: #394039;"
        "}"
    );

    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelHabitButton);
    buttonLayout->addWidget(saveButton);

    habitLayout->addLayout(buttonLayout);

    // Signals
    connect(
        cancelHabitButton,
        &QPushButton::clicked,
        this,
        &QDialog::reject
    );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &HabitDialog::addHabit
    );

    nameInput->setFocus();
}


// Edit existing habit
HabitDialog::HabitDialog(
    const Habit& habit,
    QWidget* parent)
    : HabitDialog(parent)
{
    setWindowTitle("Edit Habit");
    saveButton->setText("Save Changes");

    findChild<QLabel*>("dialogHeading")
        ->setText("Edit Habit");

    findChild<QLabel*>("dialogSubtitle")
        ->setText("Update your habit information.");

    nameInput->setText(habit.getName());
}


// Validation
void HabitDialog::addHabit()
{
    if (nameInput->text().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Missing Information!",
            "Please enter a habit name."
        );

        nameInput->setFocus();
        return;
    }

    accept();
}


// Getter
QString HabitDialog::getName() const
{
    return nameInput->text().trimmed();
}
