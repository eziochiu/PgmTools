#include "repleaceimage.h"
#include "ui_repleaceimage.h"
#include "ui_pgmtool.h"
#include "pgmtool.h"
#include "pgmtool.h"
#include "FileCache.h"
#include "Tools/configreader.h"
#include <QDebug>
#include <vector>
#include "CommonHeader.h"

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
#include "CommonHeader.h"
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
    bool bOld=0;
    //全部留空，就使用旧地址
    if(targetBromAddr.isEmpty()&&targetAromAddr.isEmpty())
        bOld=1;
    //读取bmp图片文件
    FILE*fp_bmp=fopen(imgpath1.toLocal8Bit().constData(),"rb");
    if(nullptr==fp_bmp)
    {
        qDebug("无法打开BMP图片!");
        return;
    }
    fseek(fp_bmp,0,SEEK_END);
    int nlen_bmp=ftell(fp_bmp);
    rewind(fp_bmp);
    UINT8*puc_bmp=new UINT8[nlen_bmp];
    fread(puc_bmp,1,nlen_bmp,fp_bmp);
    fclose(fp_bmp);
    //读取bmp图片的相关数据
    UINT32 uiBW=StringToUintab("0x"+targetBromAddr);
    UINT32 uiAW=StringToUintab("0x"+targetAromAddr);
    //QMessageBox::warning(this, tr("警告"), tr("brom输入的地址太小,请重新输入!%1-%2").arg(uiBW).arg(base_index));
    UINT32 uiPW=promAddr;
    if(1==bOld)
    {
        uiBW=bromAddr;
        uiAW=aromAddr;
    }

    if((uiBW/2)<base_index)
    {
        QMessageBox::warning(this, tr("警告"), tr("brom输入的地址太小,请重新输入!%1-%2").arg(uiBW).arg(base_index));
        delete[] puc_bmp;  // 在提前返回前释放内存
        return;
    }


    UINT8*puc_bmp_flip=new UINT8[nlen_bmp];
    memcpy(puc_bmp_flip,puc_bmp,nlen_bmp);
    UINT32 nW=((*(UINT32*)(puc_bmp+0x12)));
    UINT32 nH=((*(UINT32*)(puc_bmp+0x16)));
    for(int y=0;y<nH;y++)
    {
        for(int x=0;x<nW;x++)
            puc_bmp_flip[(*(UINT32*)(puc_bmp+0x0a))+y*nW+x]=puc_bmp[(*(UINT32*)(puc_bmp+0x0a))+(nH-1-y)*nW+x];
    }

    UINT8 *pucColor=(UINT8*)(puc_bmp_flip+(*(UINT32*)(puc_bmp_flip+0x0a)));

    //获取rom文件的数据 - 使用引用而不是拷贝
    auto& fileCache = Cache::FileCache::GetInstance();
    auto& brom = const_cast<std::vector<uint8_t>&>(fileCache.GetBromHandle());
    auto& arom = const_cast<std::vector<uint8_t>&>(fileCache.GetAromHandle());
    auto& prom = const_cast<std::vector<uint8_t>&>(fileCache.GetPromHandle());
    UINT32 uilenbb=0,uilenaa=0;
    //旧地址
    if(1)
    {
        //brom主干部分
        ConvertSpriteToMask(pucColor,brom.data()+uiBW+4,nW,nH,uilenbb);
        ConvertSpriteToBuffer(pucColor,(unsigned short*)(arom.data()+uiAW),nW,nH,uilenaa);
        //arom地址在brom的(索引?)
        //arom地址在brom的(索引?)头部
        *(UINT32*)(brom.data()+uiBW)=uiAW*2;
        //arom地址在brom的(索引?)尾部
        UINT32 a_end=(uiAW+uilenaa)*2;
        UINT8 uc_a_end[4];
        uc_a_end[1]=(a_end/0x1000000)%0x100;
        uc_a_end[0]=(a_end/0x10000)%0x100;
        uc_a_end[3]=(a_end/0x100)%0x100;
        uc_a_end[2]=(a_end/0x1)%0x100;
        memcpy(brom.data()+uiBW+4+nW*nH/8,uc_a_end,4);
        //prom_index
        UINT8 uc_p_index[10];
        memcpy(uc_p_index,prom.data()+uiPW,10);
        //高度太大时的处理
        nW/=0x10;
        nW*=2;
        if(nH>=0x100)
        {
            nH&=0xff;
            nW+=1;
        }
        UINT32 prom_index=((uiBW/2))-base_index;

        UINT8 uc_data[6];
        uc_data[1]=(prom_index/0x1000000)%0x100;
        uc_data[0]=(prom_index/0x10000)%0x100;
        uc_data[3]=(prom_index/0x100)%0x100;
        uc_data[2]=(prom_index/0x1)%0x100;
        //高
        uc_data[4]=nH;
        uc_data[5]=nW;

        if(uiBW>=0x1000000&&uiBW<0x2000000)
        {
            uc_data[1]|=0x80;

        }
        memcpy(prom.data()+uiPW,uc_data,6);
    }
    //新地址
    else
    {
        ConvertSpriteToMask(pucColor,brom.data()+bromAddr+4,nW,nH,uilenbb);
        ConvertSpriteToBuffer(pucColor,(unsigned short*)(arom.data()+aromAddr),nW,nH,uilenaa);
    }

    FILE* writeP = fopen(game.promPath.toLocal8Bit().constData(), "wb");
    if (NULL == writeP)
    {
        Utils::showMessageBox("错误", "无法写入PROM文件! ");
        delete[] puc_bmp;  // 在提前返回前释放内存
        delete[] puc_bmp_flip;
        return ;
    }
    rewind(writeP);
    fwrite(prom.data(), 1, prom.size(), writeP);
    fclose(writeP);

    FILE* writeB = fopen(game.bromPath.toLocal8Bit().constData(), "wb");
    if (NULL == writeB)
    {
        Utils::showMessageBox("错误", "无法写入BROM文件!");
        delete[] puc_bmp;  // 在提前返回前释放内存
        delete[] puc_bmp_flip;
        return ;
    }
    rewind(writeB);
    fwrite(brom.data(), 1, brom.size(), writeB);
    fclose(writeB);

    FILE* writeA = fopen(game.aromPath.toLocal8Bit().constData(), "wb");
    if (NULL == writeA)
    {
        Utils::showMessageBox("错误", "无法写入AROM文件!");
        delete[] puc_bmp;  // 在提前返回前释放内存
        delete[] puc_bmp_flip;
        return ;
    }
    rewind(writeA);
    fwrite(arom.data(), 1, arom.size(), writeA);
    fclose(writeA);

    delete[]puc_bmp;
    delete[]puc_bmp_flip;
    m_mainWindow->loadGameData(game);
    m_mainWindow->updateImageLookUpWindow(true);
    bool success=1;
    // 显示结果
    if (success) {
        Utils::showMessageBox("成功", "图片替换成功！");
     } else {
        Utils::showMessageBox("错误", "图片替换失败！");
     }
}

