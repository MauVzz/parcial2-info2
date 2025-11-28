#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include <math.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QVector<float> t_datos;
    QVector<float> x_datos;
    QVector<float> y_datos;
    QVector<float> c_datos;

    bool leerArchivo(const QString &nombre);
    int indiceTiempoCercano(float t);
    float area_bateria(float tmin, float tmax);

public slots:
    void plot();
    void verInstante();
    void calcularEnergia();
};

#endif // MAINWINDOW_H
