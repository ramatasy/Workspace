
#include "ProjectDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>

ProjectDialog::ProjectDialog()
    : QDialog(nullptr)
{
    setWindowTitle("New Project");
    setFixedSize(460, 390);

    setStyleSheet(
        "QDialog {"
        "background-color: #FFFFFF;"
        "}"

        "QLabel {"
        "color: #394039;"
        "background: transparent;"
        "border: none;"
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
    QLabel* titleLabel = new QLabel("New Project");

    titleLabel->setStyleSheet(
        "font-size: 21px;"
        "font-weight: 650;"
        "color: #394039;"
    );

    QLabel* subtitle = new QLabel(
        "Create a new project to organize your tasks."
    );

    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #8CA08C;"
    );

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitle);
    titleLabel->setAlignment(Qt::AlignCenter);
    subtitle->setAlignment(Qt::AlignCenter);

    mainLayout->addSpacing(12);

    // Project title
    QLabel* nameLabel = new QLabel("Project Name");

    nameLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: 600;"
    );

    projectTitle = new QLineEdit;

    projectTitle->setPlaceholderText(
        "Enter project name..."
    );

    projectTitle->setMaxLength(100);
    projectTitle->setMinimumHeight(43);

    mainLayout->addWidget(nameLabel);
    mainLayout->addWidget(projectTitle);

    mainLayout->addSpacing(5);

    // Description
    QLabel* descriptionLabel = new QLabel(
        "Description"
    );

    descriptionLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: 600;"
    );

    projectDescription = new QTextEdit;

    projectDescription->setPlaceholderText(
        "What is this project about?"
    );

    projectDescription->setFixedHeight(95);
    projectDescription->setAcceptRichText(false);

    mainLayout->addWidget(descriptionLabel);
    mainLayout->addWidget(projectDescription);

    mainLayout->addStretch();

    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout;

    buttonLayout->setSpacing(10);

    cancelButton = new QPushButton("Cancel");
    saveButton = new QPushButton("Save Project");

    cancelButton->setCursor(Qt::PointingHandCursor);
    saveButton->setCursor(Qt::PointingHandCursor);

    cancelButton->setStyleSheet(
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
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(saveButton);

    mainLayout->addLayout(buttonLayout);

    // Signals
    connect(
        cancelButton,
        &QPushButton::clicked,
        this,
        &QDialog::reject
    );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &ProjectDialog::validateAndSave
    );

    projectTitle->setFocus();
}


// Edit existing project
ProjectDialog::ProjectDialog(const Project& project)
    : ProjectDialog()
{
    setWindowTitle("Edit Project");

    projectTitle->setText(project.getTitle());

    projectDescription->setPlainText(
        project.getDescription()
    );

    saveButton->setText("Save Changes");

    QList<QLabel*> labels = findChildren<QLabel*>();

    if (!labels.isEmpty())
    {
        labels.first()->setText("Edit Project");
    }

    if (labels.size() > 1)
    {
        labels[1]->setText(
            "Update your project information."
        );
    }
}


// Validate input before closing
void ProjectDialog::validateAndSave()
{
    QString title = projectTitle->text().trimmed();

    if (title.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Missing Project Name",
            "Please enter a project name."
        );

        projectTitle->setFocus();
        return;
    }

    accept();
}


// Getters
QString ProjectDialog::getProjectTitle() const
{
    return projectTitle->text().trimmed();
}

QString ProjectDialog::getProjectDescription() const
{
    return projectDescription->toPlainText().trimmed();
}
