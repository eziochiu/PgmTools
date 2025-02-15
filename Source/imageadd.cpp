#include "imageadd.h"
#include "ui_imageadd.h"
#include "ui_pgmtool.h"
#include "pgmtool.h"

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
    m_ImportType = Type1;
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    if (game.gameType == PGM2_TYPE2 || game.gameType == PGM2_TYPE1 || game.gameType == PGM2) {
        ui->aromBaseEdit->setEnabled(false);
    } else {
        ui->aromBaseEdit->setEnabled(true);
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

}


void ImageAdd::on_ImportBtn_clicked()
{

}


void ImageAdd::on_LookBtn_clicked()
{

}


void ImageAdd::on_NextBtn_clicked()
{

}

