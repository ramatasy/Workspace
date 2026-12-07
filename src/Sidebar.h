#pragma once
#include <QFrame>
#include <QString>


class QPushButton;

class QVBoxLayout;

class Sidebar : public QFrame
{
    Q_OBJECT

    signals:
    void pageSelected(int index);


    private:
    QVBoxLayout *favoritesListLayout;
    QPushButton *dashboardButton;
    QPushButton *plannerButton;
    QPushButton *projectsButton;
    QPushButton *settingsButton;

    void setActivePage(int index);

    void editFavorite(QString oldName, QString oldUrl, QString newName, QString newUrl, QPushButton *button);

    void addFavorite(QString name, QString url);
    void displayFavorite(QString name, QString url);
    void loadFavorites();
    void deleteFavorite(QString name, QString url, QPushButton *button);

    public:
    Sidebar();
};

