#include "mainwindow.h"
#include "./ui_mainwindow.h"

// ================= CONSTRUCTOR =================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , abcxyzInputWindow(nullptr)
{
    ui->setupUi(this);

    // Save original UI appearance
    originalFrame8Style = ui->frame_8->styleSheet();
    originalFrame2Style = ui->frame_2->styleSheet();
    originalFrame3Style = ui->frame_3->styleSheet();
    originalFrame4Style = ui->frame_4->styleSheet();
    originalLine15Style = ui->line_15->styleSheet();

    originalFrame6Style = ui->frame_6->styleSheet();
    originalFrame7Style = ui->frame_7->styleSheet();
    originalLine9Style = ui->line_9->styleSheet();
    originalLine13Style = ui->line_13->styleSheet();
    originalLabel4Style = ui->label_4->styleSheet();
    originalLine2Style = ui->line_2->styleSheet();
    originalLine5Style = ui->line_5->styleSheet();
    originalLine17Style = ui->line_17->styleSheet();
    originalLine16Style = ui->line_16->styleSheet();

    originalProgressBarStyle = ui->progressBar->styleSheet();
    originalProgressBar2Style = ui->progressBar_2->styleSheet();
    originalProgressBar3Style = ui->progressBar_3->styleSheet();
    originalProgressBar4Style = ui->progressBar_4->styleSheet();
    originalLine14Style = ui->line_14->styleSheet();

    originalProgressBar5Value = ui->progressBar_5->value();

    originalLine2Hidden = ui->line_2->isHidden();
    originalLine17Hidden = ui->line_17->isHidden();

    // Save original line_14 position
    originalLine14Position = ui->line_14->pos();

    // Create ABC and XYZ input window
    abcxyzInputWindow = new ABCXYZInputWindow(this);

    abcxyzInputWindow->resize(600, 500);
    abcxyzInputWindow->move(50, 50);

    // ================= ABC CONNECTIONS =================

    connect(
        abcxyzInputWindow,
        &ABCXYZInputWindow::abcValueChanged,
        this,
        [this](int value)
        {
            xyzSelectedLast = false;
            currentAbcValue = value;
            updateOutput();
        }
        );

    connect(
        abcxyzInputWindow,
        &ABCXYZInputWindow::defValueChanged,
        this,
        [this](int value)
        {
            xyzSelectedLast = false;
            currentDefValue = value;
            updateOutput();
        }
        );

    connect(
        abcxyzInputWindow,
        &ABCXYZInputWindow::ghiValueChanged,
        this,
        [this](int value)
        {
            xyzSelectedLast = false;
            currentghiValue = value;
            updateOutput();
        }
        );

    // ================= XYZ CONNECTION =================

    connect(
        abcxyzInputWindow,
        &ABCXYZInputWindow::suryaValueChanged,
        this,
        [this](int value)
        {
            xyzSelectedLast = true;
            currentSuryaValue = value;
            updateOutput();
        }
        );

    // Apply initial conditions
    updateOutput();

    abcxyzInputWindow->show();
}

// ================= COMMON UPDATE FUNCTION =================

