
#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QDialog>
#include <QTextEdit>
#include <QHBoxLayout>
#include <QFontMetrics>

class ExpandableText : public QWidget
{
public:
    ExpandableText(const QString& title,
                   const QString& content,
                   int maxLines = 2,
                   QWidget *parent = nullptr)
        : QWidget(parent)
    {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(4);

        QPushButton *expandButton = new QPushButton("Show description ↗");
        expandButton->setCursor(Qt::PointingHandCursor);
        expandButton->setStyleSheet(
            "QPushButton {"
            "color: #647264;"
            "background: transparent;"
            "border: none;"
            "text-align: left;"
            "font-size: 11px;"
            "}"
            "QPushButton:hover {"
            "color: #394039;"
            "}"
        );

        layout->addWidget(expandButton);

        QObject::connect(expandButton, &QPushButton::clicked,
                         this, [this, title, content]()
        {
            QDialog dialog(this);
            dialog.setWindowTitle(title);
            dialog.resize(520, 400);

            QVBoxLayout *dialogLayout = new QVBoxLayout(&dialog);

            QLabel *dialogTitle = new QLabel(title);
            dialogTitle->setWordWrap(true);
            dialogTitle->setStyleSheet(
                "font-size: 19px;"
                "font-weight: 600;"
                "color: #394039;"
            );

            QTextEdit *fullContent = new QTextEdit;
            fullContent->setPlainText(content);
            fullContent->setReadOnly(true);
            fullContent->setStyleSheet(
                "background: white;"
                "color: #647264;"
                "border: 1px solid #E8EFE5;"
                "border-radius: 8px;"
                "padding: 10px;"
            );

            QPushButton *closeButton = new QPushButton("Close");

            dialogLayout->addWidget(dialogTitle);
            dialogLayout->addWidget(fullContent);
            dialogLayout->addWidget(closeButton);

            QObject::connect(closeButton, &QPushButton::clicked,
                             &dialog, &QDialog::accept);

            dialog.exec();
        });
    }
};
