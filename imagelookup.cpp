#include "imagelookup.h"
#include "ui_imagelookup.h"
#include "ui_pgmtool.h"
#include <QDebug>
#include "FileCache.h"
#include "pgmtool.h"
#include <QPainter>
#include "ImageWidget.h"
#include "CommonHeader.h"
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>

#pragma execution_character_set("utf-8")

ImageLookup::ImageLookup(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ImageLookup)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
{
    ui->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    setupKeyboardEvents();
    connect(ui->scaleButtonGroup, QOverload<int>::of(&QButtonGroup::idClicked), this, &ImageLookup::onScaleButtonClicked);
    connect(ui->kCommbonCheck, SIGNAL(clicked(bool)),this, SLOT(onCheckBoxClicked(bool)));
    connect(ui->kPreWeBtn, SIGNAL(clicked(bool)),this, SLOT(on_kPreWeBtn_clicked(bool)));
    connect(ui->kNextWeBtn, SIGNAL(clicked(bool)),this, SLOT(on_kNextWeBtn_clicked(bool)));
    connect(ui->kWeapon1Btn, SIGNAL(clicked(bool)),this, SLOT(on_kWeapon1Btn_clicked(bool)));
    connect(ui->kWeapon2Btn, SIGNAL(clicked(bool)),this, SLOT(on_kWeapon2Btn_clicked(bool)));
    connect(this, &ImageLookup::weaponVisibilityChanged,this, &ImageLookup::updateWeaponVisibility);
    ui->scaleButtonGroup->addButton(ui->k1XButton, 0);
    ui->scaleButtonGroup->addButton(ui->k2XButton, 1);
    ui->scaleButtonGroup->addButton(ui->k3XButton, 2);
    ui->scaleButtonGroup->addButton(ui->k4XButton, 3);
    updateData(true);
}

bool ImageLookup::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        if (keyEvent->key() == Qt::Key_Escape) {
            return true;  // 拦截ESC键
        }
        switch (keyEvent->key()) {
        case Qt::Key_Up:
            handleKeyUp();
            return true;
        case Qt::Key_Down:
            handleKeyDown();
            return true;
        case Qt::Key_Left:
            handleKeyLeft();
            return true;
        case Qt::Key_Right:
            handleKeyRight();
            return true;
        case Qt::Key_PageUp:
            handleKeyPageUp();
            return true;
        case Qt::Key_PageDown:
            handleKeyPageDown();
            return true;
        default:
            break;
        }
    }

    // 未处理的事件交给父类处理
    return QDialog::eventFilter(obj, event);
}

void ImageLookup::handleKeyUp()
{
    qDebug() << "Up key pressed";
    moveTableSelection(-1);  // 向上移动1行
}

void ImageLookup::handleKeyDown()
{
    qDebug() << "Down key pressed";
    moveTableSelection(1);   // 向下移动1行
}

void ImageLookup::handleKeyLeft()
{
    qDebug() << "Left key pressed";
    moveTableSelection(-10);  // 向上移动10行
}

void ImageLookup::handleKeyRight()
{
    qDebug() << "Right key pressed";
    moveTableSelection(10);  // 向下移动10行
}

void ImageLookup::handleKeyPageUp()
{
    qDebug() << "PageUp key pressed";
    m_mainWindow->getUi()->kPicListControl->selectRow(0);
    // 确保新选中的单元格可见
    ensureItemVisible();

    updateData(true);
}

void ImageLookup::handleKeyPageDown()
{
    qDebug() << "PageDown key pressed";
    INT32 row = m_mainWindow->getUi()->kPicListControl->rowCount();
    m_mainWindow->getUi()->kPicListControl->selectRow(row-1);
    // 确保新选中的单元格可见
    ensureItemVisible();

    updateData(true);
}

void ImageLookup::moveTableSelection(int rowDelta)
{
    // 获取当前选中的单元格
    int currentRow = m_mainWindow->getUi()->kPicListControl->currentRow();

    // 计算新的位置
    int newRow = currentRow + rowDelta;

    // 确保新位置在有效范围内
    newRow = qMax(0, qMin(newRow, m_mainWindow->getUi()->kPicListControl->rowCount() - 1));

    // 设置新的当前单元格
    m_mainWindow->getUi()->kPicListControl->selectRow(newRow);

    // 确保新选中的单元格可见
    ensureItemVisible();

    updateData(true);
}

void ImageLookup::ensureItemVisible()
{
    // 获取当前选中的单元格
    QTableWidgetItem* currentItem = m_mainWindow->getUi()->kPicListControl->currentItem();
    if (currentItem) {
        // 滚动到当前项
        m_mainWindow->getUi()->kPicListControl->scrollToItem(currentItem, QAbstractItemView::PositionAtCenter);
    }
}

#pragma mark slot

void ImageLookup::setupKeyboardEvents()
{
    // 将对话框设置为可以接收键盘事件
    this->setFocusPolicy(Qt::StrongFocus);
    installEventFilter(this);
}

void ImageLookup::onScaleButtonClicked(int id)
{
    m_ScaleType = static_cast<ScaleType>(id);
    updateData(true);
}

ImageLookup::~ImageLookup()
{
    delete ui;
}

