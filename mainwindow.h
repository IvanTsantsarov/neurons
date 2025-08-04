#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QGraphicsScene;
class QGraphicsView;
class NeuronNetwork;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    QGraphicsScene* mScene = nullptr;
    QGraphicsView* mView = nullptr;

    QMap<int, QList<QByteArray>> mDB;
    QPoint mRes;

    void refreshGraphicsView();
    void educate();

    NeuronNetwork* mBrain = nullptr;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setStatus(const QString& str);

    void drawGrayTable(int side, int w, int h, const char *data );
    bool readDB(const QString& path);
    bool guess(int& result);

private slots:
    void on_actionOpen_db_triggered();

    void on_spinSample_valueChanged(int);

    void on_comboClass_currentTextChanged(const QString &arg1);

    void on_comboSide_currentIndexChanged(int index);

    void on_btnClear_clicked();

    void on_btnPreview_clicked();

    void on_actionEducate_triggered();

    void on_btnGuess_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
