#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <math.h>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 在构造函数中添加样式表
    this->setStyleSheet(
        // 主窗口样式
        "QMainWindow {"
        "    background-color: #2b2b2b;"
        "}"

        // 显示器样式
        "QLineEdit#display {"
        "    background-color: #1a1a1a;"
        "    color: #ffffff;"
        "    border: 2px solid #444444;"
        "    border-radius: 8px;"
        "    padding: 10px;"
        "    font-size: 24px;"
        "    font-weight: bold;"
        "    selection-background-color: #555555;"
        "}"

        // 数字按钮样式
        "QPushButton[class*='btnNum'] {"
        "    background-color: #404040;"
        "    color: #ffffff;"
        "    border: 2px solid #555555;"
        "    border-radius: 6px;"
        "    font-size: 18px;"
        "    font-weight: bold;"
        "    min-width: 60px;"
        "    min-height: 60px;"
        "}"

        "QPushButton[class*='btnNum']:hover {"
        "    background-color: #505050;"
        "    border-color: #666666;"
        "}"

        "QPushButton[class*='btnNum']:pressed {"
        "    background-color: #606060;"
        "}"

        // 运算符按钮样式
        "QPushButton[class*='btnPlus'],"
        "QPushButton[class*='btnMinus'],"
        "QPushButton[class*='btnMultiple'],"
        "QPushButton[class*='btnDivide'] {"
        "    background-color: #ff9500;"
        "    color: #ffffff;"
        "    border: 2px solid #e08500;"
        "    border-radius: 6px;"
        "    font-size: 20px;"
        "    font-weight: bold;"
        "    min-width: 60px;"
        "    min-height: 60px;"
        "}"

        "QPushButton[class*='btnPlus']:hover,"
        "QPushButton[class*='btnMinus']:hover,"
        "QPushButton[class*='btnMultiple']:hover,"
        "QPushButton[class*='btnDivide']:hover {"
        "    background-color: #ffaa33;"
        "}"

        "QPushButton[class*='btnPlus']:pressed,"
        "QPushButton[class*='btnMinus']:pressed,"
        "QPushButton[class*='btnMultiple']:pressed,"
        "QPushButton[class*='btnDivide']:pressed {"
        "    background-color: #e08500;"
        "}"

        // 功能按钮样式 (清除、删除、等号)
        "QPushButton#btnClear, QPushButton#btnDel {"
        "    background-color: #a6a6a6;"
        "    color: #000000;"
        "    border: 2px solid #8a8a8a;"
        "    border-radius: 6px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "    min-width: 60px;"
        "    min-height: 60px;"
        "}"

        "QPushButton#btnEqual {"
        "    background-color: #ff9500;"
        "    color: #ffffff;"
        "    border: 2px solid #e08500;"
        "    border-radius: 6px;"
        "    font-size: 20px;"
        "    font-weight: bold;"
        "    min-width: 60px;"
        "    min-height: 60px;"
        "}"

        // 单操作数按钮样式
        "QPushButton[class*='btnPercentage'],"
        "QPushButton[class*='btnInverse'],"
        "QPushButton[class*='btnSquare'],"
        "QPushButton[class*='btnSqrt'] {"
        "    background-color: #5a5a5a;"
        "    color: #ffffff;"
        "    border: 2px solid #6a6a6a;"
        "    border-radius: 6px;"
        "    font-size: 14px;"
        "    min-width: 60px;"
        "    min-height: 60px;"
        "}"

        // 状态栏样式
        "QStatusBar {"
        "    background-color: #333333;"
        "    color: #cccccc;"
        "    border-top: 1px solid #444444;"
        "}"
        );

    digitBTNs = {{Qt::Key_0 , ui->btnNum0},
               {Qt::Key_1 , ui->btnNum1},
               {Qt::Key_2 , ui->btnNum2},
               {Qt::Key_3 , ui->btnNum3},
               {Qt::Key_4 , ui->btnNum4},
               {Qt::Key_5 , ui->btnNum5},
               {Qt::Key_6 , ui->btnNum6},
               {Qt::Key_7 , ui->btnNum7},
               {Qt::Key_8 , ui->btnNum8},
               {Qt::Key_9 , ui->btnNum9}
    };
    foreach(auto btn, digitBTNs)
        connect(btn, SIGNAL(clicked()),this,SLOT(btnNumClicked()));



    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMultiple,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));

    connect(ui->btnPercentage,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnInverse,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::calculation(bool *ok)
{
    double result = 0;

    // 只有当有两个操作数和一个操作符时才计算
    if(operands.size() >= 2 && opcodes.size() >= 1){
        // 取操作数 - 注意顺序：第二个操作数先出栈
        double operand2 = operands.pop().toDouble();
        double operand1 = operands.pop().toDouble();

        // 取操作符
        QString op = opcodes.pop();

        qDebug() << "Calculating:" << operand1 << op << operand2;

        if(op == "+"){
            result = operand1 + operand2;
        }else if (op == "-") {
            result = operand1 - operand2;
        }else if (op == "×") {
            result = operand1 * operand2;
        }else if (op == "÷") {
            if(operand2 != 0) {
                result = operand1 / operand2;
            } else {
                if(ok) *ok = false;
                return "Error: Division by zero";
            }
        }

        // 将结果压回操作数栈，以便连续计算
        operands.push(QString::number(result));

        ui->statusbar->showMessage(QString("Calculation done: %1 %2 %3 = %4")
                                       .arg(operand1).arg(op).arg(operand2).arg(result));

        return QString::number(result);
    }
    else {
        ui->statusbar->showMessage(QString("Not enough operands/operators: operands=%1, opcodes=%2")
                                       .arg(operands.size()).arg(opcodes.size()));
        return "0";
    }
}

void MainWindow::btnNumClicked()
{
    QString digit = qobject_cast<QPushButton*>(sender())->text();

    // 判断是否需要清空上一次的结果
    // 如果operand为空但display显示的不是0，说明刚刚完成计算
    if (operand.isEmpty() && ui->display->text() != "0" && !ui->display->text().isEmpty()) {
        // 检查是否还有未完成的计算
        if (operands.isEmpty()) {
            // 如果没有未完成的计算，清空所有状态，开始新的计算
            operand.clear();
            operands.clear();
            opcodes.clear();
            ui->display->clear();
        } else {
            // 如果有未完成的计算，只清空operand开始输入新数字
            operand.clear();
        }
    }

    if(digit == "0" && operand == "0")
        digit="";

    if(operand == "0" && digit != "0")
        operand="";

    operand += digit;
    ui->display->setText(operand);
}



void MainWindow::on_btnPeriod_clicked()
{
    if(!operand.contains("."))
        operand += qobject_cast<QPushButton*>(sender())->text();
    ui->display->setText(operand);
}


void MainWindow::on_btnDel_clicked()
{
    operand = operand.left(operand.length()-1);
    ui->display->setText(operand);
}


void MainWindow::on_btnClear_clicked()
{
    operand.clear();
    ui->display->setText(operand);
}


void MainWindow::btnBinaryOperatorClicked()
{
    QString clickedOp = qobject_cast<QPushButton*>(sender())->text();

    // 如果已经有两个操作数和一个操作符，先执行计算（类似等号功能）
    if (operands.size() >= 2 && opcodes.size() >= 1) {
        QString result = calculation();
        ui->display->setText(result);
        // 将计算结果作为新的第一个操作数
        operands.clear();
        opcodes.clear();
        operands.push(result);
    }

    // 如果当前有正在输入的数字，将其作为操作数
    if (!operand.isEmpty()) {
        operands.push(operand);
        operand = "";
    }
    // 如果没有正在输入的数字但display有内容，将display内容作为操作数
    else if (operand.isEmpty() && ui->display->text() != "0" && !ui->display->text().isEmpty()) {
        // 只有当没有操作数时才添加，避免重复添加
        if (operands.isEmpty()) {
            operands.push(ui->display->text());
        }
    }

    // 压入新的操作符
    opcodes.push(clickedOp);

    ui->statusbar->showMessage(QString("Operands: %1, Opcodes: %2").arg(operands.size()).arg(opcodes.size()));
}

void MainWindow::on_btnEqual_clicked()
{
    // 如果已经有两个操作数和一个操作符，执行计算
    if (operands.size() >= 2 && opcodes.size() >= 1) {
        QString result = calculation();
        ui->display->setText(result);

        operands.clear();
        opcodes.clear();
        operand = "";  // 清空operand，确保下次输入数字会重新开始
    }
    // 如果只有一个操作数和一个操作符，且有当前输入的数字
    else if (operands.size() == 1 && opcodes.size() == 1 && !operand.isEmpty()) {
        operands.push(operand);
        operand = "";
        QString result = calculation();
        ui->display->setText(result);
        // 等号的特殊逻辑：清空所有状态
        operands.clear();
        opcodes.clear();
    }
    // 如果没有操作符但有当前输入的数字，直接显示
    else if (opcodes.isEmpty() && !operand.isEmpty()) {
        ui->display->setText(operand);
        operands.clear();
        operand = "";
    }
}

void MainWindow::btnUnaryOperatorClicked()
{
    QString op = qobject_cast<QPushButton*>(sender())->text();
    double result = 0;

    // 获取当前值：优先使用正在输入的操作数，否则使用display显示的值（可能是上一次的计算结果）
    QString currentValue = operand.isEmpty() ? ui->display->text() : operand;

    if(currentValue.isEmpty() || currentValue == "Error") {
        ui->statusbar->showMessage("No valid number to operate on");
        return;
    }

    bool ok;
    result = currentValue.toDouble(&ok);
    if(!ok) {
        ui->display->setText("Error");
        ui->statusbar->showMessage("Invalid number format");
        return;
    }

    // 执行单操作数运算
    if(op == "%") {
        result /= 100.0;
        ui->statusbar->showMessage(QString("Percentage: %1%% = %2").arg(currentValue).arg(result));
    }
    else if(op == "1/x") {
        if(result == 0) {
            ui->display->setText("Error: Division by zero");
            ui->statusbar->showMessage("Cannot calculate reciprocal of zero");
            return;
        }
        result = 1.0 / result;
        ui->statusbar->showMessage(QString("Reciprocal: 1/%1 = %2").arg(currentValue).arg(result));
    }
    else if(op == "x^2") {
        result *= result;
        ui->statusbar->showMessage(QString("Square: %1² = %2").arg(currentValue).arg(result));
    }
    else if(op == "√x") {
        if(result < 0) {
            ui->display->setText("Error: Negative number");
            ui->statusbar->showMessage("Cannot calculate square root of negative number");
            return;
        }
        result = sqrt(result);
        ui->statusbar->showMessage(QString("Square root: √%1 = %2").arg(currentValue).arg(result));
    }

    operand = QString::number(result);
    ui->display->setText(operand);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    // 处理数字键
    foreach (auto btnKey, digitBTNs.keys()) {
        if(event->key()==btnKey)
            digitBTNs[btnKey]->animateClick();
    }

    // 处理其他按键
    switch(event->key()) {
    case Qt::Key_Period:
    case Qt::Key_Comma:
        ui->btnPeriod->animateClick();
        break;
    case Qt::Key_Plus:
        ui->btnPlus->animateClick();
        break;
    case Qt::Key_Minus:
        ui->btnMinus->animateClick();
        break;
    case Qt::Key_Asterisk:
        ui->btnMultiple->animateClick();
        break;
    case Qt::Key_Slash:
        ui->btnDivide->animateClick();
        break;
    case Qt::Key_Equal:
    case Qt::Key_Enter:
    case Qt::Key_Return:
        ui->btnEqual->animateClick();
        break;
    case Qt::Key_Backspace:
        ui->btnDel->animateClick();
        break;
    case Qt::Key_Escape:
        ui->btnClear->animateClick();
        break;
    default:
        QMainWindow::keyPressEvent(event);
        break;
    }
}