void ImageLookup::updateData(bool flush)
{
    ui->m_Progress->setValue(0);
    ui->kPreWeBtn->setEnabled(false);
    // 获取所有需要的数据
    Kov_Img_Packges imagePack = m_mainWindow->imagePack;
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    INT32 index = m_mainWindow->getCurrentSel();
    Kov_Role roleInfo = m_mainWindow->character;
    std::vector<uint16_t> palArray = m_mainWindow->PalHexArray;

    INT32 Base_Index = 0;
    INT32 Arom_Index = 0;
    INT32 ImageCount = 0;
    QString name;

    // 处理角色信息
    if (!m_mainWindow->isObjLooking) {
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
        name = role.charName;
    } else {
        Kov_OBJs objInfo = m_mainWindow->objs;
        name = "OBJ";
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

    //更新控件状态
    updateUIComponents(roleInfo, m_mainWindow->isObjLooking);
    getPreWeBtnAndNextBtnStatus();

    // 使用 QtConcurrent 进行异步加载
    auto future = QtConcurrent::run([=]() -> std::tuple<BMPImageInfo, BMPImageInfo, BMPImageInfo, int, int> {
        BMPImageInfo imageInfo;
        int imageWidth = 0, imageHeight = 0;

        if (const auto* image = std::get_if<Kov1_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
            imageInfo = Cache::FileCache::GetInstance().GetImage(
                image->BromPtr, image->width, image->height,
                game, KOVSWAPNOADDR(Base_Index), game.gameType);
            imageWidth = image->width * 8;
            imageHeight = image->height;
        }
        else if (const auto* image = std::get_if<Kov2_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
            imageInfo = Cache::FileCache::GetInstance().GetImage(
                image->BromPtr, image->width, image->height,
                game, KOVSWAPNOADDR(Base_Index), game.gameType);
            imageWidth = image->width * 8;
            imageHeight = image->height;
        }
        else if (const auto* image = std::get_if<PGM2_Image_List>(&(m_mainWindow->getCurrentImageList()))) {
            imageInfo = Cache::FileCache::GetInstance().GetPGM2Image(game, *image, Base_Index, Arom_Index, palArray);
            if (game.gameType == PGM2 || game.gameType == PGM2_TYPE2) {
                imageWidth = ((image->pic_wh << 0x16) >> 0x1a) << 5;
                imageHeight = (image->pic_wh << 0xd) >> 0x17;
            }
            else {
                imageWidth = ((image->pic_wh << 0x17) >> 0x1a) << 5;
                imageHeight = (image->pic_wh << 0xe) >> 0x17;
            }
        }

        BMPImageInfo weaponImageInfo = getWeaponImageInfo(game, roleInfo, index, palArray, false);
        BMPImageInfo weapon2ImageInfo = getWeaponImageInfo(game, roleInfo, index, palArray, true);

        updateUIComponents(m_mainWindow->character, m_mainWindow->isObjLooking);

        return std::make_tuple(imageInfo, weaponImageInfo, weapon2ImageInfo,imageWidth,imageHeight);
    });

    // 创建一个 QFutureWatcher 来监视加载进度
    QFutureWatcher<std::tuple<BMPImageInfo, BMPImageInfo, BMPImageInfo, int, int>>* watcher = new QFutureWatcher<std::tuple<BMPImageInfo, BMPImageInfo, BMPImageInfo, int, int>>(this);

    // 连接完成信号
    connect(watcher, &QFutureWatcher<std::tuple<BMPImageInfo, BMPImageInfo, BMPImageInfo, int, int>>::finished,
            this, [=]() {
                auto result = watcher->result();
                BMPImageInfo imageInfo = std::get<0>(result);
                BMPImageInfo weaponInfo = std::get<1>(result);
                BMPImageInfo weaponInfo2 = std::get<2>(result);
                int imageWidth = std::get<3>(result);
                int imageHeight = std::get<4>(result);

                // 更新UI
                QString tips = QString("%1 [%2/%3] | %4 x %5")
                                   .arg(name)
                                   .arg(index)
                                   .arg(ImageCount)
                                   .arg(imageWidth)
                                   .arg(imageHeight);
                ui->kTipsStatic->setText(tips);

                if (ui->kCommbonCheck->isChecked()) {
                    DrawUniteImage(imageInfo, weaponInfo, weaponInfo2, palArray, ui->charWidget, m_mainWindow->getCurrentSel(), false, QString(""), game.gameType);
                } else {
                    // 绘制图像
                    DrawOneImage(imageInfo, palArray, ui->charWidget, true, game.gameType);
                }

                //绘制武器
                DrawOneImage(weaponInfo, palArray, ui->WEAPON, hasWeapon, game.gameType);
                DrawOneImage(weaponInfo2, palArray, ui->WEAPON2, hasWeapon2, game.gameType);

                // 清理 watcher
                watcher->deleteLater();
            });

    // 启动异步操作
    watcher->setFuture(future);
}

void ImageLookup::DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, ImageWidget* widget, bool hasWeapon, GameType gametype)
{
    if (!widget || !hasWeapon) return;

    // 设置调色板
    QVector<QRgb> colorTable = RGB555ToQRgb(palArray);

    INT colorIndex = 0;
    if (gametype == GameType::KOV1 || gametype == GameType::KOV2)
        colorIndex = 255;

    colorTable[colorIndex] = Cache::FileCache::GetInstance().defaultBackgroundColor;

    // 设置原始图像的调色板
    QImage image = imageInfo.hg_ImageInfo;
    image.setColorTable(colorTable);

    // 计算缩放
    int zoom = 4;
    switch (m_ScaleType) {
    case X1: zoom = 1; break;
    case X2: zoom = 2; break;
    case X3: zoom = 3; break;
    case X4: zoom = 4; break;
    default: zoom = 1; break;
    }

    // 计算目标尺寸
    int targetWidth = imageInfo.width * zoom;
    int targetHeight = imageInfo.height * zoom;

    qDebug() << "Original size:" << imageInfo.width << "x" << imageInfo.height;
    qDebug() << "Target size:" << targetWidth << "x" << targetHeight;
    qDebug() << "Zoom factor:" << zoom;

    // 创建目标图像
    QImage scaledImage;
    if (zoom > 1) {
        // 使用最近邻插值进行整数倍缩放
        scaledImage = image.scaled(targetWidth, targetHeight, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    } else {
        scaledImage = image;
    }

    // 创建最终的pixmap
    QPixmap finalPixmap = QPixmap::fromImage(scaledImage);

    // 更新控件
    widget->setImage(finalPixmap);
}

void ImageLookup::updateWeaponVisibility(bool visible) {
    if (ui->kWeaponStatic2) {
        ui->kWeaponStatic2->setHidden(visible);
    }
}

BMPImageInfo ImageLookup::getWeaponImageInfo(const GameDisplay& game, const Kov_Role& roleInfo, INT32 index, std::vector<uint16_t> pal, BOOL isWeapon2) {
    BMPImageInfo weaponImageInfo = {};
    if (!hasWeapon) {
        hasWeapon2 = false;
        emit weaponVisibilityChanged(false);
        return weaponImageInfo;
    }
    if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
        if (isWeapon2) return weaponImageInfo;
        int address = KOVSWAP(ReadAddressFromBinFile(game.promPath, KOVSWAP(kovRole->Weapon_Pic_Array) + currentWeaponIndex * 4, false));

        Kov1_ImgPack WeaponImagePack;
        ReadDataAsStruct(game.promPath, address, WeaponImagePack);
        Kov1_ImgList WeaponImage;
        INT32 picAddr = KOVSWAP(WeaponImagePack.ImgListPtr);
        ReadDataAsStruct(game.promPath, picAddr + (10 * index), WeaponImage);

        weaponImageInfo = Cache::FileCache::GetInstance().GetImage(WeaponImage.BromPtr, WeaponImage.width, WeaponImage.height, game, KOVSWAPNOADDR(kovRole->Base_Index), game.gameType);
    }
    else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
        if (isWeapon2) return weaponImageInfo;
        int address = KOVSWAP(ReadAddressFromBinFile(game.promPath, KOVSWAP(kovRole->Weapon_Pic_Array) + currentWeaponIndex * 4, false));

        Kov1_ImgPack WeaponImagePack;
        ReadDataAsStruct(game.promPath, address, WeaponImagePack);
        Kov2_ImgList WeaponImage;
        INT32 picAddr = KOVSWAP(WeaponImagePack.ImgListPtr);
        ReadDataAsStruct(game.promPath, picAddr + (8 * index), WeaponImage);

        weaponImageInfo = Cache::FileCache::GetInstance().GetImage(WeaponImage.BromPtr, WeaponImage.width, WeaponImage.height, game, KOVSWAPNOADDR(kovRole->Base_Index), game.gameType);
    }
    else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
        if (isWeapon2) return weaponImageInfo;
        int address = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, PGM2ADDRESS(kovRole->Weapon_Pic_Array) + currentWeaponIndex * 4, false));

        PGM2_ImgPack WeaponImagePack;
        ReadDataAsStruct(game.promPath, address, WeaponImagePack);
        PGM2_Image_List WeaponImage;
        INT32 picAddr = PGM2ADDRESS(WeaponImagePack.ImgListPtr);
        ReadDataAsStruct(game.promPath, picAddr + (20 * index), WeaponImage);

        weaponImageInfo = Cache::FileCache::GetInstance().GetPGM2Image(game, WeaponImage, kovRole->pBrom, kovRole->pArom, pal);
    }
    else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
        INT32 AddreddIndex = 0;
        if (isWeapon2)
            AddreddIndex += 4;

        if (kovRole->pWeaponImageTbl == 0 && isWeapon2)
        {
            hasWeapon2 = false;
            emit weaponVisibilityChanged(hasWeapon2 ? true : false);
            return weaponImageInfo;
        }

        INT32 tempAddr = (kovRole->pWeaponImageTbl != 0) ? PGM2ADDRESS(kovRole->pWeaponImageTbl) + kovRole->OrgWeaponId * 8 + currentWeaponIndex * 8 + AddreddIndex : PGM2ADDRESS(kovRole->Off_74);

        int address = (ReadAddressFromBinFile(game.promPath, tempAddr, false));
        if (address == 0 && isWeapon2)
        {
            hasWeapon2 = false;
            emit weaponVisibilityChanged(hasWeapon2 ? true : false);
            return weaponImageInfo;
        }
        PGM2_ImgPack WeaponImagePack;
        ReadDataAsStruct(game.promPath, PGM2ADDRESS(address), WeaponImagePack);
        PGM2_Image_List WeaponImage;
        INT32 picAddr = PGM2ADDRESS(WeaponImagePack.ImgListPtr);
        ReadDataAsStruct(game.promPath, picAddr + (20 * index), WeaponImage);
        weaponImageInfo = Cache::FileCache::GetInstance().GetPGM2Image(game, WeaponImage, kovRole->pBrom, kovRole->pArom, pal);

        if (isWeapon2) {
            hasWeapon2 = (address != 0);
        }
    }
    return weaponImageInfo;
}

