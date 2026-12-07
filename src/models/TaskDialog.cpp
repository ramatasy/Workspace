
#include "TaskDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

TaskDialog::TaskDialog()
{
    setWindowTitle("Add New Task");
    setFixedSize(460, 530);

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

        "QLineEdit, QComboBox, QDateEdit {"
        "background-color: #F7F9F6;"
        "color: #394039;"
        "border: 1px solid #E5E5E5;"
        "border-radius: 9px;"
        "padding: 9px;"
        "font-size: 14px;"
        "}"

        "QLineEdit:focus, QComboBox:focus, QDateEdit:focus {"
        "border: 1px solid #8CA08C;"
        "}"

        "QComboBox::drop-down {"
        "border: none;"
        "width: 28px;"
        "}"

        "QComboBox QAbstractItemView {"
        "background-color: #FFFFFF;"
        "color: #394039;"
        "selection-background-color: #E8EFE5;"
        "selection-color: #394039;"
        "}"

        "QCheckBox {"
        "font-size: 14px;"
        "color: #394039;"
        "spacing: 8px;"
        "}"

        "QCheckBox::indicator {"
        "width: 17px;"
        "height: 17px;"
        "border: 1px solid #8CA08C;"
        "border-radius: 5px;"
        "background: #FFFFFF;"
        "}"

        "QCheckBox::indicator:checked {"
        "background-color: #647264;"
        "border: 1px solid #647264;"
        "image: url(:/icons/check.svg);"
        "}"

        "QPushButton {"
        "border: none;"
        "border-radius: 9px;"
        "padding: 11px 18px;"
        "font-size: 14px;"
        "font-weight: 600;"
        "}"
    );

    QVBoxLayout* dialogLayout = new QVBoxLayout(this);
    dialogLayout->setContentsMargins(25, 22, 25, 22);
    dialogLayout->setSpacing(10);

    // Header
    QLabel* heading = new QLabel("Add New Task");
    heading->setObjectName("dialogHeading");
    heading->setAlignment(Qt::AlignCenter);
    heading->setStyleSheet(
        "font-size: 21px;"
        "font-weight: 650;"
        "color: #394039;"
    );

    QLabel* subtitle = new QLabel(
        "Create a new task to stay organized."
    );
    subtitle->setObjectName("dialogSubtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #8CA08C;"
    );

    dialogLayout->addWidget(heading);
    dialogLayout->addWidget(subtitle);
    dialogLayout->addSpacing(10);

    // Title
    QLabel* titleLabel = new QLabel("Title");
    titleLabel->setStyleSheet("font-weight: 600;");

    titleInput = new QLineEdit(this);
    titleInput->setPlaceholderText("Enter task title...");
    titleInput->setMinimumHeight(43);

    dialogLayout->addWidget(titleLabel);
    dialogLayout->addWidget(titleInput);

    // Category
    QLabel* categoryLabel = new QLabel("Category");
    categoryLabel->setStyleSheet("font-weight: 600;");

    categoryInput = new QComboBox(this);
    categoryInput->addItems({
        "University",
        "Personal",
        "Shopping",
        "Home",
        "Other"
    });
    categoryInput->setMinimumHeight(43);

    dialogLayout->addWidget(categoryLabel);
    dialogLayout->addWidget(categoryInput);

    // Priority
    QLabel* priorityLabel = new QLabel("Priority");
    priorityLabel->setStyleSheet("font-weight: 600;");

    priorityInput = new QComboBox(this);
    priorityInput->addItems({
        "low",
        "medium",
        "high"
    });
    priorityInput->setMinimumHeight(43);

    dialogLayout->addWidget(priorityLabel);
    dialogLayout->addWidget(priorityInput);

    // Due Date
    QLabel* dueDateLabel = new QLabel("Due Date");
    dueDateLabel->setStyleSheet("font-weight: 600;");

    dueDateInput = new QDateEdit(this);
    dueDateInput->setDate(QDate::currentDate());
    dueDateInput->setCalendarPopup(true);
    dueDateInput->setDisplayFormat("dd MMM yyyy");
    dueDateInput->setMinimumHeight(43);

    dialogLayout->addWidget(dueDateLabel);
    dialogLayout->addWidget(dueDateInput);

    // Completed
    completedInput = new QCheckBox("Completed", this);
    dialogLayout->addSpacing(5);
    dialogLayout->addWidget(completedInput);

    dialogLayout->addStretch();

    // Buttons
    QHBoxLayout* bottom = new QHBoxLayout;
    bottom->setSpacing(10);

    QPushButton* cancel = new QPushButton("Cancel");
    saveButton = new QPushButton("Add Task");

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

    dialogLayout->addLayout(bottom);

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
        &TaskDialog::addTask
    );

    titleInput->setFocus();
}


// Edit existing task
TaskDialog::TaskDialog(const Task& task)
    : TaskDialog()
{
    setWindowTitle("Edit Task");
    saveButton->setText("Save Changes");

    findChild<QLabel*>("dialogHeading")
        ->setText("Edit Task");

    findChild<QLabel*>("dialogSubtitle")
        ->setText("Update your task information.");

    titleInput->setText(task.getTitle());
    categoryInput->setCurrentText(task.getCategory());
    priorityInput->setCurrentText(task.getPriority());
    dueDateInput->setDate(task.getDueDate());
    completedInput->setChecked(task.getCompleted());
}


// Validation
void TaskDialog::addTask()
{
    if (titleInput->text().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Missing Information!",
            "Please enter a title."
        );

        titleInput->setFocus();
        return;
    }

    accept();
}


// Getters
QString TaskDialog::getTitle() const
{
    return titleInput->text().trimmed();
}

QString TaskDialog::getCategory() const
{
    return categoryInput->currentText();
}

QString TaskDialog::getPriority() const
{
    return priorityInput->currentText();
}

QDate TaskDialog::getDueDate() const
{
    return dueDateInput->date();
}

bool TaskDialog::isCompleted() const
{
    return completedInput->isChecked();
}
