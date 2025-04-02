#include "imageadd.h"
#include "ui_imageadd.h"
#include "ui_pgmtool.h"
#include <QFileDialog>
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

    GameDisplay game = m_mainWindow->getCurrentGameDisplay();

    QString suffix1=ui->imageExtEdit->text(),pad1=ui->promLineEdit->text(),\
        bad1=ui->bromLineEdit->text(),aad1=ui->aromLineEdit->text(),\
        basebad1=ui->bromBaseEdit->text(),baseaad1=ui->aromBaseEdit->text(),imgpath1=ui->ImagePathEdit->text();
    INT nCount1=0;

    QDir dir(QFileInfo(imgpath1).dir());
    QStringList filters;
    filters << "*.bmp" << "*.BMP";
    dir.setNameFilters(filters);
    nCount1 = dir.entryList().count();
    qDebug() << "BMP图片数量:" << nCount1;
    
    struct JoinRom_Structure sjs_pgm;
    ui->m_Progress->setValue(0);
    if(KOV1==game.gameType||KOV2==game.gameType||PGM1_OTHER_GAME==game.gameType)
    {
        sjs_pgm=Cache::FileCache::GetInstance().joinImageToRoms(game, m_ImportType, suffix1, pad1, bad1, aad1, basebad1, nCount1, imgpath1, 0, ui->IndexLineEdit->text(), ui->m_Progress);
        lookupAddress = QString("%1,%2").arg(sjs_pgm.sPicInfo.toLocal8Bit().constData()).arg(basebad1);
        Utils::showMessageBox(tr("成功"),tr("加图成功!\r\n图片信息地址为:%1").arg(lookupAddress), QMessageBox::Information);
    }
    else if(PGM2==game.gameType||PGM2_TYPE1==game.gameType||PGM2_TYPE2==game.gameType)
    {
        sjs_pgm=Cache::FileCache::GetInstance().joinImageToPGM2Roms(game,suffix1,pad1,bad1,aad1,basebad1,baseaad1,nCount1,imgpath1,0, ui->m_Progress);
        Utils::showMessageBox(tr("恭喜"),tr("加图成功!"),QMessageBox::Information);
    }
    m_mainWindow->loadGameData(game);
}


void ImageAdd::on_LookBtn_clicked()
{
    m_mainWindow->getUi()->kImageLookEdit->setText(lookupAddress);
    m_mainWindow->ImageListLookAction();
    m_mainWindow->on_pushButton_clicked();
}