void ImageLookup::updateUIComponents(Kov_Role& roleInfo, BOOL isObjMode)
{
    auto updateUIComponents = [&](BOOL hasWeapon1, BOOL hasWeapon2) {
        ui->kWeaponStatic->setHidden(hasWeapon1 ? true : false);
        ui->kWeaponStatic2->setHidden(hasWeapon2 ? true : false);
        ui->kWeapon1Btn->setEnabled(hasWeapon1 ? true : false);
        ui->kWeapon2Btn->setEnabled(hasWeapon1 ? true : false);
        ui->kCommbonCheck->setEnabled(hasWeapon1 ? true : false);
        if (!hasWeapon1) {
            ui->kCommbonCheck->setChecked(false);
        }
    };

    if (!isObjMode)
    {
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            hasWeapon = (kovRole->Weapon_Pic_Array == 0 ? false : true);
        }
        else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
            hasWeapon = (kovRole->Weapon_Pic_Array == 0 ? false : true);
        }
        else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            hasWeapon = (kovRole->Weapon_Pic_Array == 0 ? false : true);
        }
        else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            if (kovRole->pWeaponImageTbl == 0)
            {
                hasWeapon = (kovRole->Off_74 == 0 ? false : true);
            }
            else {
                hasWeapon = true;
            }
        }
    }
    else {
        hasWeapon = false;
        hasWeapon2 = true;
    }
    updateUIComponents(hasWeapon, hasWeapon2);
}

