#include "abcxyzinputwindow.h"

#include <QGroupBox>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QScrollArea>
#include <QPushButton>

// ================= CONSTRUCTOR =================

ABCXYZInputWindow::ABCXYZInputWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("ABC and XYZ Input Window");
    setWindowFlags(Qt::Window);
    resize(600, 500);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // ================= SCROLL AREA =================

    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);

    QWidget *container = new QWidget();
    QVBoxLayout *containerLayout = new QVBoxLayout(container);

    // ================= ABC TABLE =================

    QGroupBox *abcGroup = new QGroupBox("ABC");
    QVBoxLayout *abcLayout = new QVBoxLayout(abcGroup);

    QStringList abcNames = {
        "abc",
        "def",
        "ghi",
        "kkk",
        "abcde",
        "fghij"
    };

    QTableWidget *abcTable = createTable(abcNames, 6);

    abcTable->setMinimumHeight(250);
    abcLayout->addWidget(abcTable);
    containerLayout->addWidget(abcGroup);

    // ================= XYZ TABLE =================

    QGroupBox *xyzGroup = new QGroupBox("XYZ");
    QVBoxLayout *xyzLayout = new QVBoxLayout(xyzGroup);

    QStringList xyzNames = {
        "William",
        "Henry",
        "Surya",
        "Naveen",
        "Akash",
        "Bruce",
        "Charles",

    };

    QTableWidget *xyzTable = createTable(xyzNames, 6);

    xyzTable->setMinimumHeight(450);
    xyzLayout->addWidget(xyzTable);
    containerLayout->addWidget(xyzGroup);

    containerLayout->addStretch();

    scrollArea->setWidget(container);
    mainLayout->addWidget(scrollArea);

    // ================= CLOSE BUTTON =================

    QPushButton *closeButton = new QPushButton("Close");
    closeButton->setFixedHeight(30);

    mainLayout->addWidget(closeButton);

    connect(closeButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);

    setLayout(mainLayout);
}

// ================= CREATE TABLE =================

QTableWidget* ABCXYZInputWindow::createTable(
    const QStringList &names,
    int rowCount)
{
    QTableWidget *table = new QTableWidget(rowCount, 3);

    table->setHorizontalHeaderLabels(
        {"S.No", "Name", "Data"}
        );

    table->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    table->verticalHeader()->setVisible(false);

    table->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    table->setSelectionMode(
        QAbstractItemView::NoSelection
        );

    for (int row = 0; row < rowCount; row++)
    {
        // S.No
        QTableWidgetItem *serialItem =
            new QTableWidgetItem(QString::number(row + 1));

        serialItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, serialItem);

        // Name
        QTableWidgetItem *nameItem =
            new QTableWidgetItem(names[row]);

        nameItem->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 1, nameItem);

        // Dropdown
        QComboBox *comboBox = new QComboBox();

        comboBox->setStyleSheet(
            "QComboBox {"
            "background-color: white;"
            "color: black;"
            "border: 1px solid gray;"
            "padding: 3px;"
            "}"
            "QComboBox QAbstractItemView {"
            "background-color: white;"
            "color: black;"
            "selection-background-color: #0078D7;"
            "selection-color: white;"
            "border: 1px solid gray;"
            "}"
            );

        // abc and def: 1-bit
        if (names[row] == "abc" ||
            names[row] == "def")
        {
            comboBox->addItems({"0", "1"});
        }

        // ghi: 2-bit
        else if (names[row] == "ghi")
        {
            comboBox->addItems({
                "00", "01", "10", "11"
            });
        }

        // kkk and fghij: 3-bit
        else if (names[row] == "kkk" ||
                 names[row] == "fghij"||
                 names[row] == "Surya")//change here to modify the dropdown list box
        {
            comboBox->addItems({
                "000", "001", "010", "011",
                "100", "101", "110", "111"
            });
        }

        // abcde: 5-bit
        else if (names[row] == "abcde")
        {
            for (int i = 0; i < 32; i++)
            {
                comboBox->addItem(
                    QString("%1").arg(i, 5, 2, QChar('0'))
                    );
            }
        }

        // XYZ rows: 5-bit
        else
        {
            for (int i = 0; i < 32; i++)
            {
                comboBox->addItem(
                    QString("%1").arg(i, 5, 2, QChar('0'))
                    );
            }
        }
        comboBox->setCurrentIndex(-1);// this line is to start the ui without any selection of flow i.e the original will be displayed

        // ================= ABC CONDITION =================

        if (names[row] == "abc")
        {
            connect(
                comboBox,
                QOverload<int>::of(&QComboBox::currentIndexChanged),
                this,
                [this](int index)
                {
                    emit abcValueChanged(index);
                }
                );
        }
        if (names[row] == "def")
        {
            connect(
                comboBox,
                QOverload<int>::of(&QComboBox::currentIndexChanged),
                this,
                [this](int index)
                {
                    emit defValueChanged(index);
                }
                );
        }
        if (names[row] == "ghi")
        {
            connect(
                comboBox,
                QOverload<int>::of(&QComboBox::currentIndexChanged),
                this,
                [this](int index)
                {
                    emit ghiValueChanged(index);
                }
                );
        }//second add here like this

        if (names[row] == "Surya")
        {
            connect(
                comboBox,
                QOverload<int>::of(&QComboBox::currentIndexChanged),
                this,
                [this](int index)
                {
                    emit suryaValueChanged(index);
                }
                );
        }

        table->setCellWidget(row, 2, comboBox);
    }


    table->resizeRowsToContents();

    return table;
}



        //------------------------