#pragma once
#include <QWidget>

class QPaintEvent;

class ProgressRing : public QWidget
{
    private:
    int progress = 0;
    QString centerText;
    bool clockwise = false;

    protected:
    void paintEvent(QPaintEvent* e) override;

    public:
    ProgressRing(QWidget *parent = nullptr);
    void setProgress(int v);
    void setCenterText(const QString& text);
    void setClockwise(bool enabled)
    {
        clockwise = enabled;
        update();
    }
};