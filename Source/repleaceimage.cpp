#include "repleaceimage.h"
#include "ui_repleaceimage.h"
#include "ui_pgmtool.h"
#include "pgmtool.h"

RepleaceImage::RepleaceImage(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RepleaceImage)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
{
    ui->setupUi(this);
}

RepleaceImage::~RepleaceImage()
{
    delete ui;
}
