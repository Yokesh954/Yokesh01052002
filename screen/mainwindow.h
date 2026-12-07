#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include "abcxyzinputwindow.h"
#include <QPoint>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    int currentAbcValue = -1;
    int currentDefValue = -1;
    int currentghiValue = -1;
    int currentSuryaValue = -1;
    bool xyzSelectedLast = false;
    QPoint originalLine14Position;//third add here like

    ABCXYZInputWindow *abcxyzInputWindow;

    // Store original UI styles
    QString originalFrame8Style;
    QString originalFrame2Style;
    QString originalFrame3Style;
    QString originalFrame4Style;
    QString originalLine15Style;
    QString originalFrame6Style;
    QString originalFrame7Style;
    QString originalLine9Style;
    QString originalLine13Style;
    QString originalLabel4Style;
    QString originalLine2Style;
    QString originalLine5Style;
    QString originalLine17Style;
    QString originalLine16Style;//fourth add here like this
    QString originalProgressBarStyle;
    QString originalProgressBar2Style;
    QString originalProgressBar3Style;
    QString originalProgressBar4Style;
    QString originalLine14Style;
    QString originalLine19Style;

    int originalProgressBar5Value;

    bool originalLine2Hidden;
    bool originalLine17Hidden;//fifth add here like this if any line is hidden

    // Reset UI and apply current input conditions
    void updateOutput();
};

#endif