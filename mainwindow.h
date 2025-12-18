#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "nn.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QGraphicsScene;
class QGraphicsView;
class QProgressBar;
class QPushButton;
class NeuralNetwork;


class MainWindow : public QMainWindow
{
    Q_OBJECT

    QGraphicsScene* mScene = nullptr;
    QGraphicsView* mView = nullptr;
    QProgressBar* mProgressBar = nullptr;
    QPushButton* mPause = nullptr;

    QMap<int, QList<QByteArray>> mDB;
    QPoint mRes;

    void refreshGraphicsView();
    void train();
    bool previewCurrentNN();

    NeuralNetwork* mGanglion = nullptr;

    void setReadonlyParamsNN(bool is = true);

    bool mIsTrained = false;

    void normalizeData(const QByteArray& src, Array<VTYPE>& dst)
    {
        for( auto i = 0; i < src.count(); i ++ ) {
            dst[i] = static_cast<VTYPE>(static_cast<uint8_t>(src[i])) * (1.0f/255.0f);
        }
    }

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setStatus(const QString& str);

    void drawGrayTable(int side, int w, int h, const char *data );
    bool readDB(const QString& path);
    void setProgress(int progressPercents = 0);
    void setProgress(int quantity, int fromAll );

    void createNN(int inputsCount, int outputsCount, int layersCount, int perLayerCount);

    inline bool trained(){ return mIsTrained; }
    void updateNeuronInfo();

private slots:
    void on_actionOpen_db_triggered();

    void on_spinSample_valueChanged(int);

    void on_comboClass_currentTextChanged(const QString &arg1);

    void on_comboSide_currentIndexChanged(int index);

    void on_btnClear_clicked();

    void on_btnPreview_clicked();

    void on_actionEducate_triggered();

    void on_btnGuess_clicked();

    void on_actionSave_triggered();

    void on_actionLoad_triggered();

    void on_spinNeuronLayer_valueChanged(int arg1);

    void on_spinNeuronIndex_valueChanged(int arg1);

    void on_btnTrain_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
