#include "judgeview.h"
#include "ui_judgeview.h"
#include "pgmtool.h"
#include "FileCache.h"
#include <QFileDialog>
#include <QtGlobal>

JudgeView::JudgeView(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::JudgeView)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
    , m_attackState(true)
{
    ui->setupUi(this);

    setMouseTrackingForAllChildren(this);

    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    connect(ui->scaleButtonGroup, QOverload<int>::of(&QButtonGroup::idClicked), this, &JudgeView::onScaleButtonClicked);

    ui->scaleButtonGroup->addButton(ui->radioButton, 0);
    ui->scaleButtonGroup->addButton(ui->radioButton_2, 1);
    ui->scaleButtonGroup->addButton(ui->radioButton_3, 2);
    ui->scaleButtonGroup->addButton(ui->radioButton_4, 3);

    m_attackLineColor = QColor(0, 0, 0);
    m_unattackLineColor = QColor(0, 255, 0);

    ui->kBorderWidget->setBorderVisible(true);

    QVector<QColor> colors = { m_attackLineColor };
    ui->kActColorCtrl->setColorButtonCount(1, 1, colors);

    connect(ui->kActColorCtrl, &ColorPickerCtrl::colorSelected, this, &JudgeView::ackColorWidgetSelected);

    colors = { m_unattackLineColor };
    ui->kDefColorCtrl->setColorButtonCount(1, 1, colors);
    connect(ui->kDefColorCtrl, &ColorPickerCtrl::colorSelected, this, &JudgeView::defColorWidgetSelected);

    OnUpdateView(true);
}

void JudgeView::setMouseTrackingForAllChildren(QWidget* widget)
{
    widget->setMouseTracking(true);
    for(auto* child : widget->findChildren<QWidget*>()) {
        child->setMouseTracking(true);
    }
}

void JudgeView::OnUpdateView(bool flush)
{
    if (flush) {
        GetCollDataElemInfo();
    }
    updateView(true);
}

JudgeView::~JudgeView()
{
    delete ui;
}

void JudgeView::closeEvent(QCloseEvent* event)
{
    if (QMessageBox::question(this, "确认", "未保存的数据将会丢失,确定要关闭窗口吗？", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        event->accept();
        QDialog::closeEvent(event);
    }
    else {
        event->ignore();
    }
}

void JudgeView::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_W || event->key() == Qt::Key_S) {
        if (m_mainWindow) {
            switch (event->key()) {
            case Qt::Key_W:
                m_mainWindow->handleKeyUp();
                break;
            case Qt::Key_S:
                m_mainWindow->handleKeyDown();
                break;
            }
            updateView(true);
            return;
        }
    }

    if (event->key() == Qt::Key_Q || event->key() == Qt::Key_E) {
        if (m_mainWindow) {
            switch (event->key()) {
            case Qt::Key_Q:
                m_attackState = true;
                ui->kImageWidget->m_isAttack = m_attackState;
                break;
            case Qt::Key_E:
                m_attackState = false;
                ui->kImageWidget->m_isAttack = m_attackState;
                break;
            }
            return;
        }
    }
}

