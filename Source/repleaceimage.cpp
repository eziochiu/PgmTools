#include "repleaceimage.h"
#include "ui_repleaceimage.h"
#include "ui_pgmtool.h"
#include "pgmtool.h"
#include "pgmtool.h"
#include "FileCache.h"
#include "Tools/configreader.h"
#include <QDebug>

RepleaceImage::RepleaceImage(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RepleaceImage)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
    , promAddr(0)
    , bromAddr(0)
    , aromAddr(0)
{
    ui->setupUi(this);
}

RepleaceImage::~RepleaceImage()
{
    delete ui;
}

// 在对话框显示前调用此方法，显示地址信息
void RepleaceImage::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    
    // 显示其他相关信息
    qDebug() << "替换图片对话框 - PROM:" << QString::number(promAddr, 16).toUpper()
             << "BROM:" << QString::number(bromAddr, 16).toUpper()
             << "AROM:" << QString::number(aromAddr, 16).toUpper();
             
    // 如果有BMP图片路径，显示路径信息
    if (!imgpath1.isEmpty()) {
        setWindowTitle("替换图片 - " + QFileInfo(imgpath1).fileName());
    }
}

void RepleaceImage::UpdateAddress()
{

    // 将地址信息显示在对话框中
    ui->BromEdit->setText(QString::number(bromAddr, 16).toUpper());
    ui->AromEdit->setText(QString::number(aromAddr, 16).toUpper());
}

void RepleaceImage::on_NewBtn_clicked()
{
    // 使用新地址进行图片替换
    repleaceImage();
    accept(); // 关闭对话框
}

void RepleaceImage::repleaceImage()
{
    if (imgpath1.isEmpty()) {
        qDebug() << "没有选择BMP图片";
        return;
    }
    
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    
    // 根据选择决定使用新地址还是旧地址
    QString targetBromAddr = ui->BromEdit->text();
    QString targetAromAddr = ui->AromEdit->text();
    QString targetPromAddr = QString::number(promAddr, 16).toUpper();
    
    qDebug() << "开始替换图片 - 路径:" << imgpath1
             << "目标BROM地址:" << targetBromAddr
             << "目标AROM地址:" << targetAromAddr
             << "目标PROM地址:" << targetPromAddr;
    
    // TODO: 在这里实现图片替换逻辑
    // 3. 写入到ROM中的对应地址
    
    // 显示结果
    // if (success) {
    //     Utils::showMessageBox("成功", "图片替换成功！");
    // } else {
    //     Utils::showMessageBox("错误", "图片替换失败！");
    // }
}

