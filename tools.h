#ifndef TOOLS_H
#define TOOLS_H

#include <QList>
#include <QMap>
#include <QVector2D>

class Tools
{
public:
    Tools();
    static QList<int> primeFactorization(int n);
    static QList<QPoint> divisionPairs(int n);
};

#endif // TOOLS_H
