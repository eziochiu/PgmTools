#include "coordinatecalculator.h"
#include "ui_coordinatecalculator.h"
#include "pgmtool.h"
#include "FileCache.h"
#include "ImageWidget.h"
#include <QEvent>

CoordinateCalculator::CoordinateCalculator(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CoordinateCalculator)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
{
    ui->setupUi(this);
    ui->k_coverView->setBorderVisible(true);
    ui->k_coverView->setCrossLineVisible(true);
    ui->showCenterCheck->setChecked(true);
    ui->k_coverView->setGeometry(0, 0, getFatherViewWidth(), getFatherViewHeight());
    ui->k_imageView->setGeometry(0, 0, getFatherViewWidth(), getFatherViewHeight());
    m_coordinateInfos = m_mainWindow->imageCoordinate;
    m_coordinateInfosCopy = m_mainWindow->imageCoordinate;
    updateView(true);
}

CoordinateCalculator::~CoordinateCalculator()
{
    delete ui;
}

int CoordinateCalculator::getFatherViewWidth() {
    return ui->fatherView->width();
}

int CoordinateCalculator::getFatherViewHeight() {
    return ui->fatherView->height();
}

void CoordinateCalculator::OnUpdateView()
{
    updateView(true);
}

void CoordinateCalculator::updateView(bool flush)
{
    if (!flush) return;

    Kov_Img_Packges imagePack = m_mainWindow->imagePack;
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    INT32 index = m_mainWindow->getCurrentSel();
    Kov_Role roleInfo = m_mainWindow->character;

    Kov_OBJs objInfo = m_mainWindow->objs;

    INT32 Base_Index = 0;
    INT32 Arom_Index = 0;
    INT32 ImageCount = 0;
    INT32 imageWidth = 0;
    INT32 imageHeight = 0;
    if (m_mainWindow->isObjLooking)
    {
        if (const auto* kovObj = std::get_if<PGM1_OBJ>(&objInfo)) {
            Base_Index = kovObj->Base_Index;
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt - 1;
        }
        else if (const auto* kovObj = std::get_if<PGM2_OBJ>(&objInfo)) {
            Base_Index = kovObj->pBromIndex;
            Arom_Index = kovObj->pAromIndex;
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt - 1;
        }
    }
    else
    {
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            Base_Index = kovRole->Base_Index;
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt - 1;
        }
        else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
            Base_Index = kovRole->Base_Index;
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt - 1;
        }
        else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            Base_Index = kovRole->pBrom;
            Arom_Index = kovRole->pArom;
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt - 1;
        }
        else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            Base_Index = kovRole->pBrom;
            Arom_Index = kovRole->pArom;
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt - 1;
        }
    }

    m_palArray = m_mainWindow->PalHexArray;

    if (const auto* image = std::get_if<Kov1_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
        imageInfo = Cache::FileCache::GetInstance().GetImage(image->BromPtr, image->width, image->height, game, KOVSWAPNOADDR(Base_Index), game.gameType);
        imageWidth = image->width * 8;
        imageHeight = image->height;
    }
    else if (const auto* image = std::get_if<Kov2_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
        imageInfo = Cache::FileCache::GetInstance().GetImage(image->BromPtr, image->width, image->height, game, KOVSWAPNOADDR(Base_Index), game.gameType);
        imageWidth = image->width * 8;
        imageHeight = image->height;
    }
    else if (const auto* image = std::get_if<PGM2_Image_List>(&(m_mainWindow->getCurrentImageList()))) {
        imageInfo = Cache::FileCache::GetInstance().GetPGM2Image(game, *image, Base_Index, Arom_Index, m_palArray);
        if (game.gameType == PGM2 || game.gameType == PGM2_TYPE2)
        {
            imageWidth = ((image->pic_wh << 0x16) >> 0x1a) << 5;
            imageHeight = (image->pic_wh << 0xd) >> 0x17;
        }
        else {
            imageWidth = ((image->pic_wh << 0x17) >> 0x1a) << 5;
            imageHeight = (image->pic_wh << 0xe) >> 0x17;
        }
    }

    DrawOneImage(imageInfo, m_palArray, ui->k_imageView);
    INT32 current = m_mainWindow->getCurrentSel();
    updateInfo(current);
    showCurrentAddress(current);
}

void CoordinateCalculator::updateInfo(int current)
{
    // 更新ID显示
    ui->k_IDLine->setText(QString("%1").arg(current, 3, 10, QChar('0')));

    // 更新坐标显示
    if (!m_coordinateInfos.empty()) {
        if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
            QString coor = QString("%1,%2").arg(coordinateInfo->x, 4, 16, QChar('0'))
            .arg(coordinateInfo->y, 4, 16, QChar('0'));
            ui->k_CurrenttLine->setText(coor);
        }
    }

    if (!m_coordinateInfosCopy.empty()) {
        if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfosCopy[current])) {
            QString coor = QString("%1,%2").arg(coordinateInfo->x, 4, 16, QChar('0'))
            .arg(coordinateInfo->y, 4, 16, QChar('0'));
            ui->k_DefaultLine->setText(coor);
        }
    }
}