void JudgeView::updateView(bool flush) {
    if (!flush) return;
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    INT32 index = m_mainWindow->getCurrentSel();
    Kov_Role roleInfo = m_mainWindow->character;
    INT32 current = m_mainWindow->getCurrentSel();
    Kov_OBJs objInfo = m_mainWindow->objs;

    INT32 Base_Index = 0;
    INT32 Arom_Index = 0;
    QString indexAddrss;
    QString indexData;
    QString collDataAddrss;
    INT32 size = 10;
    if (m_mainWindow->isObjLooking)
    {
        if (const auto* kovObj = std::get_if<PGM1_OBJ>(&objInfo)) {
            Base_Index = kovObj->Base_Index;
            if (game.gameType == KOV2)
            {
                size = 16;
            }
            INT indexAddr = 0;
            if (kovObj->Coll_Index_Array != 0)
            {
                const auto* collInfo = std::get_if<UINT16>(&m_collIndexVector[current]);
                WORD collAddr = *collInfo;
                indexAddr = KOVSWAP(kovObj->Coll_Index_Array) + index * 2;
                indexAddrss = QString("%1").arg(indexAddr, 0, 16);
                indexData = QString("%1").arg(collAddr, 4, 16, QLatin1Char('0'));
                collDataAddrss = QString("%1").arg((collAddr >> 4) * size + KOVSWAP(kovObj->Coll_Data_Array), 0, 16);
            }
        }
        else if (const auto* kovObj = std::get_if<PGM2_OBJ>(&objInfo)) {
            Base_Index = kovObj->pBromIndex;
            Arom_Index = kovObj->pAromIndex;
            INT indexAddr = 0;
            if (kovObj->Coll_Index_Array != 0)
            {
                if (game.gameType == PGM2_TYPE2)
                {
                    const auto* collInfo = std::get_if<UINT16>(&m_collIndexVector[current]);
                    WORD collAddr = *collInfo;
                    indexAddr = PGM2ADDRESS(kovObj->Coll_Index_Array) + index * 2;
                    indexAddrss = QString("%1").arg(indexAddr, 0, 16);
                    indexData = QString("%1").arg(collAddr, 4, 16, QLatin1Char('0'));
                    UINT16 temp = ((collAddr & 0xFFF) << 4) | ((collAddr >> 12) & 0xF);
                    collDataAddrss = QString("%1").arg((temp >> 4) * size + PGM2ADDRESS(kovObj->Coll_Data_Array), 0, 16);
                }
                else
                {
                    const auto* collInfo = std::get_if<UINT32>(&m_collIndexVector[current]);
                    DWORD collAddr = *collInfo;
                    indexAddr = PGM2ADDRESS(kovObj->Coll_Index_Array) + index * 4;
                    indexAddrss = QString("%1").arg(indexAddr, 0, 16);
                    indexData = QString("%1").arg(collAddr, 4, 16, QLatin1Char('0'));
                    collAddr &= 0xFFFF;
                    UINT16 temp = ((collAddr & 0xFFF) << 4) | ((collAddr >> 12) & 0xF);
                    collDataAddrss = QString("%1").arg((temp >> 4) * size + PGM2ADDRESS(kovObj->Coll_Data_Array), 0, 16);
                }
            }
        }
    }
    else
    {
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            const auto* collInfo = std::get_if<UINT16>(&m_collIndexVector[current]);
            WORD collAddr = *collInfo;
            Base_Index = kovRole->Base_Index;
            INT indexAddr = KOVSWAP(kovRole->Coll_Index_Array) + index * 2;
            indexAddrss = QString("%1").arg(indexAddr, 0, 16);
            indexData = QString("%1").arg(collAddr, 4, 16, QLatin1Char('0'));
            collDataAddrss = QString("%1").arg((collAddr >> 4) * size + KOVSWAP(kovRole->Coll_Data_Array), 0, 16);
        }
        else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
            const auto* collInfo = std::get_if<UINT32>(&m_collIndexVector[current]);
            DWORD collAddr = *collInfo;
            Base_Index = kovRole->Base_Index;
            size = 16;
            INT indexAddr = (role.roleJudgeIndex) + index * 4;
            indexAddrss = QString("%1").arg(indexAddr, 0, 16);
            indexData = QString("%1").arg(collAddr, 8, 16, QLatin1Char('0')); // 8位16进制
            collDataAddrss = QString("%1").arg(((collAddr & 0xFFFF)) * size + role.roleJudgeData, 0, 16);
        }
        else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            const auto* collInfo = std::get_if<UINT32>(&m_collIndexVector[current]);
            DWORD collAddr = *collInfo;
            Base_Index = kovRole->pBrom;
            Arom_Index = kovRole->pArom;
            INT indexAddr = PGM2ADDRESS(kovRole->pCollIndexTbl) + index * 4;
            indexAddrss = QString("%1").arg(indexAddr, 0, 16);
            indexData = QString("%1").arg(collAddr, 8, 16, QLatin1Char('0'));
            collAddr &= 0xFFF;
            collDataAddrss = QString("%1").arg(collAddr * size + PGM2ADDRESS(kovRole->pCollTbl), 0, 16);
        }
        else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            const auto* collInfo = std::get_if<UINT16>(&m_collIndexVector[current]);
            WORD collAddr = *collInfo;
            Base_Index = kovRole->pBrom;
            Arom_Index = kovRole->pArom;
            INT indexAddr = PGM2ADDRESS(kovRole->Coll_Index_Array) + index * 2;
            indexAddrss = QString("%1").arg(indexAddr, 0, 16);
            indexData = QString("%1").arg(collAddr, 4, 16, QLatin1Char('0'));
            collDataAddrss = QString("%1").arg((collAddr >> 4) * size + PGM2ADDRESS(kovRole->Coll_Data_Array), 0, 16);
        }
    }

    m_palArray = m_mainWindow->PalHexArray;

    if (const auto* image = std::get_if<Kov1_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
        m_imageInfo = Cache::FileCache::GetInstance().GetImage(image->BromPtr, image->width, image->height, game, KOVSWAPNOADDR(Base_Index), game.gameType);
    }
    else if (const auto* image = std::get_if<Kov2_ImgList>(&(m_mainWindow->getCurrentImageList()))) {
        m_imageInfo = Cache::FileCache::GetInstance().GetImage(image->BromPtr, image->width, image->height, game, KOVSWAPNOADDR(Base_Index), game.gameType);
    }
    else if (const auto* image = std::get_if<PGM2_Image_List>(&(m_mainWindow->getCurrentImageList()))) {
        m_imageInfo = Cache::FileCache::GetInstance().GetPGM2Image(game, *image, Base_Index, Arom_Index, m_palArray);
    }

    DrawOneImage(m_imageInfo, m_palArray, current);
    OnUpdateInfo(current, indexAddrss, collDataAddrss, indexData);
}