void ImageLookup::getPreWeBtnAndNextBtnStatus()
{
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    if (hasWeapon && role.WpCount != 1)
    {
        if (currentWeaponIndex == 0)
        {
            ui->kPreWeBtn->setEnabled(false);
            ui->kNextWeBtn->setEnabled(true);
        }
        else if (currentWeaponIndex > 0 && currentWeaponIndex < (role.WpCount - 1))
        {
            ui->kPreWeBtn->setEnabled(true);
            ui->kNextWeBtn->setEnabled(true);
        }
        else if (currentWeaponIndex == (role.WpCount - 1))
        {
            ui->kPreWeBtn->setEnabled(true);
            ui->kNextWeBtn->setEnabled(false);
        }
    }
    else
    {
        ui->kPreWeBtn->setEnabled(false);
        ui->kNextWeBtn->setEnabled(false);


        ui->kWeapon1Btn->setEnabled(false);
        ui->kWeapon2Btn->setEnabled(false);
    }
}

void ImageLookup::DrawUniteImage(BMPImageInfo& imageInfo, std::optional<BMPImageInfo> wpInfo1, std::optional<BMPImageInfo> wpInfo2, const std::vector<uint16_t>& palArray, ImageWidget *dlgItemId, INT32 currentIndex, bool outPut, QString filePath, GameType gametype) {

    BYTE* roleRawBitmap = (UINT8*)imageInfo.hg_ImageInfo.bits();
    BYTE* weaponRawBitmap = (UINT8*)wpInfo1->hg_ImageInfo.bits();
    BYTE* weaponRawBitmap2 = (UINT8*)wpInfo2->hg_ImageInfo.bits();

    INT16 weapon_X = 0;
    INT16 weapon_Y = 0;
    INT16 weapon_X2 = 0;
    INT16 weapon_Y2 = 0;
    INT32 blankPal = 255;
    int left_max = 0, right_max = 0, top_max = 0, bottom_max = 0;	//输出图片的4个边距
    BOOL showWeapon1 = false;
    if (hasWeapon)
    {
        int left_pad = 0, right_pad = 0, top_pad = 0, bottom_pad = 0;
        if (const auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&imageCoordinate[currentIndex])) {
            GameDisplay game = m_mainWindow->getCurrentGameDisplay();
            if (game.gameType == KOV1)
            {
                weapon_X = UINT16_TO_INT16(coordinateInfo->x);
                weapon_Y = (UINT16_TO_INT16(coordinateInfo->y) >> 1);
                showWeapon1 = (((coordinateInfo->y) & 0x1) == 0x0);
            }
            else
            {
                blankPal = 0;
                weapon_X = UINT16_TO_INT16(coordinateInfo->x);
                if (coordinateInfo->y >> 8 == 0x7F)
                {
                    weapon_Y = UINT16_TO_INT16(coordinateInfo->y | 0x8000);
                }
                else
                {
                    weapon_Y = UINT16_TO_INT16(coordinateInfo->y);
                }
                showWeapon1 = (coordinateInfo->y & 0x8000) == 0x0;
            }
        }
        else if (const auto* coordinateInfo = std::get_if<KOV2CoordinateInfo>(&imageCoordinate[currentIndex])) {

            weapon_X = UINT16_TO_INT16(coordinateInfo->x);
            weapon_Y = UINT16_TO_INT16(coordinateInfo->y);

            showWeapon1 = (((coordinateInfo->flag) & 0x1) == 0x0);

        }
        else if (const auto* coordinateInfo = std::get_if<PGM2CoordinateInfo>(&imageCoordinate[currentIndex])) {
            blankPal = 0;
            std::vector<Kov_Coordinate> coordinateInfos = m_mainWindow->imageCoordinate;
            const auto* imageCoordinateInfo = std::get_if<KOV1CoordinateInfo>(&coordinateInfos[currentIndex]);
            weapon_X = UINT16_TO_INT16(imageCoordinateInfo->x) - UINT16_TO_INT16(coordinateInfo->x);
            weapon_Y = UINT16_TO_INT16(imageCoordinateInfo->y) - UINT16_TO_INT16(coordinateInfo->y);
            showWeapon1 = (((coordinateInfo->flag) & 0x1) == 0x0);

        }
        if (showWeapon1)
        {
            left_pad = weapon_X >= 0 ? 0 : -weapon_X;
            top_pad = weapon_Y >= 0 ? 0 : -weapon_Y;

            right_pad = wpInfo1->width + weapon_X - imageInfo.width;
            bottom_pad = wpInfo1->height + weapon_Y - imageInfo.height;
            right_pad = right_pad >= 0 ? right_pad : 0;
            bottom_pad = bottom_pad >= 0 ? bottom_pad : 0;

            left_max = qMax(left_max, left_pad);
            right_max = qMax(right_max, right_pad);
            top_max = qMax(top_max, top_pad);
            bottom_max = qMax(bottom_max, bottom_pad);
        }
    }
    BOOL showWeapon2 = false;
    if (hasWeapon2)
    {
        int left_pad = 0, right_pad = 0, top_pad = 0, bottom_pad = 0;
        if (const auto* coordinateInfo = std::get_if<PGM2CoordinateInfo>(&imageCoordinate2[currentIndex])) {
            blankPal = 0;
            std::vector<Kov_Coordinate> coordinateInfos = m_mainWindow->imageCoordinate;
            const auto* imageCoordinateInfo = std::get_if<KOV1CoordinateInfo>(&coordinateInfos[currentIndex]);
            weapon_X2 = UINT16_TO_INT16(imageCoordinateInfo->x) - UINT16_TO_INT16(coordinateInfo->x);
            weapon_Y2 = UINT16_TO_INT16(imageCoordinateInfo->y) - UINT16_TO_INT16(coordinateInfo->y);
            showWeapon2 = (((coordinateInfo->flag) & 0x1) == 0x0);
            if (showWeapon2)
            {
                left_pad = weapon_X2 >= 0 ? 0 : -weapon_X2;
                top_pad = weapon_Y2 >= 0 ? 0 : -weapon_Y2;

                right_pad = wpInfo2->width + weapon_X2 - imageInfo.width;
                bottom_pad = wpInfo2->height + weapon_Y2 - imageInfo.height;
                right_pad = right_pad >= 0 ? right_pad : 0;
                bottom_pad = bottom_pad >= 0 ? bottom_pad : 0;

                left_max = qMax(left_max, left_pad);
                right_max = qMax(right_max, right_pad);
                top_max = qMax(top_max, top_pad);
                bottom_max = qMax(bottom_max, bottom_pad);
            }
        }
    }

    // 扩充后的尺寸
    int new_width = imageInfo.width + left_max + right_max;
    int new_height = imageInfo.height + top_max + bottom_max;

    int align_fix = new_width % 16 ? 16 - new_width % 16 : 0;
    right_max += align_fix;
    new_width += align_fix;

    // 创建新的图像数据
    std::vector<uchar> newPixel = ExpandBitmap(roleRawBitmap, new_width, new_height, imageInfo.width, imageInfo.height, top_max, bottom_max, left_max, right_max, blankPal);

    if (showWeapon1) {
        newPixel = MergeBitmaps(newPixel.data(), new_width, new_height, weaponRawBitmap, weapon_X + left_max, weapon_Y + top_max, wpInfo1->width, wpInfo1->height, blankPal);
    }

    if (showWeapon2) {
        newPixel = MergeBitmaps(newPixel.data(), new_width, new_height, weaponRawBitmap2, weapon_X2 + left_max, weapon_Y2 + top_max, wpInfo2->width, wpInfo2->height, blankPal);
    }

    // 创建QImage并设置调色板
    QImage image = Create8BitBitmapInfo(palArray, new_width, new_height, gametype, Cache::FileCache::GetInstance().defaultBackgroundColor);
    memcpy(image.bits(), newPixel.data(), new_width * new_height);
    if (outPut) {

        // 保存文件
        if (!image.save(filePath)) {
            QMessageBox::warning(this, tr("错误"), tr("导出失败！"));
            return;
        }
    } else {
        int zoom = 1;
        switch (m_ScaleType) {
        case X1: zoom = 1; break;
        case X2: zoom = 2; break;
        case X3: zoom = 3; break;
        case X4: zoom = 4; break;
        default: zoom = 1; break;
        }
        new_width *= zoom;
        new_height *= zoom;
        // 创建目标图像
        QImage scaledImage;
        if (zoom > 1) {
            // 使用最近邻插值进行整数倍缩放
            scaledImage = image.scaled(new_width, new_height, Qt::IgnoreAspectRatio, Qt::FastTransformation);
        } else {
            scaledImage = image;
        }
        // 创建最终的pixmap
        QPixmap finalPixmap = QPixmap::fromImage(scaledImage);

        // 更新控件
        dlgItemId->setImage(finalPixmap);
    }
}