void CoordinateCalculator::showCurrentAddress(int current)
{
    // TODO: 从父窗口获取地址信息
    QString address;
    uint32_t baseAddr = 0;

    if (m_mainWindow->isObjLooking)
    {
        Kov_OBJs objInfo = m_mainWindow->objs;
        if (const auto* pgm1Obj = std::get_if<PGM1_OBJ>(&objInfo))
        {
            baseAddr = pgm1Obj->Origin_Array == 0 ? 0 : KOVSWAP(pgm1Obj->Origin_Array);
        }
        else if (const auto* pgm2Obj = std::get_if<PGM2_OBJ>(&objInfo))
        {
            baseAddr = pgm2Obj->Origin_Array == 0 ? 0 : PGM2ADDRESS(pgm2Obj->Origin_Array);
        }
    }
    else
    {
        Kov_Role roleInfo = m_mainWindow->character;
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo))
        {
            baseAddr = KOVSWAP(kovRole->Origin_Array);
        }
        else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo))
        {
            RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
            baseAddr = role.roleOrgin;
        }
        else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo))
        {
            baseAddr = PGM2ADDRESS(kovRole->pImageAxisTbl);
        }
        else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo))
        {
            baseAddr = PGM2ADDRESS(kovRole->Origin_Array);
        }
    }

    uint32_t finalAddr = baseAddr + current * (baseAddr == 0 ? 0 : 4);
    address = QString("%1").arg(finalAddr, 0, 16).toUpper();

    ui->k_AddressLine->setText(address);
}

bool CoordinateCalculator::pointInRect(const QPoint& point, const QRect& rect)
{
    return rect.contains(point);
}

bool CoordinateCalculator::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->k_imageView) {
        switch (event->type()) {
        case QEvent::MouseButtonPress: {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_isDragging = true;
                m_lastMousePos = mouseEvent->pos();
                int current = m_mainWindow->getCurrentSel();
                if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
                    m_lastXFix = coordinateInfo->x;
                    m_lastYFix = coordinateInfo->y;
                }
            }
            break;
        }
        case QEvent::MouseMove: {
            if (m_isDragging) {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                int current = m_mainWindow->getCurrentSel();
                if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
                    coordinateInfo->x = m_lastXFix + (m_lastMousePos.x() - mouseEvent->pos().x());
                    coordinateInfo->y = m_lastYFix + (m_lastMousePos.y() - mouseEvent->pos().y());
                    updateView(true);
                }
            }
            break;
        }
        case QEvent::MouseButtonRelease: {
            if (event->type() == QEvent::MouseButtonRelease) {
                m_isDragging = false;
            }
            break;
        }
        default:
            break;
        }
    }
    return QDialog::eventFilter(watched, event);
}

void CoordinateCalculator::keyPressEvent(QKeyEvent *event)
{
    int current = m_mainWindow->getCurrentSel();
    if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
        switch (event->key()) {
        case Qt::Key_Left:
            coordinateInfo->x += 1;
            break;
        case Qt::Key_Right:
            coordinateInfo->x -= 1;
            break;
        case Qt::Key_Up:
            coordinateInfo->y += 1;
            break;
        case Qt::Key_Down:
            coordinateInfo->y -= 1;
            break;
        default:
            QDialog::keyPressEvent(event);
            return;
        }
        updateView(true);
    }
}

void CoordinateCalculator::resizeEvent(QResizeEvent* event) {
    ui->k_coverView->setGeometry(0, 0, getFatherViewWidth(), getFatherViewHeight());
    ui->k_imageView->setGeometry(0, 0, getFatherViewWidth(), getFatherViewHeight());
}

void CoordinateCalculator::closeEvent(QCloseEvent *event)
{
    if (QMessageBox::question(this, "确认", "未保存的数据将会丢失,确定要关闭窗口吗？", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        event->accept();
        QDialog::closeEvent(event);
    } else {
        event->ignore();
    }
}

void CoordinateCalculator::DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, ImageWidget* widget) {
    if (!widget) return;

    // 设置调色板
    QVector<QRgb> colorTable = RGB555ToQRgb(palArray);
    colorTable[colorTable.size()-1] = Cache::FileCache::GetInstance().defaultBackgroundColor;

    int current = m_mainWindow->getCurrentSel();
    if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
        widget->setOffset(coordinateInfo->x, coordinateInfo->y);
    }

    // 设置原始图像的调色板
    QImage image = imageInfo.hg_ImageInfo;
    image.setColorTable(colorTable);

    // 计算目标尺寸
    int targetWidth = imageInfo.width;
    int targetHeight = imageInfo.height;

    qDebug() << "Original size:" << imageInfo.width << "x" << imageInfo.height;
    qDebug() << "Target size:" << targetWidth << "x" << targetHeight;

    // 创建最终的pixmap
    QPixmap finalPixmap = QPixmap::fromImage(image);

    // 更新控件
    widget->setImage(finalPixmap);
}

void CoordinateCalculator::on_recoverBtn_pressed()
{

}

void CoordinateCalculator::on_recoverAllBtn_pressed()
{

}

void CoordinateCalculator::on_outputBtn_pressed()
{

}


void CoordinateCalculator::on_showCenterCheck_stateChanged(int state)
{

}

