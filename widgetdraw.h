#ifndef WIDGETDRAW_H
#define WIDGETDRAW_H

#include <QImage>
#include <QWidget>
#include <QPainter>


class WidgetDraw : public QWidget
{
    Q_OBJECT
    QImage mImage;
    QPainter mPainter;
    QPoint mLastPos;
    bool mIsReadOnly = false;

public:
    explicit WidgetDraw(QWidget *parent = nullptr);
    void clear();

    QByteArray getData(int sz);
    void setData( const QPoint &res, const QByteArray& data );
    void setReadOnly(bool is = true){ mIsReadOnly = is; }

protected:
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void paintEvent(QPaintEvent *event);

signals:
};

#endif // WIDGETDRAW_H
