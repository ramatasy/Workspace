#include "Sidebar.h"
#include "FavoriteDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QIcon>
#include <QSize>
#include <QString>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QSettings>
#include <QVariant>
#include <QMenu>
#include <QAction>
#include <QList>





Sidebar::Sidebar()
{
    setFixedWidth(240); 

    QVBoxLayout *sidebarLayout = new QVBoxLayout(this);
    QLabel *titleLabel = new QLabel("WORKSPACE");
    sidebarLayout->addWidget(titleLabel);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #394039");

    sidebarLayout->setSpacing(8);

    QLabel* subtitleLabel = new QLabel("Personal productivity");
    sidebarLayout->addWidget(subtitleLabel);
    subtitleLabel->setStyleSheet("font-size: 12px; color: #8ca08c; font-weight: normal");
    
    sidebarLayout->addSpacing(20);

    dashboardButton = new QPushButton("Dashboard");   
    sidebarLayout->addWidget(dashboardButton);

    plannerButton = new QPushButton("Planner");
    sidebarLayout->addWidget(plannerButton);

    projectsButton = new QPushButton("Projects");
    sidebarLayout->addWidget(projectsButton);

    settingsButton = new QPushButton("Settings");
    

    sidebarLayout->addStretch(3);

    QIcon dashboardIcon(":/icons/layout-dashboard.svg");
    dashboardButton->setIcon(dashboardIcon);
    dashboardButton->setIconSize(QSize(20, 20));
    dashboardButton->setStyleSheet("background-color: transparent; border: none; border-radius: 10px; padding: 12px; text-align: left; color: #363d36");
    QObject::connect(dashboardButton, &QPushButton::clicked, this, [this]()
    {
        setActivePage(0);
        emit pageSelected(0);
    });

    QIcon plannerIcon(":/icons/calendar-days.svg");
    plannerButton->setIcon(plannerIcon);
    plannerButton->setIconSize(QSize(20, 20));
    plannerButton->setStyleSheet("background-color: transparent; border: none; border-radius: 10px; padding: 12px; text-align: left; color: #363d36");
    QObject::connect(plannerButton, &QPushButton::clicked, this, [this]()
    {
        setActivePage(1);
        emit pageSelected(1);
    });
   
    QIcon projectsIcon(":/icons/folder-kanban.svg");
    projectsButton->setIcon(projectsIcon);
    projectsButton->setIconSize(QSize(20, 20));
    projectsButton->setStyleSheet("background-color: transparent; border: none; border-radius: 10px; padding: 12px; text-align: left; color: #363d36");
    QObject::connect(projectsButton, &QPushButton::clicked, this, [this]()
    {
        setActivePage(2);
        emit pageSelected(2);
    });
  
    QIcon settingsIcon(":/icons/settings.svg");
    settingsButton->setIcon(settingsIcon);
    settingsButton->setIconSize(QSize(20, 20));
    settingsButton->setStyleSheet("background-color: transparent; border: none; border-radius: 10px; padding: 12px; text-align: left; color: #363d36");
    QObject::connect(settingsButton, &QPushButton::clicked, this, [this]()
    {
        setActivePage(3);
        emit pageSelected(3);
    });

    QFrame *separator = new QFrame;
    separator->setFrameShape(QFrame::HLine);
    sidebarLayout->addWidget(separator);
    
    QLabel *favoritesLabel = new QLabel("FAVORITES");
    favoritesLabel->setStyleSheet("font-size: 11px; font-weight: bold; color: #8CA08C");

    QPushButton *addFavoriteButton = new QPushButton("+");
    QHBoxLayout *favoritesHeaderLayout = new QHBoxLayout;
    favoritesHeaderLayout->addWidget(favoritesLabel);
    favoritesHeaderLayout->addStretch();
    favoritesHeaderLayout->addWidget(addFavoriteButton);
    sidebarLayout->addLayout(favoritesHeaderLayout);

    favoritesListLayout = new QVBoxLayout;
    sidebarLayout->addLayout(favoritesListLayout);
    loadFavorites();

    sidebarLayout->addStretch(1);

    addFavoriteButton->setFixedSize(28, 28);
    addFavoriteButton->setStyleSheet("background-color: #E8EFE5; border: none; border-radius: 7px; color: #596D55; font-size: 18px; font-weight: bold");


    FavoriteDialog *favoriteDialog = new FavoriteDialog(this);
    QObject::connect(addFavoriteButton, &QPushButton::clicked, this,
    [favoriteDialog]()
    {
        favoriteDialog->setFavoriteData("", "");
        favoriteDialog->open();
    });
    QObject::connect(favoriteDialog, &QDialog::accepted, this,  [this, favoriteDialog]()
{
    addFavorite(favoriteDialog->getFavoriteName(), favoriteDialog->getFavoriteUrl());
});
}


