#ifndef ABCXYZINPUTWINDOW_H
#define ABCXYZINPUTWINDOW_H

#include <QWidget>
#include <QStringList>
#include <QTableWidget>

class ABCXYZInputWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ABCXYZInputWindow(QWidget *parent = nullptr);

signals:
    void abcValueChanged(int value);
    void defValueChanged(int valu);//This Should be changed
    void ghiValueChanged(int value);//first add here like this
    void suryaValueChanged(int value);

private:
    QTableWidget* createTable(const QStringList &names, int rowCount);
};

#endif