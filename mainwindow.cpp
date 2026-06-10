#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QFileInfo>
#include <QStyle>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    MPlayer = new QMediaPlayer(this);
    AudioOutput = new QAudioOutput(this);
    MPlayer->setAudioOutput(AudioOutput);
    connect(MPlayer, &QMediaPlayer::positionChanged, this, &MainWindow::on_positionChanged);
    connect(MPlayer, &QMediaPlayer::durationChanged, this, &MainWindow::on_durationChanged);
    ui->pushButton_Play->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->pushButton_Pause->setIcon(style()->standardIcon(QStyle::SP_MediaPause));
    ui->pushButton_Stop->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
    ui->pushButton_Seek_Back->setIcon(style()->standardIcon(QStyle::SP_MediaSeekBackward));
    ui->pushButton_Seek_Forward->setIcon(style()->standardIcon(QStyle::SP_MediaSeekForward));
    ui->horizontalSlider_Audio_Volume->setRange(0, 100);
    ui->horizontalSlider_Audio_Volume->setValue(70);
    m_hotkeyFilter = new HotKeyFilter(this);
    qApp->installNativeEventFilter(m_hotkeyFilter);
    connect(m_hotkeyFilter, &HotKeyFilter::playPausePressed, this, [this]() {
        if (MPlayer->playbackState() == QMediaPlayer::PlayingState) {
            MPlayer->pause();
        } else {
            MPlayer->play();
        }
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    if (m_hotkeyFilter) {
        m_hotkeyFilter->registerGlobalHotkey(this->winId());
    }
}

void MainWindow::on_pushButton_Volume_clicked()
{
    if(IS_Muted == false)
    {
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolumeMuted));
        AudioOutput->setMuted(true);
        IS_Muted = true;
    } else
    {
        ui->pushButton_Volume->setIcon(style()->standardIcon(QStyle::SP_MediaVolume));
        AudioOutput->setMuted(false);
        IS_Muted = false;
    }
}

void MainWindow::on_actionOpen_Audio_File_triggered()
{
    QString FileName = QFileDialog::getOpenFileName(this, tr("Set Audio File"), "", tr("Audio Files (*.mp3 *.wav)"));
    if(!FileName.isEmpty()) {
        MPlayer->setSource(QUrl::fromLocalFile(FileName));
        QFileInfo fileinfo(FileName);
        ui->label_File_Name->setText(fileinfo.fileName());
    }
}

void MainWindow::on_pushButton_Play_clicked()
{
    MPlayer->play();
}

void MainWindow::on_pushButton_Pause_clicked()
{
    MPlayer->pause();
}

void MainWindow::on_pushButton_Stop_clicked()
{
    MPlayer->stop();
}

void MainWindow::on_pushButton_Seek_Back_clicked()
{
    qint64 newPosition = std::max(qint64(0), MPlayer->position() - 5000);
    MPlayer->setPosition(newPosition);
}

void MainWindow::on_pushButton_Seek_Forward_clicked()
{
    qint64 newPosition = std::min(MPlayer->duration(), MPlayer->position() + 5000);
    MPlayer->setPosition(newPosition);
}

void MainWindow::on_horizontalSlider_Audio_File_Duration_valueChanged(int value)
{
    if (ui->horizontalSlider_Audio_File_Duration->isSliderDown()) {
        MPlayer->setPosition(value);
    }
}

void MainWindow::on_horizontalSlider_Audio_Volume_valueChanged(int value)
{
    AudioOutput->setVolume(value / 100.0);
}

void MainWindow::on_positionChanged(qint64 position)
{
    if (!ui->horizontalSlider_Audio_File_Duration->isSliderDown()) {
        ui->horizontalSlider_Audio_File_Duration->setValue(position);
    }

    ui->label_Value_1->setText(formatTime(position));
}

void MainWindow::on_durationChanged(qint64 duration)
{
    ui->horizontalSlider_Audio_File_Duration->setMaximum(duration);
    ui->label_Value_2->setText(formatTime(duration));
}

QString MainWindow::formatTime(qint64 ms)
{
    qint64 seconds = (ms / 1000) % 60;
    qint64 minutes = (ms / 60000) % 60;
    qint64 hours = (ms / 3600000);

    if (hours > 0) {
        return QString("%1:%2:%3")
            .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(seconds, 2, 10, QChar('0'));
    }

    return QString("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'));
}