void JudgeView::OnUpdateInfo(INT32 current, QString& indexAddrss, QString& collDataAddrss, QString& indexData) {
    // 更新基本信息显示
    ui->k_ImageIdEdit->setText(QString("%1").arg(current, 3, 10, QChar('0')));
    ui->k_IndexAddrEdit->setText(indexAddrss);
    ui->k_DataAddrEdit->setText(collDataAddrss);
    ui->k_IndexDataEdit->setText(indexData);

    std::vector<Kov_CollDataElem> collDataElem = m_collDataVector[current];
    QString attackInfo;
    QString unAttackInfo;

    for (auto& dataElem : collDataElem) {
        if (const auto* data = std::get_if<Kov1CollDataElem>(&dataElem)) {
            QString info = QString("(X:%1 Y:%2 W:%3 H:%4)\n"
                                   "%5%6 %7%8 %9 %10%11 %12\n\n")
                               .arg(UINT16_TO_INT16(data->xAxis))
                               .arg(UINT16_TO_INT16(data->yAxis))
                               .arg(data->Width / 4)
                               .arg(data->yHeight)
                               .arg(data->yAxis, 2, 16, QChar('0'))
                               .arg(data->yHeight, 2, 16, QChar('0'))
                               .arg(data->collAttr1, 2, 16, QChar('0'))
                               .arg(data->zHeight1, 2, 16, QChar('0'))
                               .arg(data->xAxis, 4, 16, QChar('0'))
                               .arg(data->collAttr2, 2, 16, QChar('0'))
                               .arg(data->zHeight2, 2, 16, QChar('0'))
                               .arg(data->Width, 4, 16, QChar('0'));

            if (data->collAttr2) {
                attackInfo += info;
            } else {
                unAttackInfo += info;
            }
        }
        else if (const auto* data = std::get_if<Kov2CollDataElem>(&dataElem)) {
            QString info = QString("(X:%1 Y:%2 W:%3 H:%4)\n"
                                   "%5 %6 %7%8 %9 %10%11 %12 %13 %14\n\n")
                               .arg(UINT16_TO_INT16(data->xAxis))
                               .arg(UINT16_TO_INT16(data->yAxis))
                               .arg(data->Width)
                               .arg(data->yHeight & 0xFF)
                               .arg(data->yAxis, 4, 16, QChar('0'))
                               .arg(data->yHeight, 4, 16, QChar('0'))
                               .arg(data->collAttr1, 2, 16, QChar('0'))
                               .arg(data->zHeight1, 2, 16, QChar('0'))
                               .arg(data->xAxis, 4, 16, QChar('0'))
                               .arg(data->zHeight2, 2, 16, QChar('0'))
                               .arg(data->collAttr2, 2, 16, QChar('0'))
                               .arg(data->Width, 4, 16, QChar('0'))
                               .arg(data->Reserved >> 16, 4, 16, QChar('0'))
                               .arg(data->Reserved & 0xFFFF, 4, 16, QChar('0'));

            if (data->collAttr2) {
                attackInfo += info;
            } else {
                unAttackInfo += info;
            }
        }
        else if (const auto* data = std::get_if<Kov2nlCollDataElem>(&dataElem)) {
            QString info = QString("(X:%1 Y:%2 W:%3 H:%4)\n"
                                   "%5%6 %7%8 %9 %10%11 %12\n\n")
                               .arg(UINT16_TO_INT16(data->xAxis))
                               .arg(UINT16_TO_INT16(data->yAxis))
                               .arg(data->Width)
                               .arg(data->yHeight)
                               .arg(data->yAxis, 2, 16, QChar('0'))
                               .arg(data->yHeight, 2, 16, QChar('0'))
                               .arg(data->collAttr1, 2, 16, QChar('0'))
                               .arg(data->zHeight1, 2, 16, QChar('0'))
                               .arg(data->xAxis, 4, 16, QChar('0'))
                               .arg(data->collAttr2, 2, 16, QChar('0'))
                               .arg(data->zHeight2, 2, 16, QChar('0'))
                               .arg(data->Width, 4, 16, QChar('0'));

            if (data->collAttr2) {
                attackInfo += info;
            } else {
                unAttackInfo += info;
            }
        }
        else if (const auto* data = std::get_if<Kov3CollDataElem>(&dataElem)) {
            QString info = QString("(X:%1 Y:%2 W:%3 H:%4)\n"
                                   "%5 %6 %7%8 %9 %10%11 %12\n\n")
                               .arg(UINT16_TO_INT16(data->xAxis))
                               .arg(UINT16_TO_INT16(data->yAxis))
                               .arg(data->Width)
                               .arg(data->yHeight)
                               .arg(data->yAxis, 4, 16, QChar('0'))
                               .arg(data->yHeight, 4, 16, QChar('0'))
                               .arg(data->collAttr1, 2, 16, QChar('0'))
                               .arg(data->zHeight1, 2, 16, QChar('0'))
                               .arg(data->xAxis, 4, 16, QChar('0'))
                               .arg(data->collAttr2, 2, 16, QChar('0'))
                               .arg(data->zHeight2, 2, 16, QChar('0'))
                               .arg(data->Width, 4, 16, QChar('0'));

            if (data->collAttr2) {
                attackInfo += info;
            } else {
                unAttackInfo += info;
            }
        }
    }

    ui->k_ActTextEdit->setText(attackInfo.isEmpty() ? "暂无" : attackInfo);
    ui->k_DefTextEdit->setText(unAttackInfo.isEmpty() ? "暂无" : unAttackInfo);
}

