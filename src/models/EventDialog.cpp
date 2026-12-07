
#include "EventDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

EventDialog::EventDialog()
{
    setWindowTitle("Add New Event");
    setFixedSize(460, 470);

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

        "QLineEdit, QDateEdit, QTimeEdit, QTextEdit {"
        "background-color: #F7F9F6;"
        "color: #394039;"
        "border: 1px solid #E5E5E5;"
        "border-radius: 9px;"
        "padding: 9px;"
        "font-size: 14px;"
        "}"

        "QLineEdit:focus, QDateEdit:focus,"
        "QTimeEdit:focus, QTextEdit:focus {"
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

    QVBoxLayout* eventLayout = new QVBoxLayout(this);
    eventLayout->setContentsMargins(25, 22, 25, 22);
    eventLayout->setSpacing(9);

    // Header
    QLabel* heading = new QLabel("Add New Event");
    heading->setObjectName("dialogHeading");
    heading->setAlignment(Qt::AlignCenter);
    heading->setStyleSheet(
        "font-size: 21px;"
        "font-weight: 650;"
        "color: #394039;"
    );

    QLabel* subtitle = new QLabel(
        "Plan an event and stay organized."
    );
    subtitle->setObjectName("dialogSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #8CA08C;"
    );

    eventLayout->addWidget(heading);
    eventLayout->addWidget(subtitle);
    eventLayout->addSpacing(10);

    // Title
    QLabel* titleLabel = new QLabel("Event Title");
    titleLabel->setStyleSheet("font-weight: 600;");

    eventTitle = new QLineEdit(this);
    eventTitle->setPlaceholderText("Enter event title...");
    eventTitle->setMinimumHeight(42);

    eventLayout->addWidget(titleLabel);
    eventLayout->addWidget(eventTitle);

    // Date
    QLabel* dateLabel = new QLabel("Date");
    dateLabel->setStyleSheet("font-weight: 600;");

    eventDate = new QDateEdit(this);
    eventDate->setDate(QDate::currentDate());
    eventDate->setCalendarPopup(true);
    eventDate->setDisplayFormat("dd MMM yyyy");
    eventDate->setMinimumHeight(42);

    eventLayout->addWidget(dateLabel);
    eventLayout->addWidget(eventDate);

    // Time
    QHBoxLayout* timeLayout = new QHBoxLayout;
    timeLayout->setSpacing(12);

    QVBoxLayout* startLayout = new QVBoxLayout;
    startLayout->setSpacing(5);

    QLabel* startLabel = new QLabel("Start Time");
    startLabel->setStyleSheet("font-weight: 600;");

    eventStartTime = new QTimeEdit(this);
    eventStartTime->setTime(QTime(10, 0));
    eventStartTime->setDisplayFormat("HH:mm");
    eventStartTime->setMinimumHeight(42);

    startLayout->addWidget(startLabel);
    startLayout->addWidget(eventStartTime);

    QVBoxLayout* endLayout = new QVBoxLayout;
    endLayout->setSpacing(5);

    QLabel* endLabel = new QLabel("End Time");
    endLabel->setStyleSheet("font-weight: 600;");

    eventEndTime = new QTimeEdit(this);
    eventEndTime->setTime(QTime(12, 0));
    eventEndTime->setDisplayFormat("HH:mm");
    eventEndTime->setMinimumHeight(42);

    endLayout->addWidget(endLabel);
    endLayout->addWidget(eventEndTime);

    timeLayout->addLayout(startLayout, 1);
    timeLayout->addLayout(endLayout, 1);
    eventLayout->addLayout(timeLayout);

    // Description
    QLabel* descriptionLabel = new QLabel("Description");
    descriptionLabel->setStyleSheet("font-weight: 600;");

    eventDescription = new QTextEdit(this);
    eventDescription->setPlaceholderText(
        "Optional description..."
    );
    eventDescription->setAcceptRichText(false);
    eventDescription->setFixedHeight(85);

    eventLayout->addWidget(descriptionLabel);
    eventLayout->addWidget(eventDescription);

    eventLayout->addStretch();

    // Buttons
    QHBoxLayout* bottom = new QHBoxLayout;
    bottom->setSpacing(10);

    QPushButton* cancel = new QPushButton("Cancel");
    saveButton = new QPushButton("Add Event");

    cancel->setCursor(Qt::PointingHandCursor);
    saveButton->setCursor(Qt::PointingHandCursor);

    cancel->setStyleSheet(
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

    bottom->addStretch();
    bottom->addWidget(cancel);
    bottom->addWidget(saveButton);

    eventLayout->addLayout(bottom);

    connect(
        cancel,
        &QPushButton::clicked,
        this,
        &QDialog::reject
    );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &EventDialog::addEvent
    );

    eventTitle->setFocus();
}


// Edit existing event
EventDialog::EventDialog(const Event& event)
    : EventDialog()
{
    setWindowTitle("Edit Event");
    saveButton->setText("Save Changes");

    findChild<QLabel*>("dialogHeading")
        ->setText("Edit Event");

    findChild<QLabel*>("dialogSubtitle")
        ->setText("Update your event information.");

    eventTitle->setText(event.getTitle());
    eventDate->setDate(event.getDate());
    eventStartTime->setTime(event.getStartTime());
    eventEndTime->setTime(event.getEndTime());
    eventDescription->setPlainText(event.getDescription());
}


// Validation
void EventDialog::addEvent()
{
    if (eventTitle->text().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Missing Information!",
            "Please enter a title."
        );
        return;
    }

    if (getEventStartTime() >= getEventEndTime())
    {
        QMessageBox::warning(
            this,
            "Error!",
            "Please enter a valid timeline."
        );
        return;
    }

    accept();
}


// Getters
QString EventDialog::getEventTitle() const
{
    return eventTitle->text().trimmed();
}

QDate EventDialog::getEventDate() const
{
    return eventDate->date();
}

QTime EventDialog::getEventStartTime() const
{
    return eventStartTime->time();
}

QTime EventDialog::getEventEndTime() const
{
    return eventEndTime->time();
}

QString EventDialog::getEventDescription() const
{
    return eventDescription->toPlainText();
}