void ImageLookup::getImageCoordinate()
{
    bool commbon = ui->kCommbonCheck->isChecked();
    imageCoordinate.clear();
    imageCoordinate2.clear();
    if (commbon && hasWeapon)
    {
        GameDisplay game = m_mainWindow->getCurrentGameDisplay();
        Kov_Role roleInfo = m_mainWindow->character;
        Kov_Img_Packges imagePack = m_mainWindow->imagePack;

        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            int coordinateAddr = KOVSWAP(ReadAddressFromBinFile(game.promPath, KOVSWAP(kovRole->Weapon_Pic_Index) + currentWeaponIndex * 4, false));
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            if (kovRole->Weapon_Pic_Index != 0)
            {
                ReadWeaponCoordinateDataWithVariant(game.promPath, coordinateAddr, imageCoordinate, pack->ImgCnt, KOV1);
            }
        }
        else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo))
        {
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            INT32 address = 0x102c;
            switch (kovRole->RoleId) {
            case 0:
            case 0xb:
                address = 0x1030;
                break;
            case 1:
            case 0xc:
                address = 0x1034;
                break;
            case 2:
            case 0xd:
                address = 0x1038;
                break;
            case 3:
            case 0xe:
                address = 0x103c;
                break;
            case 4:
            case 0xf:
                address = 0x1040;
                break;
            case 5:
            case 0x10:
                address = 0x1044;
                break;
            case 6:
            case 7:
            case 0x11:
            case 0x12:
                address = 0x1048;
                break;
            case 8:
            case 0x13:
                address = 0x104c;
            }
            int tempAddr = ReadAddressFromBinFile(game.internalArmPath, address, false) - AddressGap2;
            int coordinateAddr = ReadAddressFromBinFile(game.internalArmPath, tempAddr + currentWeaponIndex * 4, false) - AddressGap2;
            ReadWeaponCoordinateDataWithVariant(game.internalArmPath, coordinateAddr, imageCoordinate, pack->ImgCnt, KOV2);
        } else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            if (hasWeapon)
            {
                if (kovRole->pWeaponImageTbl != 0)
                {
                    int coordinateAddr = ReadAddressFromBinFile(game.promPath, PGM2ADDRESS(kovRole->pWeaponImageAxisTbl) + kovRole->OrgWeaponId * 8 + currentWeaponIndex * 8, false);
                    ReadWeaponCoordinateDataWithVariant(game.promPath, PGM2ADDRESS(coordinateAddr), imageCoordinate, pack->ImgCnt, PGM2);
                    int coordinateAddr2 = ReadAddressFromBinFile(game.promPath, PGM2ADDRESS(kovRole->pWeaponImageAxisTbl) + kovRole->OrgWeaponId * 8 + currentWeaponIndex * 8 + 4, false);
                    if (coordinateAddr2 != 0)
                    {
                        ReadWeaponCoordinateDataWithVariant(game.promPath, PGM2ADDRESS(coordinateAddr2), imageCoordinate2, pack->ImgCnt, PGM2);
                    }
                }
                else
                {
                    if (kovRole->Off_78 != 0)
                    {
                        int coordinateAddr = ReadAddressFromBinFile(game.promPath, PGM2ADDRESS(kovRole->Off_78), false);
                        ReadWeaponCoordinateDataWithVariant(game.promPath, PGM2ADDRESS(coordinateAddr), imageCoordinate, pack->ImgCnt, PGM2);
                    }
                }
            }
        } else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            int coordinateAddr = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, PGM2ADDRESS(kovRole->Weapon_Pic_Index) + currentWeaponIndex * 4, false));
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            if (kovRole->Weapon_Pic_Index != 0)
            {
                ReadWeaponCoordinateDataWithVariant(game.promPath, coordinateAddr, imageCoordinate, pack->ImgCnt, KOV1);
            }
        }
    }
}