void JudgeView::ackColorWidgetSelected(const QColor& color, int index)
{
    m_attackLineColor = color;
    ui->kActColorCtrl->updateButtonColor(color, index);
    ui->kImageWidget->setAttackColor(color);
}

void JudgeView::defColorWidgetSelected(const QColor& color, int index)
{
    m_unattackLineColor = color;
    ui->kDefColorCtrl->updateButtonColor(color, index);
    ui->kImageWidget->setUnattackColor(color);
}

void JudgeView::onScaleButtonClicked(int id)
{
    m_ScaleType = static_cast<ScaleType>(id);
    int zoom = 1;
    switch (m_ScaleType) {
    case X1: zoom = 1; break;
    case X2: zoom = 2; break;
    case X3: zoom = 3; break;
    case X4: zoom = 4; break;
    default: zoom = 1; break;
    }
    m_zoom = zoom;
    ui->kImageWidget->setZoom(zoom);
}

void JudgeView::GetCollDataElemInfo() {
    Kov_Img_Packges imagePack = m_mainWindow->imagePack;
    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    Kov_Role roleInfo = m_mainWindow->character;
    Kov_OBJs objInfo = m_mainWindow->objs;

    INT32 collIndexAddr = 0;
    INT32 collDataAddr = 0;
    INT32 ImageCount = 0;
    INT32 byteSize = 0;
    INT32 countSize = 2;
    QString filePath;
    GameType gameType = game.gameType;
    if (m_mainWindow->isObjLooking)
    {
        if (const auto* kovObj = std::get_if<PGM1_OBJ>(&objInfo)) {
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt;
            byteSize = sizeof(Kov1CollDataElem);
            collIndexAddr = kovObj->Coll_Index_Array != 0 ? KOVSWAP(kovObj->Coll_Index_Array) : 0;
            collDataAddr = kovObj->Coll_Data_Array != 0 ? KOVSWAP(kovObj->Coll_Data_Array) : 0;
            filePath = game.promPath;
            gameType = KOV1;
        }
        else if (const auto* kovObj = std::get_if<PGM2_OBJ>(&objInfo)) {
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt;
            if (game.gameType == PGM2_TYPE2)
            {
                byteSize = sizeof(Kov1CollDataElem);
                countSize = 2;
                collIndexAddr = kovObj->Coll_Index_Array != 0 ? PGM2ADDRESS(kovObj->Coll_Index_Array) : 0;
                collDataAddr = kovObj->Coll_Data_Array != 0 ? PGM2ADDRESS(kovObj->Coll_Data_Array) : 0;
                filePath = game.promPath;
            }
            else {
                collIndexAddr = kovObj->Coll_Index_Array != 0 ? PGM2ADDRESS(kovObj->Coll_Index_Array) : 0;
                collDataAddr = kovObj->Coll_Data_Array != 0 ? PGM2ADDRESS(kovObj->Coll_Data_Array) : 0;
            }
            filePath = game.promPath;
        }
    }
    else
    {
        if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&roleInfo)) {
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt;
            byteSize = sizeof(Kov1CollDataElem);
            collIndexAddr = KOVSWAP(kovRole->Coll_Index_Array);
            collDataAddr = KOVSWAP(kovRole->Coll_Data_Array);
            filePath = game.promPath;
        }
        else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&roleInfo)) {
            const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt;
            byteSize = sizeof(Kov2CollDataElem);
            countSize = 4;
            collIndexAddr = kovRole->Coll_Index_Array;
            collDataAddr = kovRole->Coll_Data_Array;
            filePath = game.internalArmPath;
        }
        else if (const auto* kovRole = std::get_if<PGM2Role>(&roleInfo)) {
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt;
            byteSize = sizeof(Kov3CollDataElem);
            countSize = 4;
            collIndexAddr = PGM2ADDRESS(kovRole->pCollIndexTbl);
            collDataAddr = PGM2ADDRESS(kovRole->pCollTbl);
            filePath = game.promPath;
        }
        else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&roleInfo)) {
            const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
            ImageCount = pack->ImgCnt;
            byteSize = sizeof(Kov1CollDataElem);
            countSize = 2;
            collIndexAddr = PGM2ADDRESS(kovRole->Coll_Index_Array);
            collDataAddr = PGM2ADDRESS(kovRole->Coll_Data_Array);
            filePath = game.promPath;
        }
    }
    m_collIndexVector.clear();
    m_collDataVector.clear();

    if (collIndexAddr != 0)
    {
        ReadCollIndexWithVariant(filePath, collIndexAddr, m_collIndexVector, ImageCount * countSize, gameType);
        if (m_collIndexVector.size() == ImageCount)
        {
            for (int i = 0; i < ImageCount; i++)
            {
                if (const auto* collAttr = std::get_if<UINT16>(&m_collIndexVector[i])) {
                    if (collAttr != 0)  // 假设0表示没有碰撞数据
                    {
                        std::vector<Kov_CollDataElem> subData;
                        if (ReadCollDataWithVariant(filePath, collDataAddr + (*collAttr >> 4) * byteSize, subData, *collAttr, gameType))
                        {
                            m_collDataVector.push_back(subData);  // 通过索引直接赋值
                        }
                    }
                }
                else if (const auto* collAttr = std::get_if<UINT32>(&m_collIndexVector[i])) {
                    if (collAttr != 0)  // 假设0表示没有碰撞数据
                    {
                        std::vector<Kov_CollDataElem> subData;
                        INT32 fileOffset = game.gameType == KOV2 ? collDataAddr + (((*collAttr) & 0xFFFF)) * byteSize : collDataAddr + ((*collAttr) & 0xFFF) * byteSize;
                        if (ReadCollDataWithVariant(filePath, fileOffset, subData, *collAttr, game.gameType))
                        {
                            m_collDataVector.push_back(subData);  // 通过索引直接赋值
                        }
                    }
                }

            }
        }
    }
    else {
        for (INT32 index = 0; index < ImageCount; index++)
        {
            std::vector<Kov_CollDataElem> tempElem;
            if (game.gameType == KOV1)
            {
                m_collIndexVector.push_back(static_cast<UINT16>((index << 4) + 1));
                Kov1CollDataElem collData;
                memset(&collData, 0, sizeof(Kov1CollDataElem));
                tempElem.push_back(collData);
            }
            else if (game.gameType == PGM2_TYPE2)
            {
                m_collIndexVector.push_back(static_cast<UINT16>((index << 4) + 1));
                Kov1CollDataElem collData;
                memset(&collData, 0, sizeof(Kov2nlCollDataElem));
                tempElem.push_back(collData);
            }
            else if (game.gameType == KOV2)
            {
                if ((m_mainWindow->isObjLooking && game.gameType == KOV2 && m_mainWindow->isImagesLookObj == false))
                {
                    m_collIndexVector.push_back(static_cast<UINT16>((index << 4) + 1));
                    Kov1CollDataElem collData;
                    memset(&collData, 0, sizeof(Kov1CollDataElem));
                    tempElem.push_back(collData);
                }
                else
                {
                    m_collIndexVector.push_back(static_cast<UINT32>(index | (1 << 16)));
                    Kov2CollDataElem collData;
                    memset(&collData, 0, sizeof(Kov2CollDataElem));
                    tempElem.push_back(collData);
                }
            }
            else if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1)
            {
                m_collIndexVector.push_back(static_cast<UINT32>(index | (1 << 12)));
                Kov3CollDataElem collData;
                memset(&collData, 0, sizeof(Kov3CollDataElem));
                tempElem.push_back(collData);
            }
            m_collDataVector.push_back(tempElem);
        }
    }
    m_collIndexVectorCopy = m_collIndexVector;
    m_collDataVectorCopy = m_collDataVector;
}

