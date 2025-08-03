#include <QGraphicsScene>
#include <QGraphicsView>
#include <QFileDialog>
#include <QFile>
#include "tools.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#define SHIFT_FACTOR 3


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mScene = new QGraphicsScene(this);
    mScene->setBackgroundBrush(QBrush(qRgb(0, 0, 0)));

    mView = new QGraphicsView(mScene, this);
    ui->layoutMain->addWidget(mView);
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
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setStatus(const QString &str)
{
    ui->statusbar->showMessage(str);
}

void MainWindow::drawGrayTable(int side, int w, int h, const char *data, bool swapXY)
{
    int dataIndex = 0;
    mScene->clear();

    for( int iw = 0; iw < w; iw ++) {
        for( int ih = 0; ih < h; ih ++) {
            uint8_t c = data[dataIndex++];
            if( swapXY ) {
                mScene->addRect(ih*side, iw*side, side, side, QPen(),QBrush(qRgb(c, c, c)) );
            }
            else {
                mScene->addRect(iw*side, ih*side, side, side, QPen(),QBrush(qRgb(c, c, c)) );
            }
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

    setStatus("Opening " + path + "...");
    qDebug() << "Opening " << path << "...";

    QString str = QString::fromLatin1( f.readLine() );

    bool isParsing = false;

    mDB.clear();

    int rowLength = 0;
    int line = 0;
    int charSize = 0;

    ui->spinSample->clear();
    ui->comboRes->clear();
    ui->comboClass->clear();
    ui->spinSample->setEnabled(false);
    ui->comboRes->setEnabled(false);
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
    }

    ui->spinSample->setEnabled(true);
    ui->comboRes->setEnabled(true);
    ui->comboClass->setEnabled(true);

    // fill character class combo
    auto keys = mDB.keys();
    foreach( int charClass, keys) {
        ui->comboClass->addItem( QString("%1").arg(charClass) );
    }

    // decay rowLength into composite numbers
    mResList = Tools::divisionPairs(charSize);

    foreach(QPoint p, mResList) {
        ui->comboRes->addItem(QString("%1x%2").arg(p.x()).arg(p.y()));
    };

    // select middle in the list resolution
    ui->comboRes->setCurrentIndex(mResList.count() / 2);

    setStatus("Done!");

    refreshGraphicsView();

    return true;
}

void MainWindow::refreshGraphicsView()
{
    int currentRes = ui->comboRes->currentIndex();
    if( currentRes < 0) {
        return;
    }
    QPoint pt = mResList[currentRes];
    int side = ui->comboSide->currentText().toInt();
    int charIndex = ui->spinSample->value();

    int charClass = ui->comboClass->currentText().toInt();

    const char* data = mDB[charClass][charIndex].data();
    drawGrayTable(side, pt.x(), pt.y(), data, true );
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
}

void MainWindow::on_comboClass_currentTextChanged(const QString &arg1)
{
    QList<QByteArray>& ls = mDB[arg1.toInt()];

    ui->spinSample->setMinimum(0);
    ui->spinSample->setMaximum(ls.count() - 1);
    ui->spinSample->setValue(0);

    refreshGraphicsView();
}

