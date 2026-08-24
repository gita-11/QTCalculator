#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    firstNumber = 0;
    secondNumber = 0;
    operation = "";
    newNumber = false;

    // Number buttons
    connect(ui->button0, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button1, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button2, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button3, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button4, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button5, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button6, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button7, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button8, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    connect(ui->button9, &QPushButton::clicked,
            this, &MainWindow::numberClicked);

    // Operator buttons
    connect(ui->buttonPlus, &QPushButton::clicked,
            this, &MainWindow::operatorClicked);

    connect(ui->buttonMinus, &QPushButton::clicked,
            this, &MainWindow::operatorClicked);

    connect(ui->buttonMultiply, &QPushButton::clicked,
            this, &MainWindow::operatorClicked);

    connect(ui->buttonDivide, &QPushButton::clicked,
            this, &MainWindow::operatorClicked);

    // Equal and Clear
    connect(ui->buttonEqual, &QPushButton::clicked,
            this, &MainWindow::equalClicked);

    connect(ui->buttonClear, &QPushButton::clicked,
            this, &MainWindow::clearClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}


// Number button function
void MainWindow::numberClicked()
{
    QPushButton *button =
        qobject_cast<QPushButton *>(sender());

    QString number = button->text();

    if (newNumber)
    {
        ui->display->setText(number);
        newNumber = false;
    }
    else
    {
        ui->display->setText(
            ui->display->text() + number
            );
    }
}

// Operator button function
void MainWindow::operatorClicked()
{
    QPushButton *button =
        qobject_cast<QPushButton *>(sender());

    firstNumber = ui->display->text().toDouble();

    operation = button->text();

    ui->display->setText(
        QString::number(firstNumber) + " " + operation
        );

    newNumber = true;
}


// Equal button function
void MainWindow::equalClicked()
{
    QString text = ui->display->text();

    // Get the second number from display
    if (newNumber == false)
    {
        secondNumber = text.toDouble();
    }
    else
    {
        return;
    }

    double result = 0;

    if (operation == "+")
    {
        result = firstNumber + secondNumber;
    }
    else if (operation == "-")
    {
        result = firstNumber - secondNumber;
    }
    else if (operation == "*")
    {
        result = firstNumber * secondNumber;
    }
    else if (operation == "/")
    {
        if (secondNumber == 0)
        {
            ui->display->setText("Error");
            return;
        }

        result = firstNumber / secondNumber;
    }

    ui->display->setText(QString::number(result));

    firstNumber = result;
    operation = "";
    newNumber = true;
}






// Clear button function
void MainWindow::clearClicked()
{
    ui->display->clear();

    firstNumber = 0;
    operation = "";
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    QString key = event->text();

    // Number keys
    if (key >= "0" && key <= "9")
    {
        if (newNumber)
        {
            ui->display->setText(key);
            newNumber = false;
        }
        else
        {
            ui->display->setText(
                ui->display->text() + key
                );
        }
    }

    // Operator keys
    else if (key == "+" || key == "-" ||
             key == "*" || key == "/")
    {
        firstNumber = ui->display->text().toDouble();

        operation = key;

        ui->display->setText(
            QString::number(firstNumber) + " " + operation
            );

        newNumber = true;
    }

    // Enter or = key
    else if (event->key() == Qt::Key_Return ||
             event->key() == Qt::Key_Enter ||
             key == "=")
    {
        equalClicked();
    }

    // Escape or C
    else if (event->key() == Qt::Key_Escape ||
             key.toUpper() == "C")
    {
        clearClicked();
    }

    // Backspace
    else if (event->key() == Qt::Key_Backspace)
    {
        QString text = ui->display->text();

        text.chop(1);

        ui->display->setText(text);
    }
}