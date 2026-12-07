#pragma once
#include <QDialog>
#include <QString>

class QLineEdit;


class FavoriteDialog : public QDialog
{
    private:
    QLineEdit *favoriteNameInput;
    QLineEdit *favoriteUrlInput;

    void saveFavorite();
    
    public:
    FavoriteDialog(QWidget *parent = nullptr);

    QString getFavoriteName() const;
    QString getFavoriteUrl() const;

    void setFavoriteData(QString name, QString url);



};