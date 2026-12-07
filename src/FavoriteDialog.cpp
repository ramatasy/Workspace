#include "FavoriteDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QUrl>
#include <QMessageBox>

FavoriteDialog::FavoriteDialog(QWidget *parent) : QDialog(parent)
{
    
    setWindowTitle("Add Favorite");
    resize(420, 300);
    setStyleSheet("background-color: #FFFFFF; color: #363D36");

    
    QVBoxLayout *favoriteDialogLayout = new QVBoxLayout(this);
    favoriteDialogLayout->setContentsMargins(24, 24, 24, 24);

    QLabel *favoriteNameLabel = new QLabel("Shortcut name");
    favoriteDialogLayout->addWidget(favoriteNameLabel);
    favoriteNameInput = new QLineEdit;
    favoriteNameInput->setPlaceholderText("e.g. Webex");
    favoriteDialogLayout->addWidget(favoriteNameInput);
    
    QLabel *favoriteUrlLabel = new QLabel("Website URL");
    favoriteDialogLayout->addWidget(favoriteUrlLabel);
    favoriteUrlInput = new QLineEdit;
    favoriteUrlInput->setPlaceholderText("https://example.com");
    favoriteDialogLayout->addWidget(favoriteUrlInput);

    favoriteDialogLayout->addStretch();

    QHBoxLayout *favoriteButtonLayout = new QHBoxLayout;

    QPushButton *cancelButton = new QPushButton("Cancel");
    QPushButton *saveFavoriteButton = new QPushButton("Add Favorite");

    favoriteButtonLayout->addStretch();

    favoriteButtonLayout->addWidget(cancelButton);
    cancelButton->setStyleSheet("background-color: #FFFFFF; color: #363D36; border: 1px solid #DDE5DA; border-radius: 8px; padding: 10px 16px");
   
    favoriteButtonLayout->addWidget(saveFavoriteButton);
    favoriteDialogLayout->addLayout(favoriteButtonLayout);
    saveFavoriteButton->setStyleSheet("background-color: #596D55; color: #FFFFFF; border: none; border-radius: 8px; padding: 10px 16px; font-weight: bold");

    QObject::connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    QObject::connect(saveFavoriteButton, &QPushButton::clicked, this, &FavoriteDialog::saveFavorite);
  
}

void FavoriteDialog::saveFavorite()
{
    QString favoriteName = favoriteNameInput->text();
    QString favoriteUrl = favoriteUrlInput->text();

    if (favoriteName.trimmed().isEmpty() || favoriteUrl.trimmed().isEmpty())
    {
        QMessageBox::warning(this, "Missing Information!", "Please enter a name and URL." );
        return;
    }
  
    QUrl url(favoriteUrl.trimmed());

    if (url.isValid() == false)
    {
        QMessageBox::warning(this, "Invalid URL!", "Please enter a valid website URL." );
        return;
    }
    
    if (url.scheme() != "http" && url.scheme() != "https")
    {
        QMessageBox::warning(this, "Invalid URL!", "Please enter a valid website URL." );
        return;
    }

    if (url.host().isEmpty() == true)
    {
        QMessageBox::warning(this, "Invalid URL!", "Please enter a valid website URL." );
        return;
    }

    accept();
}

QString FavoriteDialog::getFavoriteName() const
{
    return favoriteNameInput->text().trimmed();
}

QString FavoriteDialog::getFavoriteUrl() const
{
    return favoriteUrlInput->text().trimmed();
}

void FavoriteDialog::setFavoriteData(QString name, QString url)
{
    favoriteNameInput->setText(name);
    favoriteUrlInput->setText(url);
}
