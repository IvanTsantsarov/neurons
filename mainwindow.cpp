#include <QGraphicsScene>
#include <QMessageBox>
#include <QGraphicsView>
#include <QFileDialog>
#include <QFile>
#include <QProgressBar>

#include "nn.h"
#include "nnstore.h"
#include "tools.h"
#include "common.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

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

    // ui->widgetNN->setReadOnly();

    // try to find db file
    bool isDB = false;
    QDir dir = QDir::current();
    for( auto i = 0; i < 4; i ++) {
        QString path = dir.absoluteFilePath("db.arff");


        if( QFile::exists(path) ) {
            isDB = readDB(path);
            break;
        };

        dir.cd("db");
        path = dir.absoluteFilePath("db.arff");
        if( QFile::exists(path) ) {
            isDB = readDB(path);
            break;
        };

        dir.cdUp();
    }

    if( !isDB ) {
        QMessageBox::critical(this, "Learning DB not found! Specify it manualy...", "DB error");
    }

    // create neuron network if db is loaded
    if( mDB.count() ) {
        createNN(mRes.x() * mRes.y(), 10, 2, 16);
    }

    ui->comboSide->setCurrentIndex(2);
    ui->widgetDraw->setMinimumSize( QSize(IMAGE_RES, IMAGE_RES) );

    mProgressBar = new QProgressBar(this);
    mProgressBar->setMinimum(0);
    mProgressBar->setMaximum(100);
    ui->statusbar->addPermanentWidget(mProgressBar);

    mPause = new QPushButton(this);
    mPause->setCheckable(true);
    mPause->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::MediaPlaybackPause));
    mPause->setToolTip("Pause training");
    ui->statusbar->addPermanentWidget(mPause);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setStatus(const QString &str)
{
    ui->statusbar->showMessage(str);
    qApp->processEvents();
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
            int maxValue = 0;
            foreach( QString d, digits) {
                bool isOk = false;
                int val = d.toInt(&isOk);
                if( val > maxValue ) {
                    maxValue = val;
                }
                ba.append(val);
                if( !isOk ) {
                    qDebug() << "Error on line" << line << "Digit:'" << d <<"'";
                    return false;
                }
            }

            if( maxValue) {
                // Scale values
                for( auto i = 0; i < ba.length(); i ++) {
                    ba[i] = static_cast<int>(ba[i]) * 255 / maxValue;
                }
            }else {
                qDebug() << "Waring:Empty buffer on the line:" << line;
                return false;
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

void MainWindow::setProgress(int progressPercents)
{
    mProgressBar->setValue(progressPercents);
    qApp->processEvents();
}

void MainWindow::setProgress(int quantity, int fromAll )
{
    mProgressBar->setValue(100 * quantity / fromAll );
    qApp->processEvents();
}

void MainWindow::createNN(int inputsCount, int outputsCount, int layersCount, int perLayerCount)
{
    mGanglion = new NeuralNetwork(inputsCount, outputsCount, layersCount, perLayerCount);
    ui->spinInputs->setValue(mGanglion->inputsCount());
    ui->spinOutputs->setValue(mGanglion->outputsCount());
    ui->spinLayers->setValue(mGanglion->layersCount());
    ui->spinPerLayer->setValue(mGanglion->perLayerCount());

    ui->spinNeuronLayer->setMaximum(mGanglion->layersCount() + 1);
    ui->spinNeuronLayer->setValue(0);
    ui->spinNeuronIndex->setValue(0);

    setReadonlyParamsNN();
}

void MainWindow::updateNeuronInfo()
{
    ui->textNeuronInfo->clear();

    /// Todo: implement it
    if( !mGanglion) {
        return;
    }

    int layer = ui->spinNeuronLayer->value();
    int index = ui->spinNeuronIndex->value();

    Neuron& n = !layer ? mGanglion->input(index) :
                    ( layer == mGanglion->layersCount() ?
                    mGanglion->output(index) : mGanglion->hidden(layer-1,index) );
    // ui->textNeuronInfo->appendPlainText(QString("%1").arg(n.bias()));
    int count = n.weights().count();
    for( auto i = 0; i < count; i ++) {
        ui->textNeuronInfo->appendPlainText(QString("%1").arg(n.w(i)));
    }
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
    int side = ui->comboSide->currentText().toInt();
    mView->setMinimumSize( QSize(side * mRes.x(), side * mRes.y()) );
}


void MainWindow::on_btnClear_clicked()
{
    ui->widgetDraw->clear();
    setStatus("Blackboard cleared.");
}



void MainWindow::on_btnPreview_clicked()
{
    bool isEmpty = false;
    QByteArray data = ui->widgetDraw->getData(mRes.x(), &isEmpty);
    int side = ui->comboSide->currentText().toInt();

    if( isEmpty ) {
        setStatus("Draw something on the right Blackboard!");
    }else {
        setStatus("On the left is the preview of what you draw...");
    }

    drawGrayTable(side, mRes.x(), mRes.y(), data );
}

void MainWindow::train()
{
    setStatus("Education started...");
    if( !mGanglion ) {
        mGanglion = new NeuralNetwork(mRes.x() * mRes.y(), 10, 2, 16);
    }else {
        mGanglion->init();
    }

    mIsTrained = false;

    auto keys = mDB.keys();

    int allSamples = 0;
    foreach(int key, keys) {
        QList<QByteArray> &ls = mDB[key];
        allSamples += ls.count();
    }

    Array<VTYPE> data(mGanglion->inputsCount());

    int trainItterations = ui->spinTrainingItterations->value();

    for(auto currentSample = 0; currentSample < trainItterations; currentSample ++) {

        int key = keys[rndInt(0, keys.count()-1)];
        QList<QByteArray> &ls = mDB[key];

        setStatus( QString("Training class: %1...").arg(key) );

        setProgress(currentSample, trainItterations);

        foreach( const QByteArray& ba, ls ) {

            // convert data from byte to float
            normalizeData(ba, data);

            mGanglion->train( data.data(), key );

            bool isUpdateInfo = true;
            while( mPause->isChecked() ){
                qApp->processEvents();
                if( isUpdateInfo ) {
                    updateNeuronInfo();
                    isUpdateInfo = false;
                }
            }
        }
    }

    mIsTrained = true;
    setStatus("Training done!");
}

bool MainWindow::previewCurrentNN()
{
    /// Todo: implement it
    if( !mGanglion) {
        return false;
    }
/*
    int cx = mGanglion->layersCount() * mGanglion->perLayerCount();

    for( auto il = 0; il < mGanglion->layersCount(); il ++) {
        for( auto in = 0; in < mGanglion->perLayerCount(); in ++) {
            const Neuron& n = mGanglion->layer(il, in);
        }
    }
*/

    return true;
}

void MainWindow::setReadonlyParamsNN(bool is)
{
    ui->spinInputs->setReadOnly(is);
    ui->spinOutputs->setReadOnly(is);
    ui->spinLayers->setReadOnly(is);
    ui->spinPerLayer->setReadOnly(is);
}


void MainWindow::on_actionEducate_triggered()
{
    train();
}


void MainWindow::on_btnGuess_clicked()
{
    if( !mIsTrained ) {
        setStatus("Neural network not trained!");
        return;
    }

    bool isEmpty = false;
    QByteArray src = ui->widgetDraw->getData(mRes.x(), &isEmpty);
    int side = ui->comboSide->currentText().toInt();

    if( isEmpty ) {
        setStatus("Draw something on the right Blackboard!");
        return;
    }

    Array<VTYPE> dst(mGanglion->inputsCount());
    normalizeData(src, dst);

    if( !mGanglion ) {
        setStatus("Neuron network not educated!");
    }else {
        setStatus("Guessing..");
        int resultIndex = mGanglion->guess(dst.data());
        setStatus( QString("Answer is:%1").arg(resultIndex) );
    }
}


void MainWindow::on_actionSave_triggered()
{
    if( !mGanglion ) {
        setStatus( QString("Error:Neuron network not creted!") );
        return;
    }

    QString path = QFileDialog::getSaveFileName(this, "Select save name",
                                                    QDir::currentPath(),
                                                    tr("JSon file (*.json)"));
    if( path.isEmpty()) {
        return;
    }

    if( !NNStore::save(mGanglion, path) ) {
        setStatus( QString("Error saving %1").arg(path));
        return;
    }

    setStatus( QString("File saved %1").arg(path));
}


void MainWindow::on_actionLoad_triggered()
{
    QString path = QFileDialog::getOpenFileName(this, "Open neural network save",
                                                QDir::currentPath(),
                                                tr("JSon file (*.json)"));
    if( path.isEmpty()) {
        return;
    }

    if( mGanglion ) {
        delete mGanglion;
    }

    mGanglion = NNStore::load(path);

    if( mGanglion ) {
        setStatus( QString("File %1 loaded!").arg(path) );
    }
}

void MainWindow::on_spinNeuronLayer_valueChanged(int arg1)
{
    if( !mGanglion ) {
        return;
    }

    int count = mGanglion->perLayerCount();
    ui->spinNeuronIndex->setMaximum(count);
    ui->spinNeuronIndex->setValue(0);
    updateNeuronInfo();
}


void MainWindow::on_spinNeuronIndex_valueChanged(int arg1)
{
    updateNeuronInfo();
}


void MainWindow::on_btnTrain_clicked()
{
    train();
}