void JudgeView::DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, INT32 current) {
    // 设置调色板
    QVector<QRgb> colorTable = RGB555ToQRgb(palArray);
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    INT colorIndex = 0;
    if (game.gameType == GameType::KOV1 || game.gameType == GameType::KOV2)
        colorIndex = colorTable.size() - 1;

    colorTable[colorIndex] = Cache::FileCache::GetInstance().defaultBackgroundColor;
    // 设置缩放
    ui->kImageWidget->setZoom(m_zoom);
    // 设置颜色
    ui->kImageWidget->setAttackColor(m_attackLineColor);
    ui->kImageWidget->setUnattackColor(m_unattackLineColor);
    ui->kImageWidget->updateView(imageInfo, colorTable, m_collDataVector[current], current, m_attackState);
}

void JudgeView::on_kActActionBtn_clicked()
{
    m_attackState = true;
    ui->kImageWidget->m_isAttack = m_attackState;
}


void JudgeView::on_kDefActionBtn_clicked()
{
    m_attackState = false;
    ui->kImageWidget->m_isAttack = m_attackState;
}

void JudgeView::exportCollIndexVectorToBin(const QString& filePath)
{
    try {
        QFile file(filePath);
        if (!file.open(QIODevice::WriteOnly)) {
            throw std::runtime_error("无法打开文件进行写入");
        }

        QDataStream stream(&file);
        stream.setByteOrder(QDataStream::LittleEndian);  // 设置字节序

        for (const auto& elem : m_collIndexVector) {
            std::visit([&stream](auto&& arg) {
                using T = std::decay_t<decltype(arg)>;
                if constexpr (std::is_same_v<T, UINT16>) {
                    stream.writeRawData(reinterpret_cast<const char*>(&arg), sizeof(UINT16));
                }
                else if constexpr (std::is_same_v<T, UINT32>) {
                    stream.writeRawData(reinterpret_cast<const char*>(&arg), sizeof(UINT32));
                }
            }, elem);
        }

        file.close();
    }
    catch (const std::runtime_error& e) {
        QMessageBox::warning(this, "错误", QString("文件错误: %1").arg(e.what()));
    }
}

