#include "imageadd.h"
#include "ui_imageadd.h"
#include "ui_pgmtool.h"


#include "pgmtool.h"
#include "FileCache.h"
#include "Tools/configreader.h"
#include <QDebug>

ImageAdd::ImageAdd(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ImageAdd)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
{
    ui->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowCloseButtonHint);
    connect(ui->typeButtonGroup, QOverload<int>::of(&QButtonGroup::idClicked), this, &ImageAdd::onTypeButtonClicked);
    ui->typeButtonGroup->addButton(ui->type1Button, 0);
    ui->typeButtonGroup->addButton(ui->type2Button, 1);
    ui->typeButtonGroup->addButton(ui->type3Button, 2);
    setupUI();
}

void ImageAdd::setupUI()
{
    ui->m_Progress->setValue(0);
    m_ImportType = Type1;
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    if (game.gameType == PGM2_TYPE2 || game.gameType == PGM2_TYPE1 || game.gameType == PGM2) {
        ui->aromBaseEdit->setEnabled(true);
        ui->type2Button->setEnabled(false);
        ui->type3Button->setEnabled(false);
        ui->IndexLineEdit->setEnabled(false);
        ui->OpenIndexBtn->setEnabled(false);
        ui->type1Button->setChecked(true);
    } else {
        ui->aromBaseEdit->setEnabled(false);
        ui->type2Button->setEnabled(true);
        ui->type3Button->setEnabled(true);
        ui->IndexLineEdit->setEnabled(true);
        ui->OpenIndexBtn->setEnabled(true);
    }
}

ImageAdd::~ImageAdd()
{
    delete ui;
}

void ImageAdd::onTypeButtonClicked(int id)
{
    m_ImportType = static_cast<ImportType>(id);
    qDebug() << "ImportType value:" << m_ImportType;
}
#include <QFileDialog>
void ImageAdd::on_openImageDirBtn_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(nullptr,tr("请选择ROM文件"),"",tr("所有文件(*.*)"));
    if(!fileName.isEmpty())
    {
        ui->ImagePathEdit->setText(fileName);//显示ROM路径
    }
}

void ImageAdd::on_ImportBtn_clicked()
{
    QString sPath=m_mainWindow->GetAppRootPath();//获取软件目录
    ConfigReader configreader1(sPath+"Config.ini");//主ini
    QString sGameName=configreader1.GetLastSystem();//当前游戏名称
    ConfigReader configreader2(sPath+"Configs/"+sGameName+".ini");//当前ini文件全路径

    GameDisplay gd1;

    QString gameType=configreader2.getGameType();//当前游戏的系统
    GameType type = KOV1;
    if (gameType == "PGMTYPE2")
    {
        type = KOV2;
    }
    else if (gameType == "PGMTYPE3")
    {
        type = PGM2;
    }
    else if (gameType == "PGMTYPE4")
    {
        type = PGM2_TYPE1;
    }
    else if (gameType == "PGMTYPE5")
    {
        type = PGM2_TYPE2;
    }
    gd1.gameType=type;
    gd1.promPath=sPath+"Roms/"+sGameName+"/"+configreader2.getProm();//prom全路径
    gd1.bromPath=sPath+"Roms/"+sGameName+"/"+configreader2.getBrom();//brom全路径
    gd1.aromPath=sPath+"Roms/"+sGameName+"/"+configreader2.getArom();//arom全路径
    QString suffix1=ui->imageExtEdit->text(),pad1=ui->promLineEdit->text(),\
        bad1=ui->bromLineEdit->text(),aad1=ui->aromLineEdit->text(),\
        basebad1=ui->bromBaseEdit->text(),baseaad1=ui->aromBaseEdit->text(),imgpath1=ui->ImagePathEdit->text();
    INT nCount1=(ui->imageNumEdit->text().toUInt(nullptr, 10));
    struct JoinRom_Structure sjs_pgm;
    ui->m_Progress->setValue(0);
    if(KOV1==gd1.gameType||KOV2==gd1.gameType||PGM1_OTHER_GAME==gd1.gameType)
    {
        sjs_pgm=Cache::FileCache::GetInstance().joinImageToRoms(gd1, m_ImportType, suffix1, pad1, bad1, aad1, basebad1, nCount1, imgpath1, 0, ui->IndexLineEdit->text(), ui->m_Progress);
        QMessageBox::information(this,tr("恭喜"),tr("加图成功!\r\n图片信息地址为:")+sjs_pgm.sPicInfo.toLocal8Bit().constData());
    }
    else if(PGM2==gd1.gameType||PGM2_TYPE1==gd1.gameType||PGM2_TYPE2==gd1.gameType)
    {
        sjs_pgm=Cache::FileCache::GetInstance().joinImageToPGM2Roms(gd1,suffix1,pad1,bad1,aad1,basebad1,baseaad1,nCount1,imgpath1,0, ui->m_Progress);
        QMessageBox::information(this,tr("恭喜"),tr("加图成功!"));
    }
}


void ImageAdd::on_LookBtn_clicked()
{

}


void ImageAdd::on_NextBtn_clicked()
{

}