void Sidebar::addFavorite(QString name, QString url)
{
    QSettings settings("Workspace", "Workspace");
    QVariantList favorites = settings.value("favorites").toList();
    QVariantMap favorite;
    favorite["name"] = name;
    favorite["url"] = url;
    favorites.append(favorite);
    settings.setValue("favorites", favorites);
    displayFavorite(name, url);
}

void Sidebar::displayFavorite(QString name, QString url)
{
    QPushButton *favoriteButton = new QPushButton(name);

    favoriteButton->setStyleSheet(
        "background-color: #596D55;"
        "color: #FFFFFF;"
        "border-radius: 8px;"
        "padding: 10px;"
        "text-align: left;"
    );

    // Aktuelle URL im Button speichern
    favoriteButton->setProperty("favoriteUrl", url);

    favoritesListLayout->addWidget(favoriteButton);

    // Website beim Linksklick öffnen
    QObject::connect(favoriteButton, &QPushButton::clicked, this,
        [favoriteButton]()
        {
            QString currentUrl =
                favoriteButton->property("favoriteUrl").toString();
            QUrl website(currentUrl);
            if (website.isValid() == true && (website.scheme() == "http" || website.scheme() == "https") && website.host().isEmpty() == false)
            {
                QDesktopServices::openUrl(website);
            }
        });

    // Eigenes Rechtsklick-Menü aktivieren
    favoriteButton->setContextMenuPolicy(Qt::CustomContextMenu);

    QObject::connect(
        favoriteButton,
        &QWidget::customContextMenuRequested,
        this,
        [this, favoriteButton](const QPoint &pos)
        {
            QMenu menu(favoriteButton);

            QAction *editAction = menu.addAction("Edit favorite");
            QAction *deleteAction = menu.addAction("Delete favorite");

            QAction *selectedAction =
                menu.exec(favoriteButton->mapToGlobal(pos));

            // Immer die aktuellen Werte auslesen
            QString name = favoriteButton->text();
            QString url =
                favoriteButton->property("favoriteUrl").toString();

            if (selectedAction == editAction)
            {
                FavoriteDialog editDialog(this);
                editDialog.setWindowTitle("Edit Favorite");
                editDialog.setFavoriteData(name, url);

                if (editDialog.exec() == QDialog::Accepted)
                {
                    QString newName = editDialog.getFavoriteName();
                    QString newUrl = editDialog.getFavoriteUrl();

                    editFavorite(
                        name, url,
                        newName, newUrl,
                        favoriteButton
                    );
                }
            }

            if (selectedAction == deleteAction)
            {
                deleteFavorite(name, url, favoriteButton);
            }
        }
    );
}

void Sidebar::loadFavorites()
{
    QSettings settings("Workspace", "Workspace");
    QVariantList favorites = settings.value("favorites").toList();
    
    for (const QVariant &entry : favorites)
    {
        QVariantMap favorite = entry.toMap();
        QString name = favorite.value("name").toString();
        QString url = favorite.value("url").toString();
        displayFavorite(name, url);
    }
}

void Sidebar::deleteFavorite(QString name, QString url, QPushButton *button)
{
    QSettings settings("Workspace", "Workspace");
    QVariantList favorites = settings.value("favorites").toList();

    for (int i = 0; i < favorites.size(); i++)
    {
        QVariantMap favorite = favorites[i].toMap();

        if (favorite.value("name").toString() == name && favorite.value("url").toString() == url)
        {
            favorites.removeAt(i);
            break;
        }   
    }

    settings.setValue("favorites", favorites);
 
    button->deleteLater();
}

void Sidebar::editFavorite(QString oldName, QString oldUrl, QString newName, QString newUrl, QPushButton *button)
{
    QSettings settings("Workspace", "Workspace");
    QVariantList favorites = settings.value("favorites").toList();

    for (int i = 0; i < favorites.size(); i++)
    {
        QVariantMap favorite = favorites[i].toMap();

        if (favorite.value("name").toString() == oldName && favorite.value("url").toString() == oldUrl)
        {
            favorite["name"] = newName;
            favorite["url"] = newUrl;

            favorites[i] = favorite;
            break;
        }
    }

    settings.setValue("favorites", favorites);

    button->setText(newName);
    button->setProperty("favoriteUrl", newUrl);
}

void Sidebar::setActivePage(int index)
{
    QList<QPushButton*> buttons =
    {
        dashboardButton,
        plannerButton,
        projectsButton,
        settingsButton
    };


    for (int i = 0; i < buttons.size(); i++)
    {
        if (i == index)
        {
            buttons[i]->setStyleSheet("background-color: #afbfa8; border: none; border-radius: 10px; padding: 12px; text-align: left; color: #363d36");
        }
        
        else
        {
            buttons[i]->setStyleSheet("background-color: transparent; border: none; border-radius: 10px; padding: 12px; text-align: left; color: #363d36");
        }
        
    }
    
}