void MainWindow::updateOutput()
{
    // STEP 1: RESTORE ORIGINAL UI

    ui->frame_8->setStyleSheet(originalFrame8Style);
    ui->frame_2->setStyleSheet(originalFrame2Style);
    ui->frame_3->setStyleSheet(originalFrame3Style);
    ui->frame_4->setStyleSheet(originalFrame4Style);

    ui->line_15->setStyleSheet(originalLine15Style);

    ui->frame_6->setStyleSheet(originalFrame6Style);
    ui->frame_7->setStyleSheet(originalFrame7Style);

    ui->line_9->setStyleSheet(originalLine9Style);
    ui->line_13->setStyleSheet(originalLine13Style);

    ui->label_4->setStyleSheet(originalLabel4Style);

    ui->line_2->setStyleSheet(originalLine2Style);
    ui->line_5->setStyleSheet(originalLine5Style);
    ui->line_17->setStyleSheet(originalLine17Style);
    ui->line_16->setStyleSheet(originalLine16Style);

    ui->progressBar->setStyleSheet(originalProgressBarStyle);
    ui->progressBar_2->setStyleSheet(originalProgressBar2Style);
    ui->progressBar_3->setStyleSheet(originalProgressBar3Style);
    ui->progressBar_4->setStyleSheet(originalProgressBar4Style);

    ui->line_14->setStyleSheet(originalLine14Style);

    ui->progressBar_5->setValue(originalProgressBar5Value);

    ui->line_2->setVisible(!originalLine2Hidden);
    ui->line_17->setVisible(!originalLine17Hidden);

    // Restore line_14 to its original position
    ui->line_14->move(originalLine14Position);


    // STEP 2: APPLY ONLY THE MOST RECENTLY SELECTED TABLE

    if (xyzSelectedLast == false)
    {
        // =====================================
        // ABC TABLE CONDITIONS
        // =====================================

        // ABC condition

        if (currentAbcValue == 0)
        {
            ui->frame_8->setStyleSheet(
                "QFrame#frame_8 {"
                "border: 2px solid green;"
                "background-color: transparent;"
                "}"
                );

            ui->line_15->setStyleSheet(
                "background-color: green;"
                );
        }
        else if (currentAbcValue == 1)
        {
            ui->frame_8->setStyleSheet(
                "QFrame#frame_8 {"
                "border: 2px solid red;"
                "background-color: transparent;"
                "}"
                );

            ui->line_15->setStyleSheet(
                "background-color: red;"
                );
        }


        // DEF condition

        if (currentDefValue == 0)
        {
            ui->frame_2->setStyleSheet(
                "background-color: green;"
                );

            ui->frame_3->setStyleSheet(
                "background-color: green;"
                );
        }
        else if (currentDefValue == 1)
        {
            ui->frame_2->setStyleSheet(
                "background-color: red;"
                );

            ui->frame_4->setStyleSheet(
                "background-color: red;"
                );
        }


        // GHI condition

        if (currentghiValue == 0)       // GHI = 00
        {
            ui->frame_6->setStyleSheet(
                "background-color: green;"
                );

            ui->line_9->setStyleSheet(
                "background-color: green;"
                );
        }
        else if (currentghiValue == 1)  // GHI = 01
        {
            ui->frame_7->setStyleSheet(
                "background-color: green;"
                );

            ui->line_13->setStyleSheet(
                "background-color: red;"
                );
        }
        else if (currentghiValue == 2)  // GHI = 10
        {
            ui->label_4->setStyleSheet(
                originalLabel4Style +
                "\nQLabel#label_4 { border-color: green; }"
                );

            ui->line_2->hide();

            ui->line_5->setStyleSheet(
                "background-color: green;"
                );
        }
        else if (currentghiValue == 3)  // GHI = 11
        {
            ui->line_17->hide();

            ui->line_16->setStyleSheet(
                "background-color: green;"
                );
        }

        // Add your other ABC table conditions here
    }

    else
    {
        // =====================================
        // XYZ TABLE CONDITIONS
        // =====================================

        if (currentSuryaValue == 0) // 000
        {
            ui->line_14->setStyleSheet(
                "background-color: green;"
                );
        }
        else if (currentSuryaValue == 1) // 001
        {
            ui->progressBar_5->setValue(50);

            ui->line_14->setStyleSheet(
                "background-color: green;"
                );

            // Calculate the 50% position
            int x = ui->progressBar_5->contentsRect().width() / 2;

            QPoint position = ui->progressBar_5->mapTo(
                ui->line_14->parentWidget(),
                QPoint(x, 0)
                );

            // Centre line_14 at 50%
            ui->line_14->move(
                position.x() - ui->line_14->width() / 2,
                ui->line_14->y()
                );
        }
        else if (currentSuryaValue == 2) // 010
        {
            ui->progressBar_4->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );
        }
        else if (currentSuryaValue == 3) // 011
        {
            ui->progressBar_3->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );
        }
        else if (currentSuryaValue == 4) // 100
        {
            ui->progressBar_2->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );
        }
        else if (currentSuryaValue == 5) // 101
        {
            ui->progressBar->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );
        }
        else if (currentSuryaValue == 6) // 110
        {
            ui->progressBar->setStyleSheet(
                "QProgressBar::chunk { background-color: green; }"
                );

            ui->progressBar_2->setStyleSheet(
                "QProgressBar::chunk { background-color: green; }"
                );

            ui->progressBar_3->setStyleSheet(
                "QProgressBar::chunk { background-color: green; }"
                );

            ui->progressBar_4->setStyleSheet(
                "QProgressBar::chunk { background-color: green; }"
                );
        }
        else if (currentSuryaValue == 7) // 111
        {
            ui->progressBar->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );

            ui->progressBar_2->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );

            ui->progressBar_3->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );

            ui->progressBar_4->setStyleSheet(
                "QProgressBar::chunk { background-color: red; }"
                );
        }

        // Add your other XYZ table conditions here
    }
}

// ================= DESTRUCTOR =================

MainWindow::~MainWindow()
{
    delete ui;
}