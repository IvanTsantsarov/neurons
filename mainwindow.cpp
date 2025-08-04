#include <QGraphicsScene>
#include <QGraphicsView>
#include <QFileDialog>
#include <QFile>

#include "nn.h"
#include "tools.h"
#include "common.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#define SHIFT_FACTOR 3


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mScene = new QGraphicsScene(this);
    // mScene->setBackgroundBrush(QBrush(qRgb(0, 0, 0)));

    mView = new QGraphicsView(mScene, this);
    ui->layoutPreview->addWidget(mView);
    mView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mView->show();

    // try to find db file
    QDir dir = QDir::current();
    for( auto i = 0; i < 4; i ++) {
        QString path = dir.absoluteFilePath("db.arff");

        if( QFile::exists(path) ) {
            readDB(path);
            break;
        };

        dir.cd("db");
        path = dir.absoluteFilePath("db.arff");
        if( QFile::exists(path) ) {
            readDB(path);
            break;
        };

        dir.cdUp();
    }

    ui->comboSide->setCurrentIndex(1);
    ui->widgetDraw->setMinimumSize( QSize(IMAGE_RES, IMAGE_RES) );
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setStatus(const QString &str)
{
    ui->statusbar->showMessage(str);
}

void MainWindow::drawGrayTable(int side, int w, int h, const char *data)
{
    int dataIndex = 0;
    mScene->clear();

    for( int ih = 0; ih < h; ih ++) {
        for( int iw = 0; iw < w; iw ++) {
            uint8_t c = data[dataIndex++];
            mScene->addRect(iw*side, ih*side, side, side, QPen(),QBrush(qRgb(c, c, c)) );
        }
    }
}

bool MainWindow::readDB(const QString &path)
{

    QFile f(path);
    if( !f.open(QIODevice::ReadOnly) ) {
        qDebug() << "Error opening" << path;
        setStatus("Error opening " + path);
        return false;
    }

    mRes = QPoint(8, 8);

    setStatus("Opening " + path + "...");
    qDebug() << "Opening " << path << "...";

    QString str = QString::fromLatin1( f.readLine() );

    bool isParsing = false;

    mDB.clear();

    int rowLength = 0;
    int line = 0;
    int charSize = 0;

    ui->spinSample->clear();
    ui->comboClass->clear();
    ui->spinSample->setEnabled(false);
    ui->comboClass->setEnabled(false);

    while( !str.isEmpty() ) {

        str.remove('\n');
        str.remove('\r');

        if( !isParsing ) {
            if( "@data" == str ) {
                isParsing = true;
                qDebug() << "Start recording on line" << line;
            }
        }else {
            QStringList digits = str.split(',');
            if( !digits.count() ) {
                qDebug() << "Empty line" << line;
                continue;
            }

            if( !rowLength) {
                rowLength = digits.count();
                charSize = rowLength - 1;
                qDebug() << "Symbols count obtained:" << digits.count();
            }else
            if( rowLength != digits.count()) {
                setStatus("Error:Inconsistent db!");
                qDebug() << "Error on line" << line << "Symbols count:" << digits.count();
                return false;
            }

            // extract class
            int charClass = digits.last().toInt();
            digits.removeLast();


            QByteArray ba;
            foreach( QString d, digits) {
                bool isOk = false;
                ba.append(d.toInt(&isOk) << SHIFT_FACTOR);
                if( !isOk ) {
                    qDebug() << "Error on line" << line << "Digit:'" << d <<"'";
                    return false;
                }
            }

            mDB[charClass].append(ba);
        }

        // read another line
        str = QString::fromLatin1( f.readLine() );
        line ++;
    }

    if(!isParsing) {
        setStatus("Error parsing! Data marker not found.");
        qDebug("Error parsing - @data not found");
        return false;
    }

    ui->spinSample->setEnabled(true);
    ui->comboClass->setEnabled(true);

    // fill character class combo
    auto keys = mDB.keys();
    foreach( int charClass, keys) {
        ui->comboClass->addItem( QString("%1").arg(charClass) );
    }

    setStatus("Data base loaded!");

    refreshGraphicsView();

    return true;
}

bool MainWindow::guess(int &result)
{
    if( !mBrain ) {
        return false;
    }

    return true;
}

void MainWindow::refreshGraphicsView()
{
    if( mDB.isEmpty() ) {
        return;
    }

    int charIndex = ui->spinSample->value();

    int charClass = ui->comboClass->currentText().toInt();

    const char* data = mDB[charClass][charIndex].data();
    int side = ui->comboSide->currentText().toInt();
    drawGrayTable(side, mRes.x(), mRes.y(), data );
}




void MainWindow::on_actionOpen_db_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Select DB",
                                                    QDir::currentPath(),
                                                    tr("Text DB (*.arff)"));
    if( fileName.isEmpty()) {
        return;
    }

    readDB(fileName);
}


void MainWindow::on_spinSample_valueChanged(int)
{
    refreshGraphicsView();
    setStatus(QString("Sample choosen: %1").arg(ui->spinSample->value()));
}

void MainWindow::on_comboClass_currentTextChanged(const QString &arg1)
{
    int charClass = arg1.toInt();
    QList<QByteArray>& ls = mDB[charClass];

    setStatus(QString("Class choosen: %1. Samples available: %2").arg(charClass).arg(ls.count()));

    ui->spinSample->setMinimum(0);
    ui->spinSample->setMaximum(ls.count() - 1);
    ui->spinSample->setValue(0);

    refreshGraphicsView();
}


void MainWindow::on_comboSide_currentIndexChanged(int index)
{
    refreshGraphicsView();
    setStatus(QString("Pixel size changed to %1").arg(ui->comboSide->currentText()));
}


void MainWindow::on_btnClear_clicked()
{
    ui->widgetDraw->clear();
    setStatus("Blackboard cleared.");
}



void MainWindow::on_btnPreview_clicked()
{
    QByteArray data = ui->widgetDraw->getData(mRes.x());
    int side = ui->comboSide->currentText().toInt();
    bool isEmpty = true;
    foreach( char ch, data ) {
        if( ch ) {
            isEmpty = false;
            break;
        }
    }

    if( isEmpty ) {
        setStatus("Draw something on the right Blackboard!");
    }else {
        setStatus("On the left is the preview of what you draw...");
    }

    drawGrayTable(side, mRes.x(), mRes.y(), data );
}

void MainWindow::educate()
{
    setStatus("Education started...");
    mBrain = new NeuronNetwork(mRes.x() * mRes.y(), 10, 16, 2);

    auto keys = mDB.keys();
    foreach(int key, keys) {
        QList<QByteArray> &ls = mDB[key];
        setStatus( QString("Education case: %1...").arg(key) );
        foreach( const QByteArray& ba, ls ) {
            mBrain->learn( reinterpret_cast<const DATA*>(ba.data()), key );
        }
    }

    setStatus("Education done!");
}


void MainWindow::on_actionEducate_triggered()
{
    educate();
}


void MainWindow::on_btnGuess_clicked()
{
    int result = -1;
    if( !guess(result) ) {
        setStatus("Neuron network not educated!");
    }else {
        setStatus("Guessing..");
    }
}

