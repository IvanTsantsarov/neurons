#include <QMouseEvent>
#include <QPaintEvent>
#include <QPainterPath>

#include "widgetdraw.h"
#include "common.h"

#define DRAW_COLOR QColor( 255, 255, 255)
#define PEN_SIZE IMAGE_RES/10

WidgetDraw::WidgetDraw(QWidget *parent)
    : QWidget{parent},
    mImage(QSize(IMAGE_RES, IMAGE_RES), QImage::Format_RGB32 ),
    mPainter(&mImage)
{
    mImage.fill(qRgb(0, 0, 0));
    mPainter.setBrush(QBrush(DRAW_COLOR));
    mPainter.setPen(QPen(DRAW_COLOR, PEN_SIZE));
    setMinimumHeight(IMAGE_RES);
    setMinimumWidth(IMAGE_RES);

}

void WidgetDraw::clear()
{
    mImage.fill(qRgb(0, 0, 0));
    update(rect());
}

QByteArray WidgetDraw::getData(int sz, bool* isEmpty)
{
    QImage image = mImage.scaled(QSize(sz, sz), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QByteArray ba(sz*sz, 0);

    if( isEmpty ) {
        *isEmpty = true;
    }
    for( auto y = 0; y < sz; y ++) {
        for( auto x = 0; x < sz; x ++) {
            QColor c = image.pixel(x, y);
            char ch = c.red();
            ba[x + y*sz] = ch;

            if( isEmpty && ch ) {
                *isEmpty = false;
            }

        }
    }

    return ba;
}

bool WidgetDraw::setData(const QPoint &res, const QByteArray &data)
{
    if( res.x()* res.y() != data.count()) {
        return false;
    }

    QImage image(res.x(), res.y(), QImage::Format_RGB32);
    image.fill(QColor(0, 0, 0));

    for( auto y = 0; y < res.y(); y ++) {
        for( auto x = 0; x < res.x(); x ++) {
            char c = data[x + y * res.x()];
            image.setPixel(x, y, qRgb(c, c, c));
        }
    }

    update();

    return true;
}

void WidgetDraw::mousePressEvent(QMouseEvent *event)
{
    mLastPos = event->pos();
}

void WidgetDraw::mouseReleaseEvent(QMouseEvent *event)
{
    mLastPos = QPoint();
}

void WidgetDraw::mouseMoveEvent(QMouseEvent *event)
{
    if( mIsReadOnly ) {
        return;
    }
    mPainter.drawLine( mLastPos,  event->pos());
    update();
    mLastPos = event->pos();
}

void WidgetDraw::paintEvent(QPaintEvent *event)
{
    QPainter p(this);
    p.drawImage(QRect(0, 0, IMAGE_RES, IMAGE_RES), mImage );
    p.end();
}