void ImageLookup::outOne()
{
    ui->m_Progress->setValue(0);
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    Kov_Role roleInfo = m_mainWindow->character;
    Kov_OBJs objInfo = m_mainWindow->objs;

    int32_t baseIndex = 0;
    int32_t aromIndex = 0;
    QString name;

    if (m_mainWindow->isObjLooking) {
        if (const auto* kovObj = std::get_if<PGM1_OBJ>(&objInfo)) {
            baseIndex = kovObj->Base_Index;
        } else if (const auto* kovObj = std::get_if<PGM2_OBJ>(&objInfo)) {
            baseIndex = kovObj->pBromIndex;
            aromIndex = kovObj->pAromIndex;
        }
        name = m_mainWindow->getUi()->kF015LookBtn->text();
    } else {
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            baseIndex = kovRole->Base_Index;
        } else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
            baseIndex = kovRole->Base_Index;
        } else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            baseIndex = kovRole->pBrom;
            aromIndex = kovRole->pArom;
        } else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            baseIndex = kovRole->pBrom;
            aromIndex = kovRole->pArom;
        }
        name = role.charName;
    }

    int32_t sel = m_mainWindow->getCurrentSel();
    std::vector<uint16_t> palArray = m_mainWindow->PalHexArray;

    QString rootPath = m_mainWindow->GetAppRootPath();
    QString filePath = QString("%1/ImageOut/%2/%3")
                           .arg(rootPath)
                           .arg(game.systemName)
                           .arg(name);

    QDir().mkpath(filePath);
    QString fileName = QString("/%1.bmp").arg(sel, 3, 10, QChar('0'));

    BMPImageInfo imageInfo;
    if (const auto* image = std::get_if<Kov1_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
        imageInfo = Cache::FileCache::GetInstance().GetImage(
            image->BromPtr, image->width, image->height,
            game, KOVSWAPNOADDR(baseIndex), game.gameType);
    } else if (const auto* image = std::get_if<Kov2_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
        imageInfo = Cache::FileCache::GetInstance().GetImage(
            image->BromPtr, image->width, image->height,
            game, KOVSWAPNOADDR(baseIndex), game.gameType);
    } else if (const auto* image = std::get_if<PGM2_Image_List>(&(m_mainWindow->getCurrentImageList()))) {
        imageInfo = Cache::FileCache::GetInstance().GetPGM2Image(
            game, *image, baseIndex, aromIndex, palArray);
    }

    if (ui->kCommbonCheck->isChecked() && hasWeapon) {
        BMPImageInfo weaponImageInfo = getWeaponImageInfo(game, roleInfo, sel, palArray, false);
        BMPImageInfo weapon2ImageInfo = getWeaponImageInfo(game, roleInfo, sel, palArray, true);
        DrawUniteImage(imageInfo, weaponImageInfo, weapon2ImageInfo, palArray, ui->charWidget, sel, true, filePath + fileName, game.gameType);
    } else {
        OutOneImage(filePath + fileName, palArray, imageInfo, game.gameType);
    }

    ui->m_Progress->setValue(100);
    QMessageBox::information(this, tr("Success"), tr("Export successful!"));
}

