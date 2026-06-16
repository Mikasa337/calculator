#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_7_clicked();
    void onShowText(QString opt);

    void on_pushButton_8_clicked();

    void on_pushButton_9_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_1_clicked();

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_0_clicked();

    void on_pushButton_C_clicked();

    void on_pushButton_div_clicked();

    void on_pushButton_cheng_clicked();

    void on_pushButton_jian_clicked();

    void on_pushButton_jia_clicked();

    void on_pushButton_deng_clicked();

    void on_pushButton_back_clicked();

    void on_pushButton_dian_clicked();

    void on_pushButton_daoshu_clicked();

    void on_pushButton_pingfang_clicked();

    void on_pushButton_kaifang_clicked();

    void on_pushButton_baifen_clicked();

    void on_pushButton_CE_clicked();

    void on_pushButton_zhengfu_clicked();

private:
    void init();
    void initOperate();
    void setResult(QString result);
    void removeZero(QString& s);
    double calculate(double opt1, double opt2);
    int handleExcept();

signals:
    void sigShowText(QString opt);

private:
    Ui::MainWindow *ui;
    QString m_strOperator1;
    QString m_strOperator2;
    QString m_strOperator;
    QString m_strShowText;
};
#endif // MAINWINDOW_H
