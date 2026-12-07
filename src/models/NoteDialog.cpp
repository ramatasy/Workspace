
#include "NoteDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

NoteDialog::NoteDialog()
{
    setWindowTitle("Add New Note");
    setFixedSize(460, 440);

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

        "QLineEdit, QTextEdit {"
        "background-color: #F7F9F6;"
        "color: #394039;"
        "border: 1px solid #E5E5E5;"
        "border-radius: 9px;"
        "padding: 10px;"
        "font-size: 14px;"
        "}"

        "QLineEdit:focus, QTextEdit:focus {"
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

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 25, 25, 25);
    mainLayout->setSpacing(12);

    // Header
    QLabel* heading = new QLabel("Add New Note");
    heading->setObjectName("dialogHeading");
    heading->setAlignment(Qt::AlignCenter);
    heading->setStyleSheet(
        "font-size: 21px;"
        "font-weight: 650;"
        "color: #394039;"
    );

    QLabel* subtitle = new QLabel(
        "Capture your thoughts and ideas."
    );
    subtitle->setObjectName("dialogSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #8CA08C;"
    );

    mainLayout->addWidget(heading);
    mainLayout->addWidget(subtitle);
    mainLayout->addSpacing(12);

    // Note title
    QLabel* titleLabel = new QLabel("Note Title");
    titleLabel->setStyleSheet("font-weight: 600;");

    notesTitle = new QLineEdit(this);
    notesTitle->setPlaceholderText("Enter note title...");
    notesTitle->setMinimumHeight(43);

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(notesTitle);

    // Note content
    QLabel* contentLabel = new QLabel("Content");
    contentLabel->setStyleSheet("font-weight: 600;");

    notesContent = new QTextEdit(this);
    notesContent->setPlaceholderText("What's on your mind?");
    notesContent->setAcceptRichText(false);
    notesContent->setMinimumHeight(145);

    mainLayout->addWidget(contentLabel);
    mainLayout->addWidget(notesContent, 1);

    // Buttons
    QHBoxLayout* bottom = new QHBoxLayout;
    bottom->setSpacing(10);

    QPushButton* cancel = new QPushButton("Cancel");
    saveButton = new QPushButton("Add Note");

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

    mainLayout->addLayout(bottom);

    // Signals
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
        &NoteDialog::saveNote
    );

    notesTitle->setFocus();
}


// Edit existing note
NoteDialog::NoteDialog(const Note& note)
    : NoteDialog()
{
    setWindowTitle("Edit Note");
    saveButton->setText("Save Changes");

    findChild<QLabel*>("dialogHeading")
        ->setText("Edit Note");

    findChild<QLabel*>("dialogSubtitle")
        ->setText("Update your note information.");

    notesTitle->setText(note.getTitle());
    notesContent->setPlainText(note.getContent());
}


// Validation
void NoteDialog::saveNote()
{
    if (notesTitle->text().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Missing Information!",
            "Please enter a title."
        );

        notesTitle->setFocus();
        return;
    }

    if (notesContent->toPlainText().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Empty Note",
            "Please enter some content before saving the note."
        );

        notesContent->setFocus();
        return;
    }

    accept();
}


// Getters
QString NoteDialog::getTitle() const
{
    return notesTitle->text().trimmed();
}

QString NoteDialog::getContent() const
{
    return notesContent->toPlainText();
}