void ImageLookup::outAll()
{
    ui->m_Progress->setValue(0);
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    const auto& images = m_mainWindow->m_imageList;
    Kov_Role roleInfo = m_mainWindow->character;
    Kov_OBJs objInfo = m_mainWindow->objs;

    int32_t baseIndex = 0;
    int32_t aromIndex = 0;
    QString name;

    if (m_mainWindow->isObjLooking) {
        if (const auto* kovObj = std::get_if<PGM1_OBJ>(&objInfo)) {
            baseIndex = kovObj->Base_Index;
        } else if (const auto* kovObj = std::get_if<PGM2_OBJ>(&objInfo)) {
            baseIndex = kovObj->pBromIndex;
            aromIndex = kovObj->pAromIndex;
        }
        name = m_mainWindow->getUi()->kF015LookBtn->text();
    } else {
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            baseIndex = kovRole->Base_Index;
        } else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
            baseIndex = kovRole->Base_Index;
        } else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            baseIndex = kovRole->pBrom;
            aromIndex = kovRole->pArom;
        } else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            baseIndex = kovRole->pBrom;
            aromIndex = kovRole->pArom;
        }
        name = role.charName;
    }

    std::vector<uint16_t> palArray = m_mainWindow->PalHexArray;

    QString rootPath = m_mainWindow->GetAppRootPath();
    QString filePath = QString("%1/ImageOut/%2/%3")
                           .arg(rootPath)
                           .arg(game.systemName)
                           .arg(name);

    QDir().mkpath(filePath);

    for (size_t i = 0; i < images.size(); i++) {
        BMPImageInfo imageInfo;
        if (const auto* image = std::get_if<Kov1_ImgList>(&images[i])) {
            imageInfo = Cache::FileCache::GetInstance().GetImage(
                image->BromPtr, image->width, image->height,
                game, KOVSWAPNOADDR(baseIndex), game.gameType);
        } else if (const auto* image = std::get_if<Kov2_ImgList>(&images[i])) {
            imageInfo = Cache::FileCache::GetInstance().GetImage(
                image->BromPtr, image->width, image->height,
                game, KOVSWAPNOADDR(baseIndex), game.gameType);
        } else if (const auto* image = std::get_if<PGM2_Image_List>(&images[i])) {
            imageInfo = Cache::FileCache::GetInstance().GetPGM2Image(
                game, *image, baseIndex, aromIndex, palArray);
        }

        QString fileName = QString("/%1.bmp").arg(i, 3, 10, QChar('0'));

        if (ui->kCommbonCheck->isChecked() && hasWeapon) {
            BMPImageInfo weaponImageInfo = getWeaponImageInfo(game, roleInfo, i, palArray, false);
            BMPImageInfo weapon2ImageInfo = getWeaponImageInfo(game, roleInfo, i, palArray, true);
            DrawUniteImage(imageInfo, weaponImageInfo, weapon2ImageInfo, palArray, ui->charWidget, i, true, filePath + fileName, game.gameType);
        } else {
            OutOneImage(filePath + fileName, palArray, imageInfo, game.gameType);
        }

        int progress = static_cast<int>((i + 1) * 100.0 / images.size());
        ui->m_Progress->setValue(progress);
        ui->m_Progress->update(); // 强制更新进度条
        QCoreApplication::processEvents(); // 处理事件循环
    }

    QMessageBox::information(this, tr("提示"), tr("导出成功！"));
}

