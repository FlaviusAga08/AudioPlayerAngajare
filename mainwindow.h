#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtMultimedia>
#include <QtCore>
#include <QtWidgets>
#include "hotkeyfilter.h"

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

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_pushButton_Volume_clicked();

    void on_actionOpen_Audio_File_triggered();

    void on_pushButton_Play_clicked();

    void on_pushButton_Pause_clicked();

    void on_pushButton_Stop_clicked();

    void on_pushButton_Seek_Back_clicked();

    void on_pushButton_Seek_Forward_clicked();

    void on_horizontalSlider_Audio_File_Duration_valueChanged(int value);

    void on_horizontalSlider_Audio_Volume_valueChanged(int value);
    void on_positionChanged(qint64 position);
    void on_durationChanged(qint64 duration);

private:
    Ui::MainWindow *ui;
    bool IS_Muted = false;
    QMediaPlayer *MPlayer;
    QAudioOutput *AudioOutput;
    QString formatTime(qint64 ms);
    HotKeyFilter *m_hotkeyFilter;
};
#endif // MAINWINDOW_H
