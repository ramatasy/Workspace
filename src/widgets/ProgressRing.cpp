#include "ProgressRing.h"
#include <QPainter>
#include <QRectF>
#include <QPen>
#include <QColor>
#include <QFont>

ProgressRing::ProgressRing(QWidget *parent) : QWidget(parent)
{
    setFixedSize(170, 170);
}

void ProgressRing::setProgress(int v)
{
    if (v >=0 && v <=100)
    {
    progress = v;
    update();   
    }
}

void ProgressRing::setCenterText(const QString& text)
{
    centerText = text;
    update();
}

void ProgressRing::paintEvent(QPaintEvent* e)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    QRectF circleRect(15, 15, 140, 140);
    QPen backgroundPen(QColor("#E8EFE5"));
    backgroundPen.setWidth(12);
    painter.setPen(backgroundPen);
    painter.drawEllipse(circleRect);

    QPen progressPen(QColor("#8CA08C"));
    progressPen.setWidth(12);
    progressPen.setCapStyle(Qt::RoundCap);
    painter.setPen(progressPen);
    int spanAngle = (clockwise ? 1 : -1) * (5760 * progress) / 100;
    if (progress > 0)
    {
    painter.drawArc(circleRect, 1440, spanAngle);    
    }

    QRectF percentRect(25, 55, 120, 45);
    QRectF subtitleRect(25, 100, 120, 25);

    painter.setPen(QColor("#394039"));
    QFont percentFont;
    percentFont.setPointSize(24);
    percentFont.setBold(true);
    painter.setFont(percentFont);
    painter.drawText(percentRect, Qt::AlignCenter, centerText.isEmpty() ?  QString::number(progress) + "%" : centerText);
    
    QFont subtitleFont;
    subtitleFont.setPointSize(9);
    painter.setFont(subtitleFont);
    painter.drawText(subtitleRect, Qt::AlignCenter, centerText.isEmpty() ? "Task Completed" : "Focus Session");
}


