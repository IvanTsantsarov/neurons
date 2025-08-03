#ifndef WIDGETDRAW_H
#define WIDGETDRAW_H

#include <QImage>
#include <QWidget>
#include <QPainter>

#define BRUSH_SIZE 10
#define IMAGE_RES 256

class WidgetDraw : public QWidget
{
    Q_OBJECT
    QImage mImage;
    QPainter mPainter;

public:
    explicit WidgetDraw(QWidget *parent = nullptr);
    void clear();

    QByteArray getData(int sz);

protected:
    void mouseMoveEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *event);

signals:
};

#endif // WIDGETDRAW_H
