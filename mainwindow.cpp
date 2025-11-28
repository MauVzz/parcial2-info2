#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <cstdio>
#include <QtDebug>
#include <cmath>
#include <QDir>
#include <string>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->plot,SIGNAL(clicked()),this,SLOT(plot()));
    connect(ui->push,SIGNAL(clicked()),this,SLOT(verInstante()));
    connect(ui->compute,SIGNAL(clicked()),this,SLOT(calcularEnergia()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::leerArchivo(const QString &nombre)
{
    qDebug()<<"Directorio actual:"<<QDir::currentPath();

    t_datos.clear();
    x_datos.clear();
    y_datos.clear();
    c_datos.clear();

    std::string nom=nombre.toStdString();
    FILE *f=fopen(nom.c_str(),"rb");
    if(!f){
        qDebug()<<"No se pudo abrir:"<<nombre;
        return false;
    }

    fseek(f,0,SEEK_END);
    int size=ftell(f);
    fseek(f,0,SEEK_SET);

    int cant=size/(sizeof(float)*4);

    float x=0,y=0,t=0,c=0;

    for(int i=0;i<cant;i++){
        if(fread(&x,sizeof(float),1,f)!=1) break;
        if(fread(&y,sizeof(float),1,f)!=1) break;
        if(fread(&t,sizeof(float),1,f)!=1) break;
        if(fread(&c,sizeof(float),1,f)!=1) break;

        x_datos.push_back(x);
        y_datos.push_back(y);
        t_datos.push_back(t);
        c_datos.push_back(c);
    }

    fclose(f);

    return t_datos.size()>1;
}

void MainWindow::plot()
{
    if(!leerArchivo("registro_dron.dat")) return;

    int N=t_datos.size();
    QVector<double> vt(N),vx(N),vy(N),vc(N);

    for(int i=0;i<N;i++){
        vt[i]=t_datos[i];
        vx[i]=x_datos[i];
        vy[i]=y_datos[i];
        vc[i]=c_datos[i];
    }

    if(ui->plot_x->graphCount()==0) ui->plot_x->addGraph();
    ui->plot_x->graph(0)->setData(vt,vx);
    ui->plot_x->xAxis->setLabel("tiempo");
    ui->plot_x->yAxis->setLabel("x");
    ui->plot_x->rescaleAxes();
    ui->plot_x->replot();

    if(ui->plot_y->graphCount()==0) ui->plot_y->addGraph();
    ui->plot_y->graph(0)->setData(vt,vy);
    ui->plot_y->xAxis->setLabel("tiempo");
    ui->plot_y->yAxis->setLabel("y");
    ui->plot_y->rescaleAxes();
    ui->plot_y->replot();

    if(ui->plot_c->graphCount()==0) ui->plot_c->addGraph();
    ui->plot_c->graph(0)->setData(vt,vc);
    ui->plot_c->xAxis->setLabel("tiempo");
    ui->plot_c->yAxis->setLabel("bateria");
    ui->plot_c->rescaleAxes();
    ui->plot_c->replot();
}

int MainWindow::indiceTiempoCercano(float t)
{
    if(t_datos.isEmpty()) return -1;

    int k=0;
    float d=fabs(t_datos[0]-t);

    for(int i=1;i<t_datos.size();i++){
        float d2=fabs(t_datos[i]-t);
        if(d2<d){
            d=d2;
            k=i;
        }
    }
    return k;
}

void MainWindow::verInstante()
{
    if(t_datos.isEmpty()) return;

    bool ok=false;
    float t=ui->tiempo->text().toFloat(&ok);
    if(!ok) return;

    int k=indiceTiempoCercano(t);
    if(k<0) return;

    ui->tiempo->setText(QString::number(t_datos[k],'f',2));
    ui->x_coord->setText(QString::number(x_datos[k],'f',2));
    ui->y_coord->setText(QString::number(y_datos[k],'f',2));
    ui->bateria->setText(QString::number(c_datos[k],'f',2));
}

float MainWindow::area_bateria(float t1,float t2)
{
    if(t_datos.size()<2) return 0;

    if(t1>t2){
        float a=t1;
        t1=t2;
        t2=a;
    }

    int i1=indiceTiempoCercano(t1);
    int i2=indiceTiempoCercano(t2);

    if(i1<0||i2<0||i1==i2) return 0;
    if(i1>i2){
        int a=i1;
        i1=i2;
        i2=a;
    }

    float res=0;
    for(int i=i1;i<i2;i++){
        float dt=t_datos[i+1]-t_datos[i];
        res+=(c_datos[i]+c_datos[i+1])*dt*0.5f;
    }
    return res;
}

void MainWindow::calcularEnergia()
{
    if(t_datos.isEmpty()) return;

    bool ok1=false,ok2=false;
    float t1=ui->t_min->text().toFloat(&ok1);
    float t2=ui->t_max->text().toFloat(&ok2);
    if(!ok1||!ok2) return;

    float r=area_bateria(t1,t2);
    ui->energia->setText(QString::number(r,'f',3));
}
