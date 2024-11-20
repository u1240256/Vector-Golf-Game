#include "mainwindow.h"

#include "GolfMath/Vector2.h"
#include "GolfMath/Matrix2x2.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    Vector2 vec(2,3);
    qDebug() << vec;

    Matrix2x2 mat(Vector2(0,1), Vector2(1,0));
    Matrix2x2 mat2(Vector2(2,3), Vector2(3,2));
    qDebug() << mat;
    qDebug() << mat2;

    Vector2 multVec = mat * vec;
    float vecSqr = vec * vec;

    qDebug() << vecSqr;

    qDebug() << multVec;

    Matrix2x2 multMat = mat2 * mat;

    qDebug() << multMat;


    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