void ImageLookup::OutOneImage(const QString& filePath, const std::vector<uint16_t>& palArray, const BMPImageInfo& imageInfo, GameType gametype)
{
    // 创建8位索引色图像
    QImage image(imageInfo.width, imageInfo.height, QImage::Format_Indexed8);

    // 设置调色板
    QVector<QRgb> colorTable = RGB555ToQRgb(palArray);

    INT colorIndex = 0;
    if (gametype == GameType::KOV1 || gametype == GameType::KOV2)
        colorIndex = 255;

    colorTable[colorIndex] = Cache::FileCache::GetInstance().defaultBackgroundColor;

    image.setColorTable(colorTable);

    // 复制图像数据
    memcpy(image.bits(), imageInfo.hg_ImageInfo.bits(), imageInfo.width * imageInfo.height);

    // 保存为BMP
    if (!image.save(filePath, "BMP")) {
        QMessageBox::warning(this, tr("Error"), tr("Export failed!"));
    }
}

void ImageLookup::OnUpdateView()
{
    getImageCoordinate();
    updateData(true);
}

void ImageLookup::onCheckBoxClicked(bool checked)
{
    OnUpdateView();
    qDebug() << "Clicked:" << checked;  // 添加调试输出
}

void ImageLookup::on_pushButton_4_clicked()
{
    outOne();
}


void ImageLookup::on_pushButton_3_clicked()
{
    outAll();
}

void ImageLookup::ensureDirectoryExists(const QString& path)
{
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
}

void ImageLookup::OutOneWeapon()
{
    // TODO: 在此添加控件通知处理程序代码
    ui->m_Progress->setValue(0);
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();

    GameDisplay game = m_mainWindow->getCurrentGameDisplay();

    Kov_Role roleInfo = m_mainWindow->character;

    INT32 sel = m_mainWindow->getCurrentSel();

    std::vector<uint16_t> palArray = m_mainWindow->PalHexArray;

    QString filePath = QString("%1/ImageOut/%2/%3/武器%4")
                           .arg(m_mainWindow->GetAppRootPath())
                           .arg(game.systemName)
                           .arg(role.charName)
                           .arg(currentWeaponIndex, 2, 10, QChar('0'));

    ensureDirectoryExists(filePath);

    QString fileName = QString("/%1.bmp").arg(sel, 3, 10, QChar('0'));
    BMPImageInfo weaponImageInfo = getWeaponImageInfo(game, roleInfo, sel, palArray, false);
    OutOneImage(filePath + fileName, palArray, weaponImageInfo, game.gameType);

    if (hasWeapon2)
    {
        if (hasWeapon2) {
            fileName = QString("/%1_1.bmp").arg(sel, 3, 10, QChar('0'));
            weaponImageInfo = getWeaponImageInfo(game, roleInfo, sel, palArray, true);
            OutOneImage(filePath + fileName, palArray, weaponImageInfo, game.gameType);
        }
    }
    ui->m_Progress->setValue(100);
    QMessageBox::information(this, tr("提示"), tr("导出成功！"));
}


void ImageLookup::OutAllWeapon()
{
    // TODO: 在此添加控件通知处理程序代码
    ui->m_Progress->setValue(0);
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();

    GameDisplay game = m_mainWindow->getCurrentGameDisplay();

    auto& images = m_mainWindow->m_imageList;

    Kov_Role roleInfo = m_mainWindow->character;

    std::vector<uint16_t> palArray = m_mainWindow->PalHexArray;

    QString rootPath = m_mainWindow->GetAppRootPath();

    // 构建文件路径
    QString filePath = QString("%1/ImageOut/%2/%3/武器%4")
                           .arg(rootPath)
                           .arg(game.systemName)
                           .arg(role.charName)
                           .arg(currentWeaponIndex, 2, 10, QChar('0'));

    ensureDirectoryExists(filePath);

    for (size_t i = 0; i < images.size(); i++)
    {
        int progress;

        QString fileName = QString("/%1.bmp").arg(i, 3, 10, QChar('0'));
        QString fullFilePath = filePath + fileName;

        BMPImageInfo weaponImageInfo = getWeaponImageInfo(game, roleInfo, i, palArray, false);

        OutOneImage(filePath + fileName, palArray, weaponImageInfo, game.gameType);

        progress = static_cast<int>((i + 1) * 100.0 / images.size());
        ui->m_Progress->setValue(progress);
    }
    QMessageBox::information(this, tr("提示"), tr("导出成功！"));
}


void ImageLookup::on_kWeapon1Btn_clicked(bool checked)
{
    OutOneWeapon();
}


void ImageLookup::on_kWeapon2Btn_clicked(bool checked)
{
    OutAllWeapon();
}


void ImageLookup::on_kPreWeBtn_clicked(bool checked)
{

    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    if (hasWeapon)
    {
        currentWeaponIndex--;
        if (currentWeaponIndex <= 0)
        {
            currentWeaponIndex = 0;
        }
        getImageCoordinate();
        updateData(true);
        getPreWeBtnAndNextBtnStatus();
    }
}


void ImageLookup::on_kNextWeBtn_clicked(bool checked)
{

    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    if (hasWeapon)
    {

        currentWeaponIndex++;

        if (currentWeaponIndex >= (role.WpCount - 1))
        {
            currentWeaponIndex = role.WpCount - 1;
        }
        getImageCoordinate();
        updateData(true);
        getPreWeBtnAndNextBtnStatus();
    }
}