void JudgeView::on_kOutPutBtn_clicked()
{
    QString indexFilePath = QFileDialog::getSaveFileName(this, "导出判定索引", QDir::currentPath() + "/判定索引.rom", "ROM文件 (*.rom);;所有文件 (*.*)");

    if (!indexFilePath.isEmpty()) {
        if (QFile::exists(indexFilePath)) {
            QMessageBox::StandardButton reply = Utils::showQuestionMessageBoxDirect("确认覆盖", "文件 " + indexFilePath + " 已存在，是否覆盖？", QMessageBox::Yes | QMessageBox::No, this);

            if (reply == QMessageBox::No) {
                return;
            }
        }

        exportCollIndexVectorToBin(indexFilePath);

        QString dataFilePath = QFileDialog::getSaveFileName(this, "导出判定数据", QDir::currentPath() + "/判定数据.rom", "ROM文件 (*.rom);;所有文件 (*.*)");

        if (!dataFilePath.isEmpty()) {
            if (QFile::exists(dataFilePath)) {
                QMessageBox::StandardButton reply = Utils::showQuestionMessageBoxDirect("确认覆盖", "文件 " + dataFilePath + " 已存在，是否覆盖？", QMessageBox::Yes | QMessageBox::No, this);
                if (reply == QMessageBox::No) {
                    return;
                }
            }

            serializeCollElemDatas(m_collDataVector, dataFilePath);
        }
    }
}

void JudgeView::on_kRecoverBtn_clicked()
{
    QMessageBox::StandardButton nResponse = Utils::showQuestionMessageBoxDirect("警告", "未保存的数据将会丢失,确定要恢复吗？", QMessageBox::Yes | QMessageBox::No, this);

    if (nResponse == QMessageBox::Yes) {
        m_collDataVector = m_collDataVectorCopy;
        m_collIndexVector = m_collIndexVectorCopy;
        updateView(true);
    }
}

void JudgeView::InsertDataAtIndex(size_t index, const Kov_CollDataElem& newData) {
    if (index >= m_collDataVector.size()) {
        throw std::out_of_range("Index out of range.");
    }
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    // 检查collDataVector[index]的所有元素是否都为0且大小为1
    if (m_collDataVector[index].size() == 1) {
        auto& elem = m_collDataVector[index][0];
        bool allZeros = std::visit([](auto&& arg) -> bool {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, Kov1CollDataElem> || std::is_same_v<T, Kov2CollDataElem> || std::is_same_v<T, Kov3CollDataElem> || std::is_same_v<T, Kov2nlCollDataElem>) {
                return (arg.yHeight == 0 && arg.Width == 0);
            }
            else {
                return arg == 0;
            }
        }, elem);

        if (allZeros) {
            m_collDataVector[index][0] = newData;
            return;
        }
    }
    m_collDataVector[index].push_back(newData);

    if (game.gameType == KOV1 || game.gameType == PGM2_TYPE2)
    {
        std::get<UINT16>(m_collIndexVector[index]) += 1;
    }
    else if (game.gameType == KOV2)
    {
        std::get<UINT32>(m_collIndexVector[index]) += (1 << 16);
    }
    else if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1)
    {
        std::get<UINT32>(m_collIndexVector[index]) += (1 << 12);
    }

    for (size_t i = index + 1; i < m_collIndexVector.size(); ++i) {
        if (game.gameType == KOV1 || game.gameType == PGM2_TYPE2)
        {
            std::get<UINT16>(m_collIndexVector[i]) += (1 << 4);
        }
        else if (game.gameType == KOV2 || game.gameType == PGM2 || game.gameType == PGM2_TYPE1)
        {
            std::get<UINT32>(m_collIndexVector[i]) += 1;
        }
    }
}

