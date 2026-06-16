#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtMath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(this,SIGNAL(sigShowText(QString)),this,SLOT(onShowText(QString)));
    init();
}

void MainWindow::init()
{
    m_strShowText = "";
    m_strOperator = "";
    m_strOperator1 = "";
    m_strOperator2 = "";

    QFont font = ui->lineEdit_Cal->font(); // 获取当前字体，如果不设置则为默认字体
    font.setPointSize(20); // 设置字体大小为20点
    ui->lineEdit_Cal->setFont(font); // 应用新的字体到lineEdit
    ui->lineEdit_Cal->setText("0");
}

void MainWindow::initOperate()
{
    m_strOperator = "";
    m_strOperator1 = "";
    m_strOperator2 = "";
}

void MainWindow::setResult(QString result)
{
    m_strShowText.clear();
    ui->lineEdit_Cal->setText(result);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_7_clicked()
{
    emit sigShowText("7");
}

void MainWindow::onShowText(QString opt)
{
    if(opt != "")
    {
        if(!m_strOperator.isEmpty())
        {
            removeZero(m_strOperator2);
            m_strOperator2 += opt;
        }
        else
        {
            removeZero(m_strOperator1);
            m_strOperator1 += opt;
        }
    }

    m_strShowText = m_strOperator1 + m_strOperator + m_strOperator2;
    ui->lineEdit_Cal->setText(m_strShowText);
}

void MainWindow::on_pushButton_8_clicked()
{
    emit sigShowText("8");
}

void MainWindow::on_pushButton_9_clicked()
{
    emit sigShowText("9");
}

void MainWindow::on_pushButton_4_clicked()
{
    emit sigShowText("4");
}

void MainWindow::on_pushButton_5_clicked()
{
    emit sigShowText("5");
}

void MainWindow::on_pushButton_6_clicked()
{
    emit sigShowText("6");
}

void MainWindow::on_pushButton_1_clicked()
{
    emit sigShowText("1");
}

void MainWindow::removeZero(QString& s)
{
    if(!s.contains('.') && s.startsWith("0"))
        s.remove(0,1);
}

double MainWindow::calculate(double opt1, double opt2)
{
    double result = 0;
    if(m_strOperator == "+")
    {
        result = opt1 + opt2;
    }
    else if(m_strOperator == "-")
    {
        result = opt1 - opt2;
    }
    else if(m_strOperator == "×")
    {
        result = opt1 * opt2;
    }
    else if(m_strOperator == "÷")
    {
        result = opt1 / opt2;
    }

    return result;
}

int MainWindow::handleExcept()
{
    if(m_strOperator1.isEmpty())
        return 0;
    else
    {
        if(m_strOperator1.length() == 2 && m_strOperator1.contains('.'))
            return 0;
    }

    return 1;
}

void MainWindow::on_pushButton_2_clicked()
{
    emit sigShowText("2");
}

void MainWindow::on_pushButton_3_clicked()
{
    emit sigShowText("3");
}

void MainWindow::on_pushButton_0_clicked()
{
    if(!m_strOperator.isEmpty())
    {
        if(m_strOperator2.length()>0 && !m_strOperator2.startsWith("0"))
        {
            m_strOperator2 += "0";
            emit sigShowText("");
        }
        else
        {
            removeZero(m_strOperator2);
            m_strOperator2 += "0";
        }
    }
    else
    {
        if(m_strOperator1.length()>0 && !m_strOperator1.startsWith("0"))
        {
             m_strOperator1 += "0";
             emit sigShowText("");
        }
        else
        {
            removeZero(m_strOperator1);
            m_strOperator1 += "0";
        }
    }
}

void MainWindow::on_pushButton_C_clicked()
{
    init();
}

void MainWindow::on_pushButton_div_clicked()
{
    if(handleExcept() == 0)
        return;

    m_strOperator.clear();
    m_strOperator = "÷";
    emit sigShowText("");
}

void MainWindow::on_pushButton_cheng_clicked()
{
    if(handleExcept() == 0)
        return;

    m_strOperator.clear();
    m_strOperator = "×";
    emit sigShowText("");
}

void MainWindow::on_pushButton_jian_clicked()
{
    if(handleExcept() == 0)
        return;

    m_strOperator.clear();
    m_strOperator = "-";
    emit sigShowText("");
}

void MainWindow::on_pushButton_jia_clicked()
{
    if(handleExcept() == 0)
        return;

    m_strOperator.clear();
    m_strOperator = "+";
    emit sigShowText("");
}

void MainWindow::on_pushButton_deng_clicked()
{
    if(m_strOperator1.isEmpty())
        return;

    if(!m_strOperator1.isEmpty() && !m_strOperator2.isEmpty())
    {
        double operator1 = m_strOperator1.toDouble();
        double operator2 = m_strOperator2.toDouble();
        double result = calculate(operator1,operator2);

        QString strResult = strResult.number(result);
        setResult(strResult);
        initOperate();
    }
}

void MainWindow::on_pushButton_back_clicked()
{
    if(m_strOperator1.isEmpty() && m_strOperator2.isEmpty())
        return;

    if(!m_strOperator.isEmpty())
    {
        m_strOperator2.remove(m_strOperator2.length()-1,1);
        emit sigShowText("");
    }
    else
    {
        m_strOperator1.remove(m_strOperator1.length()-1,1);
        emit sigShowText("");
    }
}

void MainWindow::on_pushButton_dian_clicked()
{
    if(m_strOperator1.isEmpty())
        return;

    if(!m_strOperator.isEmpty())
    {
        if(m_strOperator2.length()>0 && !m_strOperator2.contains("."))
        {
            m_strOperator2 += ".";
            emit sigShowText("");
        }
    }
    else
    {
        if(m_strOperator1.length()>0 && !m_strOperator1.contains("."))
        {
            m_strOperator1 += ".";
            emit sigShowText("");
        }
    }
}

void MainWindow::on_pushButton_daoshu_clicked()
{
    if(!m_strOperator1.isEmpty() && m_strOperator.isEmpty())
    {
        double opt = m_strOperator1.toDouble();
        double r = 1/opt;
        QString strR = strR.number(r);
        setResult(strR);
        initOperate();
    }
}

void MainWindow::on_pushButton_pingfang_clicked()
{
    if(!m_strOperator1.isEmpty() && m_strOperator.isEmpty())
    {
        double opt = m_strOperator1.toDouble();
        double r = opt * opt;
        QString strR = strR.number(r);
        setResult(strR);
        initOperate();
    }
}

void MainWindow::on_pushButton_kaifang_clicked()
{
    if(!m_strOperator1.isEmpty() && m_strOperator.isEmpty())
    {
        double opt = m_strOperator1.toDouble();
        double r = sqrt(opt);
        QString strR = strR.number(r);
        setResult(strR);
        initOperate();
    }
}

void MainWindow::on_pushButton_baifen_clicked()
{
    if(m_strOperator1.isEmpty())
        return;

    if(m_strOperator.isEmpty())
    {
        setResult("0");
        initOperate();
    }
    else
    {
        if(m_strOperator2.isEmpty())
        {
            double opt1 = m_strOperator1.toDouble();
            double opt2 = opt1/100;
            m_strOperator2 = m_strOperator2.number(opt2);
            emit sigShowText("");
        }
        else
        {
            double opt2 = m_strOperator2.toDouble();
            opt2 /= 100;
            m_strOperator2 = m_strOperator2.number(opt2);
            emit sigShowText("");
        }
    }
}

void MainWindow::on_pushButton_CE_clicked()
{
    if(!m_strOperator1.isEmpty() && m_strOperator.isEmpty())
    {
        m_strOperator1.clear();
        emit sigShowText("0");
    }
    else if(!m_strOperator1.isEmpty() && !m_strOperator.isEmpty())
    {
        m_strOperator2.clear();
        emit sigShowText("0");
    }
}

void MainWindow::on_pushButton_zhengfu_clicked()
{
    if(m_strOperator1.isEmpty())
        return;
    if(!m_strOperator1.isEmpty() && m_strOperator.isEmpty())
    {
        if (m_strOperator1.startsWith('-')) {
                m_strOperator1.remove(0, 1);
            } else {
                m_strOperator1.prepend('-');
            }
        emit sigShowText("");
    }
    else if(!m_strOperator1.isEmpty() && !m_strOperator2.isEmpty())
    {
        if (m_strOperator2.startsWith('-')) {
               m_strOperator2.remove(0, 1);
            } else {
                m_strOperator2.prepend('-');
            }
        emit sigShowText("");
    }
}
