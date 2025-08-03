#include "tools.h"

Tools::Tools() {}

QList<int> Tools::primeFactorization(int n)
{
    QList<int> res;
    int z = 2;

    while (z * z <= n) {
        if (n % z == 0) {
            res.append(z);
            n /= z;
        } else {
            z++;
        }

        if( n > 1 ) {
            res.append(n);
        }
    }

    return res;
}

QList<QPoint> Tools::divisionPairs(int n)
{
    QList<QPoint> res;
    int z = 2;

    while (z < n) {
        if (n % z == 0) {
            res.append( QPoint(z, n/z) );
        }

        z++;
    }

    return res;
}