//using Kov_CollDataElem = std::variant<Kov1CollDataElem, Kov2CollDataElem, Kov3CollDataElem, Kov2nlCollDataElem>;
void JudgeView::RemoveDataFromEnd(size_t index) {
    if (index >= m_collDataVector.size()) {
        throw std::out_of_range("Index out of range.");
    }

    // 如果二级数组的大小为1，则不执行删除操作
    if (m_collDataVector[index].size() == 1) {
    REMOVEONE:
        if (auto* collData = std::get_if<Kov1CollDataElem>(&m_collDataVector[index][0])) {
            memset(collData, 0, sizeof(Kov1CollDataElem));
        }
        else if (auto* collData = std::get_if<Kov2CollDataElem>(&m_collDataVector[index][0]))
        {
            memset(collData, 0, sizeof(Kov2CollDataElem));
        }
        else if (auto* collData = std::get_if<Kov2nlCollDataElem>(&m_collDataVector[index][0]))
        {
            memset(collData, 0, sizeof(Kov2nlCollDataElem));
        }
        else if (auto* collData = std::get_if<Kov3CollDataElem>(&m_collDataVector[index][0]))
        {
            memset(collData, 0, sizeof(Kov3CollDataElem));
        }
        return;
    }

    m_collDataVector[index].erase(m_collDataVector[index].begin() + 1, m_collDataVector[index].end());

    RecalculateCollIndexVector();
    goto REMOVEONE;
}


void JudgeView::RecalculateCollIndexVector() {
    UINT16 currentOffset = 0;
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    for (size_t i = 0; i < m_collDataVector.size(); ++i) {
        if (game.gameType == KOV1 || game.gameType == PGM2_TYPE2)
        {
            std::get<UINT16>(m_collIndexVector[i]) = (currentOffset << 4) | m_collDataVector[i].size();
            currentOffset += m_collDataVector[i].size();
        }
        else if (game.gameType == KOV2)
        {
            std::get<UINT32>(m_collIndexVector[i]) = currentOffset | m_collDataVector[i].size() << 16;
            currentOffset += m_collDataVector[i].size();
        }
        else if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1)
        {
            std::get<UINT32>(m_collIndexVector[i]) = currentOffset | m_collDataVector[i].size() << 12;
            currentOffset += m_collDataVector[i].size();
        }
    }
}


void JudgeView::on_k_ClearCurrentBtn_clicked()
{
    INT32 current = m_mainWindow->getCurrentSel();
    RemoveDataFromEnd(current);
    updateView(true);
}


void JudgeView::on_k_ClearAllBtn_clicked()
{
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    UINT16 index = 0x0000;
    UINT32 index2 = 0x00000000;
    for (auto& indexElem : m_collIndexVector) {
        if (auto* collAttr = std::get_if<UINT16>(&indexElem)) {
            if (game.gameType == KOV1 || game.gameType == PGM2_TYPE2)
            {
                *collAttr = (index << 4) + 1;
            }
            index++;
        }
        else if (auto* collAttr = std::get_if<UINT32>(&indexElem))
        {
            if (game.gameType == KOV2)
            {
                *collAttr = index2 | (1 << 16);
            }
            else if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1)
            {
                *collAttr = index2 | (1 << 12);
            }
            index2++;
        }
    }

    for (auto& dataElem : m_collDataVector) {
        if (dataElem.size() > 1)
        {
            dataElem.erase(dataElem.begin() + 1, dataElem.end());
        }
        if (auto* collData = std::get_if<Kov1CollDataElem>(&dataElem[0])) {
            memset(collData, 0, sizeof(Kov1CollDataElem));
        }
        else if (auto* collData = std::get_if<Kov2CollDataElem>(&dataElem[0]))
        {
            memset(collData, 0, sizeof(Kov2CollDataElem));
        }
        else if (auto* collData = std::get_if<Kov2nlCollDataElem>(&dataElem[0]))
        {
            memset(collData, 0, sizeof(Kov2nlCollDataElem));
        }
        else if (auto* collData = std::get_if<Kov3CollDataElem>(&dataElem[0]))
        {
            memset(collData, 0, sizeof(Kov3CollDataElem));
        }
    }
    updateView(true);
}

void JudgeView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QRect rect = ui->kImageWidget->rect();
        // 将窗口坐标转换为JudgeView的局部坐标
        QPoint globalPos = event->pos();
        QPoint localPos = ui->kImageWidget->mapFrom(this, globalPos);

        if (rect.contains(localPos)) {
            m_startPoint = localPos;
            m_isDrawing = true;
            m_currentPoint = localPos;
        }
    }
}

void JudgeView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QRect rect = ui->kImageWidget->rect();
        // 将窗口坐标转换为JudgeView的局部坐标
        QPoint globalPos = event->pos();
        QPoint localPos = ui->kImageWidget->mapFrom(this, globalPos);

        if (rect.contains(localPos)) {
            m_isDrawing = false;
            m_endPoint = localPos;
            ui->kImageWidget->resetDrawingRect();
            // 计算图像显示区域
            int new_width = qMin<int>(m_imageInfo.width, rect.width());
            int new_height = qMin<int>(m_imageInfo.height, rect.height());
            new_width *= m_zoom;
            new_height *= m_zoom;

            // 计算居中位置
            int centerX = rect.width() / 2;
            int centerY = rect.height() / 2;
            int startX = centerX - (new_width / 2);
            int startY = centerY - (new_height / 2);

            // 计算选择框范围
            int xmin = qMin(m_startPoint.x(), m_endPoint.x());
            int xmax = qMax(m_startPoint.x(), m_endPoint.x());
            int ymin = qMin(m_startPoint.y(), m_endPoint.y());
            int ymax = qMax(m_startPoint.y(), m_endPoint.y());

            if ((xmax - xmin) <= 0 || (ymax - ymin) <= 0) return;

            // 计算相对于图像的坐标
            int p1x = xmin - startX;
            int p1y = ymin - startY;

            qDebug() << QString("坐标: %1,%2 大小: %3,%4").arg(p1x).arg(p1y).arg(xmax - xmin).arg(ymax - ymin);

            GameDisplay game = m_mainWindow->getCurrentGameDisplay();
            int current = m_mainWindow->getCurrentSel();

            // 根据不同游戏类型创建不同的碰撞数据
            if (game.gameType == KOV1 || (m_mainWindow->isObjLooking && game.gameType == KOV2 && !m_mainWindow->isImagesLookObj)) {
                p1y = qMax(0, p1y);
                Kov1CollDataElem dataElem;
                dataElem.yAxis = (p1y / m_zoom) & 0xFF;
                dataElem.yHeight = ((ymax - ymin) / m_zoom) & 0xFF;
                dataElem.zHeight1 = 0x06;
                dataElem.collAttr1 = m_attackState;
                dataElem.xAxis = (p1x / m_zoom) & 0xFFFF;
                dataElem.collAttr2 = m_attackState;
                dataElem.zHeight2 = 0x06;
                dataElem.Width = (((xmax - xmin) / m_zoom) * 4) & 0xFFFF;
                InsertDataAtIndex(current, dataElem);
            }
            else if (game.gameType == PGM2_TYPE2) {
                Kov2nlCollDataElem dataElem;
                dataElem.yAxis = (p1y / m_zoom) & 0xFF;
                dataElem.yHeight = ((ymax - ymin) / m_zoom) & 0xFF;
                dataElem.zHeight1 = 0x06;
                dataElem.collAttr1 = m_attackState;
                dataElem.xAxis = (p1x / m_zoom) & 0xFFFF;
                dataElem.collAttr2 = m_attackState;
                dataElem.zHeight2 = 0x06;
                dataElem.Width = ((xmax - xmin) / m_zoom) & 0xFFFF;
                InsertDataAtIndex(current, dataElem);
            }
            else if (game.gameType == KOV2) {
                Kov2CollDataElem dataElem;
                dataElem.yAxis = (p1y / m_zoom) & 0xFFFF;
                dataElem.yHeight = ((ymax - ymin) / m_zoom) & 0xFFFF;
                dataElem.zHeight1 = 0x06;
                dataElem.collAttr1 = m_attackState;
                dataElem.xAxis = (p1x / m_zoom) & 0xFFFF;
                dataElem.collAttr2 = m_attackState;
                dataElem.zHeight2 = 0x06;
                dataElem.Width = ((xmax - xmin) / m_zoom) & 0xFFFF;
                dataElem.Reserved = 0;
                InsertDataAtIndex(current, dataElem);
            }
            else if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1) {
                Kov3CollDataElem dataElem;
                dataElem.yAxis = (p1y / m_zoom) & 0xFFFF;
                dataElem.yHeight = ((ymax - ymin) / m_zoom) & 0xFFFF;
                dataElem.zHeight1 = 0x06;
                dataElem.collAttr1 = m_attackState;
                dataElem.xAxis = (p1x / m_zoom) & 0xFFFF;
                dataElem.collAttr2 = m_attackState;
                dataElem.zHeight2 = 0x06;
                dataElem.Width = ((xmax - xmin) / m_zoom) & 0xFFFF;
                InsertDataAtIndex(current, dataElem);
            }

            updateView(true);
        }
    }
}

void JudgeView::mouseMoveEvent(QMouseEvent *event)
{
    QPoint localPos = ui->kImageWidget->mapFrom(this, event->pos());
    QString title = QString("判定计算器 X: %1 - Y: %2").arg(localPos.x()).arg(localPos.y());
    setWindowTitle(title);

    if (m_isDrawing) {
        m_currentPoint = localPos;

        int xmin = qMin(m_startPoint.x(), m_currentPoint.x());
        int xmax = qMax(m_startPoint.x(), m_currentPoint.x());
        int ymin = qMin(m_startPoint.y(), m_currentPoint.y());
        int ymax = qMax(m_startPoint.y(), m_currentPoint.y());

        QRect drawRect(QPoint(xmin, ymin), QPoint(xmax, ymax));
        ui->kImageWidget->setDrawingRect(drawRect);
    }
}

