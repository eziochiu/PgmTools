#include "pgmtool.h"
#include "ui_pgmtool.h"
#include <QCoreApplication>
#include <QDir>
#include <QString>
#include <QStandardPaths>
#include "Tools/StructType.h"
#include "Tools/configreader.h"
#include "FileCache.h"
#include <vector>
#include <cassert>
#include <cstdint>
#include <QStandardItem>
#include "imagelookup.h"
#include <QFileDialog>
#include <QDebug>


#pragma execution_character_set("utf-8")

void PGMTool::SetMonospaceFont()
{
    QFont plainFont;
    plainFont.setStyleHint(QFont::Monospace);
#ifdef Q_OS_MAC
    plainFont.setPointSize(10);  // 设置字体大小为10点
#else
    plainFont.setPointSize(8);  // 设置字体大小为8点
#endif
    plainFont.setFamily("Monospace");
    ui->kHexEdit->setFont(plainFont);
    ui->kPalInputEdit->setFont(plainFont);
    ui->kPicListControl->setFont(plainFont);
}

void PGMTool::setColumnWidth(GameDisplay &game)
{
    // 设置列宽
    ui->kPicListControl->setColumnWidth(0, 30);  // ID
    ui->kPicListControl->setColumnWidth(1, 45);  // ID_16进制
    ui->kPicListControl->setColumnWidth(2, 80); // 索引地址
    ui->kPicListControl->setColumnWidth(3, 80); // PROM地址
    ui->kPicListControl->setColumnWidth(4, 80); // BROM地址
    ui->kPicListControl->setColumnWidth(5, 80); // AROM地址
    ui->kPicListControl->setColumnWidth(6, 240); // 图片组数据
    if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1 || game.gameType == PGM2_TYPE2)
    {
        ui->kPicListControl->setColumnWidth(6, 420); // 图片组数据
    }
}

void PGMTool::GetDefaultBackgroundColor()
{
    QString systemDirectory = GetAppRootPath() + "Config.ini";
    ConfigReader configReader(systemDirectory);
    QColor bgColor = configReader.GetCustomBgColor();
    Cache::FileCache::GetInstance().defaultBackgroundColor = qRgb(bgColor.red(), bgColor.green(), bgColor.blue());
    QVector<QColor> colors = {bgColor};
    ui->defalutBgColorPicker->setColorButtonCount(1, 1,colors);

    connect(ui->defalutBgColorPicker, &ColorPickerCtrl::colorSelected, this, &PGMTool::defaultBackgroundSelected);

    connect(ui->colorPicker, &ColorPickerCtrl::colorSelected, this, &PGMTool::normalColorSelected);

    connect(ui->palButtonGroup, QOverload<int>::of(&QButtonGroup::idClicked), this, &PGMTool::OnRadioButtons);
    ui->palButtonGroup->addButton(ui->kPAL, 0);
    ui->palButtonGroup->addButton(ui->kACT, 1);
    ui->palButtonGroup->addButton(ui->kBIN, 2);
    m_PalType = PAL;
}

void PGMTool::defaultBackgroundSelected(const QColor &color, int index)
{
    QString systemDirectory = GetAppRootPath() + "Config.ini";
    ConfigReader configReader(systemDirectory);
    configReader.SetCustomBgColor(color);

    INT32 type = ui->m_gameList->currentIndex();
    GameDisplay game = m_gameList.at(type);
    Cache::FileCache::GetInstance().defaultBackgroundColor = qRgb(color.red(), color.green(), color.blue());
    if (game.gameType == GameType::PGM2 || game.gameType == GameType::PGM2_TYPE1 || game.gameType == GameType::PGM2_TYPE2) {
        ui->colorPicker->updateButtonColor(color, index);
        UINT16 value = RGBQUADToRGB555(qRgb(color.red(), color.green(), color.blue()));
        PalHexArray.at(index) = value;

        QString pal = VectorToHexStringV2(PalHexArray);
        ui->kPalInputEdit->setText(pal);
    }
    updateImageLookUpWindow(false);

}

void PGMTool::normalColorSelected(const QColor &color, int index)
{
    UINT16 value = RGBQUADToRGB555(qRgb(color.red(), color.green(), color.blue()));
    PalHexArray.at(index) = value;

    QString pal = VectorToHexStringV2(PalHexArray);
    ui->kPalInputEdit->setText(pal);
    INT32 type = ui->m_gameList->currentIndex();
    GameDisplay game = m_gameList.at(type);
    if ((game.gameType == GameType::PGM2 || game.gameType == GameType::PGM2_TYPE1 || game.gameType == GameType::PGM2_TYPE2) && index == 0) {
        Cache::FileCache::GetInstance().defaultBackgroundColor = qRgb(color.red(), color.green(), color.blue());
        ui->defalutBgColorPicker->updateButtonColor(color, index);
        UINT16 value = RGBQUADToRGB555(qRgb(color.red(), color.green(), color.blue()));
        PalHexArray.at(index) = value;
        QString pal = VectorToHexStringV2(PalHexArray);
        ui->kPalInputEdit->setText(pal);
    } else {
        updateImageLookUpWindow(false);
    }
}

PGMTool::PGMTool(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::PGMTool)
    , m_currentPromAddr(0)
    , m_currentBromAddr(0)
    , m_currentAromAddr(0)
{
    ui->setupUi(this);
    setupKeyboardEvents();
    SetMonospaceFont();
    GetGameConfigPath(true);
    GetDefaultBackgroundColor();
    INT32 index = ui->m_gameList->currentIndex();
    ui->m_charactersList->setCurrentIndex(0);
    if (index == -1)
    {
        Utils::showMessageBox("错误", "找不到配置文件！");
        this->setEnabled(false);
        return;
    }
    GameDisplay game = m_gameList.at(index);
    loadGameData(game);
    ReadCharData(index, 0);

    contextMenu = new QMenu(this);
    replaceImageAction = new QAction("替换当前图片", this);
    contextMenu->addAction(replaceImageAction);

    // 连接信号槽
    connect(replaceImageAction, &QAction::triggered, this, &PGMTool::handleReplaceImage);
}

PGMTool::~PGMTool()
{
    delete ui;
    if (imageLook) {
        delete imageLook;
    }
    if (coordinateDialog) {
        delete coordinateDialog;
    }
    if (pedr) {
        delete pedr;
    }
    if (judgeView)
    {
        delete judgeView;
    }
    if (imageAdd)
    {
        delete imageAdd;
    }
    if (contextMenu)
    {
        delete contextMenu;
    }

    if (repleaceImage)
    {
        delete repleaceImage;
    }
}

void PGMTool::GetGameConfigPath(bool refresh)
{
    if (refresh)
    {
        ui->m_gameList->clear();
        ui->m_charactersList->clear();
        AddIniFilesToListBox();
        GetTopIniConfig();
    }
}

void PGMTool::GetTopIniConfig()
{
    QString systemDirectory = GetAppRootPath() + "Config.ini";
    qDebug("%s",qPrintable(systemDirectory));
    ConfigReader configReader(systemDirectory);
    QString lastSyetem = configReader.GetLastSystem();

    QString lastObjAddr = configReader.GetLastObjAddr();
    ui->kF015LookBtn->setText(lastObjAddr);
    QString lastImagePackAddr = configReader.GetLastImagePackAddr();
    ui->kImageLookEdit->setText(lastImagePackAddr);

    QString lastIRoleAddr = configReader.GetLastRoleAddr();
    ui->RoroLinEdit->setText(lastIRoleAddr);

    QString subSystemDirectory = GetAppRootPath() + ("Configs/") + lastSyetem + ".ini";
    ConfigReader subConfigReader(subSystemDirectory);
    QString gameName = subConfigReader.getGameName();
    int nIndex = ui->m_gameList->findText(gameName);
    if (nIndex == -1) {
        nIndex = 0;
    }
    ui->m_gameList->setCurrentIndex(nIndex);

    subConfigReader.loadCharacters(subSystemDirectory, "character");
    QList<RoleDisplay> characters = subConfigReader.getCharacters();
    m_roleList.clear();
    m_roleList.reserve(characters.size()); // 预分配内存以提高性能
    for (const auto& role : characters) {
        ui->m_charactersList->addItem(role.charName);
        m_roleList.push_back(role);
    }
}

void PGMTool::InsertDataIntoListCtrl()
{
    INT32 index = ui->m_gameList->currentIndex();
    // 清空所有数据
    ui->kPicListControl->setRowCount(0);
    GameDisplay game = m_gameList.at(index);
    std::string bromPath(game.bromPath.toStdString());
    std::vector<uint8_t> brom = Cache::FileCache::GetInstance().GetBromHandle();
    BOOL bIsMoreThan16_32MB = (brom.size() <= 0x2000000 && brom.size() > 0x1000000);
    BOOL bIsMoreThan32MB = (brom.size() > 0x2000000);


    for (UINT32 i = 0; i < m_imageList.size(); ++i) {

        UINT32 orginBromPtr = 0;
        INT32 bromAddr = 0;
        INT32 aromAddress = 0;
        QString fixString;
        if (const Kov1_ImgList* data = std::get_if<Kov1_ImgList>(&m_imageList[i])) {
            orginBromPtr = data->BromPtr;
            fixString = QString("%1%2%3%4")
                            .arg(Swap32(orginBromPtr), 8, 16, QChar('0'))
                            .arg(data->height, 2, 16, QChar('0'))
                            .arg(data->width, 2, 16, QChar('0'))
                            .arg(data->Fix00, 8, 16, QChar('0'));
        }
        else if (const Kov2_ImgList* data = std::get_if<Kov2_ImgList>(&m_imageList[i])) {
            orginBromPtr = data->BromPtr;
            fixString = QString("%1%2%3%4")
                            .arg(Swap32(orginBromPtr), 8, 16, QChar('0'))
                            .arg(data->height, 2, 16, QChar('0'))
                            .arg(data->width, 2, 16, QChar('0'))
                            .arg(data->Fix00, 4, 16, QChar('0'));
        }
        else if (const PGM2_Image_List* data = std::get_if<PGM2_Image_List>(&m_imageList[i])) {
            orginBromPtr = bromAddr = data->bm_start;
            aromAddress = data->cg_start;
            fixString = QString("%1%2%3%4%5")
                            .arg(data->pic_wh, 8, 16, QChar('0'))
                            .arg(data->bm_start, 8, 16, QChar('0'))
                            .arg(data->bm_end, 8, 16, QChar('0'))
                            .arg(data->cg_start, 8, 16, QChar('0'))
                            .arg(data->cg_end, 8, 16, QChar('0'));
        }

        qint32 promAddress = 0;
        if (const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack)) {
            promAddress = KOVSWAP(pack->ImgListPtr) + 10 * i;
        }
        else if (const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack)) {
            promAddress = PGM2ADDRESS(pack->ImgListPtr) + 20 * i;
        }

        if (isObjLooking)
        {
            if (const auto* kovObj = std::get_if<PGM1_OBJ>(&objs)) {
                base_index=KOVSWAPNOADDR(kovObj->Base_Index);
                bromAddr = (((KOVSWAPNOADDR(orginBromPtr)) & 0xFFFFFF) + KOVSWAPNOADDR(kovObj->Base_Index));
            }
        }
        else {
            if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&character)) {
                base_index=KOVSWAPNOADDR(kovRole->Base_Index);
                bromAddr = (((KOVSWAPNOADDR(orginBromPtr)) & 0xFFFFFF) + KOVSWAPNOADDR(kovRole->Base_Index));
            }
            else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&character)) {
                base_index=KOVSWAPNOADDR(kovRole->Base_Index);
                bromAddr = (((KOVSWAPNOADDR(orginBromPtr)) & 0xFFFFFF) + KOVSWAPNOADDR(kovRole->Base_Index));
            }
        }

        if (game.gameType == KOV1 || game.gameType == KOV2)
        {
            bromAddr&=0x7fffff;
            bool b1=0,b2=0;
            if (((KOVSWAPNOADDR(orginBromPtr) >> 24) & 0x80 || (KOVSWAPNOADDR(orginBromPtr) >> 16) & 0x80) && bromAddr < 0x0800000)
            {
                //bromAddr += 0x0800000;
                b1=1;
            }
            if(StringToUintab("0x"+fixString.mid(5*2,2))&0x80)
            {
                b2=1;
            }

            bromAddr&=0x7fffff;
            if(1==b1&&0==b2)
            {
                bromAddr+=0x800000*1;
            }
            else if(0==b1&&1==b2)
            {
                bromAddr+=0x800000*2;
            }
            else if(1==b1&&1==b2)
            {
                bromAddr+=0x800000*3;
            }
            //qDebug("2:b1=%u,b2=%u",b1,b2);


            if (((KOVSWAPNOADDR(orginBromPtr) >> 16) & 0xFF) == 0x7F) {
                if ((bIsMoreThan16_32MB)) {
                    if ((brom[((bromAddr & 0xffff) << 3) + 0x1000000] == 0xEF) && (brom[((bromAddr & 0xffff) << 3) + 0x1000001] == 0xBE) && (brom[((bromAddr & 0xffff) << 3) + 0x1000002] == 0xAD) && (brom[((bromAddr & 0xffff) << 3) + 0x1000003] == 0xDE))
                    {
                        int oboff = bromAddr;
                        bromAddr = (brom[((oboff & 0xffff) << 3) + 0x1000004] << 0) | (brom[((oboff & 0xffff) << 3) + 0x1000005] << 8) | (brom[((oboff & 0xffff) << 3) + 0x1000006] << 16) | (brom[((oboff & 0xffff) << 3) + 0x1000007] << 24);
                    }
                }
                else if ((bIsMoreThan32MB)) {
                    if ((brom[((bromAddr & 0xffff) << 3) + 0x2000000] == 0xBF) && (brom[((bromAddr & 0xffff) << 3) + 0x2000001] == 0xDE) && (brom[((bromAddr & 0xffff) << 3) + 0x2000002] == 0xAE) && (brom[((bromAddr & 0xffff) << 3) + 0x2000003] == 0xED))
                    {
                        int oboff = bromAddr;
                        bromAddr = (brom[((oboff & 0xffff) << 3) + 0x2000004] << 0) | (brom[((oboff & 0xffff) << 3) + 0x2000005] << 8) | (brom[((oboff & 0xffff) << 3) + 0x2000006] << 16) | (brom[((oboff & 0xffff) << 3) + 0x2000007] << 24);
                    }
                }
            }

            bromAddr <<= 1;

            aromAddress = ReadAddressFromBinFile(game.bromPath, bromAddr, false);
            aromAddress >>= 1;
        }

        int row = ui->kPicListControl->rowCount();
        ui->kPicListControl->insertRow(row);

        QTableWidgetItem *item = new QTableWidgetItem(QString::number(i));
        item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);//文本居左
        ui->kPicListControl->setItem(row, 0, item);


        item = new QTableWidgetItem(QString::number(i,16).toUpper());
        item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);//文本居左
        ui->kPicListControl->setItem(row, 1, item);

        item = new QTableWidgetItem(QString::number(orginBromPtr & 0xFFFFFF, 16).toUpper());
        item->setTextAlignment(Qt::AlignCenter);//文本居左
        ui->kPicListControl->setItem(row, 2, item);

        item = new QTableWidgetItem(QString::number(promAddress, 16).toUpper());
        item->setTextAlignment(Qt::AlignCenter);//文本居左
        ui->kPicListControl->setItem(row, 3, item);

        item = new QTableWidgetItem(QString::number(bromAddr, 16).toUpper());
        item->setTextAlignment(Qt::AlignCenter);//文本居左
        ui->kPicListControl->setItem(row, 4, item);

        item = new QTableWidgetItem(QString::number(aromAddress/2, 16).toUpper());
        item->setTextAlignment(Qt::AlignCenter);//文本居左
        ui->kPicListControl->setItem(row, 5, item);

        item = new QTableWidgetItem(convertStringWithSpace(fixString));
        item->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);//文本居左
        ui->kPicListControl->setItem(row, 6, item);
    }
    setColumnWidth(game);
    if (ui->kPicListControl->rowCount() > 0) {
        ui->kPicListControl->selectRow(0);
        updateCurrentImageAddresses(0);
    } else {
        m_currentPromAddr = 0;
        m_currentBromAddr = 0;
        m_currentAromAddr = 0;
    }
}

void PGMTool::AddIniFilesToListBox()
{
    // TODO: 在此添加控件通知处理程序代码
    m_gameList.clear();
    QString directory = GetAppRootPath();
    QtFileFinder finder(directory + "/Configs", "*.ini");
    std::vector<GameDisplay> games;
    while (finder.FindNextFile())
    {
        // 获取文件
        QString fileName = finder.GetFileName();
        QString systemDirectory = directory + ("Configs/") + fileName;
        ConfigReader configReader(systemDirectory);
        QString systemName = fileName;
        systemName.replace((".ini"), (""));
        QString romsDirectory = directory + ("Roms/") + systemName + ("/");
        QString gameName = configReader.getGameName();
        QString gameType = configReader.getGameType();

        QString promPath = romsDirectory + configReader.getProm();
        QString bromPath = romsDirectory + configReader.getBrom();
        QString aromPath = romsDirectory + configReader.getArom();
        QString tromPath = romsDirectory + configReader.getTrom();
        QString textPath = romsDirectory + configReader.getTextrom();
        QString mromPath = romsDirectory + configReader.getMrom();
        QString armRomPath =  romsDirectory + configReader.getExArm();
        QString armRomPath2 = romsDirectory + configReader.getArm();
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
        games.push_back({ systemName, gameName, type, promPath, bromPath, aromPath, tromPath, mromPath, textPath, armRomPath, armRomPath2 });
    }
    m_gameList = games;
    for (const auto& game : games) {
        ui->m_gameList->addItem(game.gameName);
    }
}

QString PGMTool::GetAppRootPath()
{
    QString appPath = QCoreApplication::applicationDirPath();
    QDir appDir(appPath);

#ifdef Q_OS_MAC
#ifdef QT_DEBUG
    if (appDir.cdUp() && appDir.cdUp() && appDir.cdUp()) {
        return appDir.absolutePath() + "/";
    }
#else
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/PGMTool/";
#endif
#else
    // Windows 和其他平台保持原样
    if (appDir.exists()) {
        return appPath + "/";
    }
#endif

    return "";
}

bool PGMTool::loadGameData(const GameDisplay& game) {
    auto& fileCache = Cache::FileCache::GetInstance();
    fileCache.ClearGameHandles();

    auto showError = [](const QString& message) {
        Utils::showMessageBox("错误", message);
        return false;
    };

    // 加载 BROM 文件
    auto bromData = fileCache.ReadFile(game.bromPath);
    if (bromData.empty()) {
        this->setEnabled(false);
        return showError("无法打开brom！");
    }

    // 加载 AROM 文件
    auto aromData = fileCache.ReadFile(game.aromPath);
    if (aromData.empty()) {
        this->setEnabled(false);
        return showError("无法打开arom！");
    }

    // 加载 PROM 文件
    auto promData = fileCache.ReadFile(game.promPath);
    if (promData.empty()) {
        this->setEnabled(false);
        return showError("无法打开prom！");
    }

    // 设置游戏句柄
    fileCache.SetGameHandles(std::move(bromData), std::move(aromData), std::move(promData));
    return true;
}

void PGMTool::on_m_gameList_activated(int index)
{
    DLog("%d", index);
    GameDisplay game = m_gameList.at(index);
    QString strSelectedText = game.systemName;
    QString configFilePath = GetAppRootPath() + "Config.ini";
    ConfigReader configReader(configFilePath);
    configReader.setLastSystem(strSelectedText);
    loadGameData(game);
    if (index != -1)
    {
        ResetData(true, 0);
        if(imageAdd) {
            imageAdd->setupUI();
        }
    }
}

void PGMTool::on_m_charactersList_activated(int index)
{
    ResetData(false, index);
}

void PGMTool::ResetData(bool refresh, INT32 charIndex) {
    ui->colorPicker->refreshColorSwitchSelected(-1);
    ui->kPrePalBtn->setEnabled(false);
    ui->kNextPalBtn->setEnabled(true);
    isObjLooking = false;
    INT32 index = ui->m_gameList->currentIndex();
    ui->m_gameList->setCurrentIndex(index);
    GetGameConfigPath(refresh);
    ReadCharData(index, charIndex);
    if (refresh)
    {
        ui->m_charactersList->setCurrentIndex(0);
    }
    updateImageLookUpWindow(true);
}

void PGMTool::GetPalStringFromArray(const QString& filePath, INT32 palAddr, GameType gameType)
{
    // TODO: 在此添加控件通知处理程序代码
    PalHexArray.clear();
    INT count = 32;
    if (gameType == KOV1 || gameType == KOV2)
    {
        PalHexArray = ReadBinaryData(filePath, palAddr, 0x40);
    }
    else if (gameType == PGM2 || gameType == PGM2_TYPE1 || gameType == PGM2_TYPE2) {
        count = 64;
        std::vector<UINT32> tempPalArray = ReadDwordBinaryData(filePath, palAddr, 0x100);
        PalHexArray = ConvertABGRToRGB555(tempPalArray);
        UINT16 value = RGBQUADToRGB555(Cache::FileCache::GetInstance().defaultBackgroundColor);
        if (PalHexArray.size())
        {
            PalHexArray.at(0) = value;
        }
    }
    ui->colorPicker->setColorButtonCount(count, 16, PalHexToQColor(PalHexArray));
    PalHexArrayCopy = PalHexArray;
    QString pal = VectorToHexStringV2(PalHexArray);
    ui->kPalInputEdit->setText(pal);
}

void PGMTool::ReadCharData(INT32 gameIndex, INT32 charIndex, INT32 fromInput) {
    GameDisplay game = m_gameList.at(gameIndex);
    setWindowTitle(tr("PGMTool") + " " + game.gameName);
    RoleDisplay role;
    if (fromInput != -1) {
        role.charName = "人物";
        role.charAddr = fromInput;
        role.palCount = 0;
        role.WpCount = 0;
        role.roleOrgin = 0;
        role.roleJudgeIndex = 0;
        role.roleJudgeData = 0;
    } else {
        role = m_roleList.at(charIndex);
    }
    QString Pic_Array;
    QString Pal_Array;
    INT32 tempPal = 0;
    INT32 imageCount = 0;
    ui->kPrePalBtn->setEnabled(false);
    bool openfile = ReadRoleAsVariant(game.promPath, role.charAddr, character, game.gameType);

    if (!openfile)
    {
        Utils::showMessageBox("错误", "无法打开prom！");
        this->setEnabled(false);
        return;
    }

    if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&character)) {
        Pic_Array = QString("%1").arg(role.charAddr, 0, 16);
        Pal_Array = QString("%1").arg(KOVSWAP(kovRole->Pal_Array), 0, 16);
        ReadImagePackAsVariant(game.promPath, KOVSWAP(kovRole->Pic_Array), imagePack, game.gameType);
        const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
        imageCount = pack->ImgCnt - 1;
        m_imageList.clear();
        ReadImageDataWithVariant(game.promPath, KOVSWAP(pack->ImgListPtr), m_imageList, pack->ImgCnt, game.gameType);
        imageCoordinate.clear();
        ReadCoordinateDataWithVariant(game.promPath, KOVSWAP(kovRole->Origin_Array), imageCoordinate, pack->ImgCnt, game.gameType);
        tempPal = KOVSWAP(ReadAddressFromBinFile(game.promPath, KOVSWAP(kovRole->Pal_Array), false));
    }
    else if (auto* kovRole = std::get_if<KOV2_Role_Struc>(&character)) {
        Pic_Array = QString("%1").arg(role.charAddr, 0, 16);
        Pal_Array = QString("%1").arg(KOVSWAP(kovRole->Pal_Array), 0, 16);
        ReadImagePackAsVariant(game.promPath, KOVSWAP(kovRole->Pic_Array), imagePack, game.gameType);
        const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
        imageCount = pack->ImgCnt - 1;
        m_imageList.clear();
        ReadImageDataWithVariant(game.promPath, KOVSWAP(pack->ImgListPtr), m_imageList, pack->ImgCnt, game.gameType);
        imageCoordinate.clear();
        kovRole->Coll_Index_Array = role.roleJudgeIndex;
        kovRole->Coll_Data_Array = role.roleJudgeData;
        int coordinateAddr = role.roleOrgin;
        if (coordinateAddr != 0)
        {
            ReadCoordinateDataWithVariant(game.internalArmPath, coordinateAddr, imageCoordinate, pack->ImgCnt, game.gameType);
        }
        else {
            imageCoordinate.resize(imageCount);
        }
        tempPal = KOVSWAP(ReadAddressFromBinFile(game.promPath, KOVSWAP(kovRole->Pal_Array), false));
    }
    else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&character)) {
        Pic_Array = QString("%1").arg(role.charAddr, 0, 16);
        Pal_Array = QString("%1").arg(PGM2ADDRESS(kovRole->Pal_Array), 0, 16);
        ReadImagePackAsVariant(game.promPath, PGM2ADDRESS(kovRole->Pic_Array), imagePack, game.gameType);
        const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
        imageCount = pack->ImgCnt - 1;
        m_imageList.clear();
        ReadImageDataWithVariant(game.promPath, PGM2ADDRESS(pack->ImgListPtr), m_imageList, pack->ImgCnt, game.gameType);
        imageCoordinate.clear();
        ReadCoordinateDataWithVariant(game.promPath, PGM2ADDRESS(kovRole->Origin_Array), imageCoordinate, pack->ImgCnt, game.gameType);
        tempPal = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, PGM2ADDRESS(kovRole->Pal_Array), false));
    }
    else if (const auto* kovRole = std::get_if<PGM2Role>(&character)) {
        Pic_Array = QString("%1").arg(role.charAddr, 0, 16);
        int PalCount = game.gameType == PGM2_TYPE1 ? (role.palCount + 1) : 16;
        tempPal = PGM2ADDRESS(kovRole->pPalTbl) + (fromInput != -1 ? 0 : kovRole->OrgWeaponId) * PalCount;
        tempPal = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, tempPal, false));
        Pal_Array = QString("%1").arg(tempPal, 0, 16);
        ReadImagePackAsVariant(game.promPath, PGM2ADDRESS(kovRole->pImageTbl), imagePack, game.gameType);
        const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
        imageCount = pack->ImgCnt - 1;
        m_imageList.clear();
        ReadImageDataWithVariant(game.promPath, PGM2ADDRESS(pack->ImgListPtr), m_imageList, pack->ImgCnt, game.gameType);
        imageCoordinate.clear();
        ReadCoordinateDataWithVariant(game.promPath, PGM2ADDRESS(kovRole->pImageAxisTbl), imageCoordinate, pack->ImgCnt, game.gameType);
    }

    InsertDataIntoListCtrl();
    GetPalStringFromArray(game.promPath, tempPal, game.gameType);
    QString tips = QString("图片组数据: 0/%1").arg(imageCount - 1);
    ui->kPicStatic->setText(tips);
    ui->k_picAddrEdit->setText(Pic_Array.toUpper());
    ui->k_palAddrEdit->setText(Pal_Array.toUpper());
}

void PGMTool::closeEvent(QCloseEvent *event)
{
    QMessageBox::StandardButton reply = QMessageBox::information(
        this,
        "提示",
        "确定要退出吗？",
        QMessageBox::Yes | QMessageBox::No
    );

    if (reply == QMessageBox::Yes) {
        event->accept();
    } else {
        event->ignore();
    }
}

void PGMTool::on_kPicListControl_itemClicked(QTableWidgetItem *item)
{
    QString tips = QString("图片组数据: %1/%2").arg(item->row()).arg(ui->kPicListControl->rowCount() - 1);
    ui->kPicStatic->setText(tips);
    
    // 更新当前选中图片的地址信息
    updateCurrentImageAddresses(item->row());
    
    updateImageLookUpWindow(false);
}

void PGMTool::updateCurrentImageAddresses(int row)
{
    if (row < 0 || row >= ui->kPicListControl->rowCount()) {
        return;
    }
    
    // 从表格中获取地址信息
    bool ok;
    m_currentPromAddr = ui->kPicListControl->item(row, 3)->text().toUInt(&ok, 16);
    m_currentBromAddr = ui->kPicListControl->item(row, 4)->text().toUInt(&ok, 16);
    m_currentAromAddr = ui->kPicListControl->item(row, 5)->text().toUInt(&ok, 16);
    
    qDebug() << "当前图片地址更新 - PROM:" << QString::number(m_currentPromAddr, 16).toUpper()
             << "BROM:" << QString::number(m_currentBromAddr, 16).toUpper()
             << "AROM:" << QString::number(m_currentAromAddr, 16).toUpper();
}

void PGMTool::on_pushButton_clicked()
{
    DialogManager::showDialog(imageLook, "图片查看器", this);
}

void PGMTool::updateImageLookUpWindow(bool resetWeapon)
{
    if (imageLook) {
        if (resetWeapon) {
            imageLook->currentWeaponIndex = 0;
        }

        imageLook->OnUpdateView();
    }
    if (coordinateDialog) {
        coordinateDialog->OnUpdateView(resetWeapon);
    }

    if (judgeView) {
        judgeView->OnUpdateView(resetWeapon);
    }
}

INT32 PGMTool::getCurrentSel() const {
    return ui->kPicListControl->currentRow();
}

GameDisplay PGMTool::getCurrentGameDisplay() const {
    size_t index = ui->m_gameList->currentIndex();
    if (index >= 0 && index < m_gameList.size()) {
        return m_gameList.at(index);
    }
    return GameDisplay();
}

RoleDisplay PGMTool::getCurrentRoleDisplay() const {
    size_t index = ui->m_charactersList->currentIndex();
    if (index >= 0 && index < m_roleList.size()) {
        return m_roleList.at(index);
    }
    return RoleDisplay();
}

const Kov_Imgs& PGMTool::getCurrentImageList() const {
    static const Kov_Imgs defaultImages;
    size_t currentSelect = ui->kPicListControl->currentRow();
    if (currentSelect >= 0 && currentSelect < m_imageList.size()) {
        return m_imageList[currentSelect];
    }
    return defaultImages;
}

const Kov_Coordinate& PGMTool::getCurrentCoordinateList() const {
    static const Kov_Coordinate defaultCoordinate;
    size_t currentSelect = ui->kPicListControl->currentRow();
    if (currentSelect >= 0 && currentSelect < m_imageList.size()) {
        return imageCoordinate[currentSelect];
    }
    return defaultCoordinate;
}

void PGMTool::OnRadioButtons(UINT nID)
{
    m_PalType = static_cast<PalType>(nID);
    printf("pal类型为：%d", m_PalType);
}

void PGMTool::on_pushButton_8_clicked()
{
    PalHexArray = PalHexArrayCopy;
    QString pal = VectorToHexStringV2(PalHexArray);
    ui->colorPicker->refreshColorPalette(PalHexToQColor(PalHexArrayCopy));
    ui->kPalInputEdit->setText(pal);
    updateImageLookUpWindow(false);
}

void PGMTool::ImportPalFile()
{
    QString fileType;
    QString fileName;
    QString fileFormat;

    switch (m_PalType)
    {
    case PAL:
        fileType = "pal";
        fileName = "色盘.pal";
        fileFormat = "文本文件 (*.pal);;所有文件 (*.*)";
        break;
    case ACT:
        fileType = "act";
        fileName = "色盘.act";
        fileFormat = "文本文件 (*.act);;所有文件 (*.*)";
        break;
    case ROM:
        fileType = "rom";
        fileName = "色盘.rom";
        fileFormat = "文本文件 (*.rom);;所有文件 (*.*)";
        break;
    default:
        Q_ASSERT(false); // 未知类型
        return;
    }

    QString filePath = QFileDialog::getOpenFileName(
        this,
        "选择文件",
        GetAppRootPath(),
        fileFormat
        );

    if (!filePath.isEmpty())
    {
        try
        {
            int count = 32;
            GameDisplay game = getCurrentGameDisplay();
            if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1 || game.gameType == PGM2_TYPE2)
            {
                count = 64;
            }

            std::vector<uint16_t> usPalette;
            switch (m_PalType)
            {
            case PAL:
                usPalette = ReadPGM1Pal2RomHex(filePath, count);
                break;
            case ACT:
                usPalette = ReadPGM1Act2RomHex(filePath, count);
                break;
            case ROM:
                usPalette = ReadFileToVector16(filePath);
                break;
            }

            PalHexArray = usPalette;
            QString pal = VectorToHexStringV2(PalHexArray); // 假设你已经有了这个函数的Qt版本
            ui->colorPicker->refreshColorPalette(PalHexToQColor(PalHexArray));
            ui->kPalInputEdit->setText(pal);
            updateImageLookUpWindow(false);
        }
        catch (const std::exception& e)
        {
            Utils::showMessageBox("错误", e.what());
        }
    }
}

void PGMTool::OutportPalFile()
{
    QString fileType;
    QString fileName;
    QString fileFormat;

    switch (m_PalType)
    {
    case PAL:
        fileType = "pal";
        fileName = "色盘.pal";
        fileFormat = "文本文件 (*.pal);;所有文件 (*.*)";
        break;
    case ACT:
        fileType = "act";
        fileName = "色盘.act";
        fileFormat = "文本文件 (*.act);;所有文件 (*.*)";
        break;
    case ROM:
        fileType = "rom";
        fileName = "色盘.rom";
        fileFormat = "文本文件 (*.rom);;所有文件 (*.*)";
        break;
    default:
        Q_ASSERT(false); // 未知类型
        return;
    }

    QString filePath = QFileDialog::getSaveFileName(
        this,
        "保存文件",
        GetAppRootPath() + "/" + fileName,
        fileFormat
        );

    if (!filePath.isEmpty())
    {
        try
        {
            std::vector<uint8_t> Pals = ConvertToUint8Vector(PalHexArray);

            switch (m_PalType)
            {
            case PAL:
                WriteRgb555toPalFile(filePath, Pals);
                break;
            case ACT:
                WriteRgb555toActFile(filePath, Pals);
                break;
            case ROM: {
                QFile file(filePath);
                if (!file.open(QIODevice::WriteOnly))
                {
                    throw std::runtime_error("无法打开文件进行写入");
                }
                file.write(reinterpret_cast<const char*>(PalHexArray.data()),
                           PalHexArray.size() * 2);
                file.close();
                break;
            }
            }

            Utils::showMessageBox("信息", "成功转换!");
        }
        catch (const std::exception& e)
        {
            Utils::showMessageBox("错误", e.what());
        }
    }
}


// 辅助结构体，用于 std::visit
template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

void PGMTool::WritePalHex()
{
    QMessageBox::StandardButton reply = Utils::showQuestionMessageBox("确认","是否继续？");

    if (reply == QMessageBox::Ok)
    {
        GameDisplay game = getCurrentGameDisplay();
        QString strDataInput = ui->kPalInputEdit->toPlainText();

        // 移除所有空格和换行符
        strDataInput.remove(' ');
        strDataInput.remove('\n');
        strDataInput.remove('\r');

        std::vector<uint8_t> palData = HexQStringToVector(strDataInput);
        int32_t PalIndex = 0;
        int32_t realAddr = 0;
        bool success = false;
        bool support = true;

        // 使用 std::visit 来替代 std::get_if
        success = std::visit(overloaded{
                                 [&](const KOV1_Role_Struc& kovRole) {
                                     PalIndex = KOVSWAP(kovRole.Pal_Array) + CurrentPalIndex * 4;
                                     realAddr = KOVSWAP(ReadAddressFromBinFile(game.promPath, PalIndex, false));
                                     return WriteVectorToFile(game.promPath, palData, realAddr);
                                 },
                                 [&](const KOV2_Role_Struc& kovRole) {
                                     PalIndex = KOVSWAP(kovRole.Pal_Array) + CurrentPalIndex * 4;
                                     realAddr = KOVSWAP(ReadAddressFromBinFile(game.promPath, PalIndex, false));
                                     return WriteVectorToFile(game.promPath, palData, realAddr);
                                 },
                                 [&](const auto&) {
                                     support = false;
                                     return true;
                                 }
                             }, character);

        if (success)
        {
            if (support)
            {
                Utils::showMessageBox("提示", "色表写入成功！", QMessageBox::Information);
            }
            else
            {
                Utils::showMessageBox("提示", "暂不支持写入！", QMessageBox::Information);
            }
        }
        else
        {
            Utils::showMessageBox("错误", "写入失败！");
        }
    }
}

void PGMTool::on_pushButton_7_clicked()
{
    ImportPalFile();
}


void PGMTool::on_pushButton_9_clicked()
{
    OutportPalFile();
}


void PGMTool::on_pushButton_6_clicked()
{
    WritePalHex();
}

void PGMTool::NextPal()
{
    INT32 sel = ui->m_charactersList->currentIndex();
    RoleDisplay role = getCurrentRoleDisplay();
    CurrentPalIndex++;
    if (CurrentPalIndex >= role.palCount)
    {
        CurrentPalIndex = (role.palCount - 1);
        ui->kNextPalBtn->setEnabled(false);
        return;
    }
    ui->kPrePalBtn->setEnabled(true);
    ui->kNextPalBtn->setEnabled(true);
    GameDisplay game = getCurrentGameDisplay();
    INT32 PalIndex = 0;
    INT32 tempPal = 0;
    if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&character)) {
        PalIndex = KOVSWAP(kovRole->Pal_Array) + CurrentPalIndex * 4;
        tempPal = KOVSWAP(ReadAddressFromBinFile(game.promPath, PalIndex, false));
    }
    else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&character)) {
        PalIndex = KOVSWAP(kovRole->Pal_Array) + CurrentPalIndex * 4;
        tempPal = KOVSWAP(ReadAddressFromBinFile(game.promPath, PalIndex, false));
    }
    else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&character)) {
        PalIndex = PGM2ADDRESS(kovRole->Pal_Array) + CurrentPalIndex * 4;
        tempPal = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, PalIndex, false));
    }
    else if (const auto* kovRole = std::get_if<PGM2Role>(&character)) {
        RoleDisplay role = getCurrentRoleDisplay();
        INT PalCount = game.gameType == PGM2_TYPE1 ? (role.palCount + 1) : 16;
        tempPal = PGM2ADDRESS(kovRole->pPalTbl) + kovRole->OrgWeaponId * PalCount + CurrentPalIndex * 4;
        tempPal = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, tempPal, false));
    }
    GetPalStringFromArray(game.promPath, tempPal, game.gameType);
    updateImageLookUpWindow(false);
}


void PGMTool::PreviousPal()
{
    // TODO: 在此添加控件通知处理程序代码

    CurrentPalIndex--;
    if (CurrentPalIndex < 0)
    {

        CurrentPalIndex = 0;
        ui->kPrePalBtn->setEnabled(false);
        return;
    }
    ui->kPrePalBtn->setEnabled(true);
    ui->kNextPalBtn->setEnabled(true);
    GameDisplay game = getCurrentGameDisplay();
    INT32 PalIndex = 0;
    INT32 tempPal = 0;
    if (const auto* kovRole = std::get_if<KOV1_Role_Struc>(&character)) {
        PalIndex = KOVSWAP(kovRole->Pal_Array) + CurrentPalIndex * 4;
        tempPal = KOVSWAP(ReadAddressFromBinFile(game.promPath, PalIndex, false));
    }
    else if (const auto* kovRole = std::get_if<KOV2_Role_Struc>(&character)) {
        PalIndex = KOVSWAP(kovRole->Pal_Array) + CurrentPalIndex * 4;
        tempPal = KOVSWAP(ReadAddressFromBinFile(game.promPath, PalIndex, false));
    }
    else if (const auto* kovRole = std::get_if<KOV2nl_Role_Struc>(&character)) {
        PalIndex = PGM2ADDRESS(kovRole->Pal_Array) + CurrentPalIndex * 4;
        tempPal = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, PalIndex, false));
    }
    else if (const auto* kovRole = std::get_if<PGM2Role>(&character)) {
        RoleDisplay role = getCurrentRoleDisplay();
        INT PalCount = game.gameType == PGM2_TYPE1 ? (role.palCount + 1) : 16;
        tempPal = PGM2ADDRESS(kovRole->pPalTbl) + kovRole->OrgWeaponId * PalCount + CurrentPalIndex * 4;
        tempPal = PGM2ADDRESS(ReadAddressFromBinFile(game.promPath, tempPal, false));
    }

    GetPalStringFromArray(game.promPath, tempPal, game.gameType);
    updateImageLookUpWindow(false);
}


void PGMTool::on_kPrePalBtn_clicked()
{
    PreviousPal();
}


void PGMTool::on_kNextPalBtn_clicked()
{
    NextPal();
}

void PGMTool::on_pushButton_4_clicked()
{
    GameDisplay game = getCurrentGameDisplay();
    QString strDataInput = ui->kPalInputEdit->toPlainText();

    // 移除所有空格和换行符
    strDataInput.remove(' ');
    strDataInput.remove('\n');
    strDataInput.remove('\r');

    std::vector<uint8_t> palData = HexQStringToVector(strDataInput);
    std::vector<uint16_t> pal16Data = ConvertUint8VectorToUint16(palData);
    PalHexArray = pal16Data;
    ui->colorPicker->refreshColorPalette(PalHexToQColor(pal16Data));
    updateImageLookUpWindow(false);
}

void PGMTool::setupKeyboardEvents()
{
    // 1. 设置窗口本身的焦点策略
    this->setFocusPolicy(Qt::StrongFocus);

    // 2. 设置目标控件的焦点策略
    ui->kPicListControl->setFocusPolicy(Qt::StrongFocus);

    // 3. 确保目标控件可以接收键盘输入
    ui->kPicListControl->setAttribute(Qt::WA_InputMethodEnabled);

    // 4. 安装事件过滤器
    ui->kPicListControl->installEventFilter(this);

    // 6. 设置初始焦点
    ui->kPicListControl->setFocus();
}

bool PGMTool::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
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
    return QWidget::eventFilter(obj, event);
}

void PGMTool::handleKeyUp()
{
    qDebug() << "Up key pressed";
    moveTableSelection(-1);  // 向上移动1行
}

void PGMTool::handleKeyDown()
{
    qDebug() << "Down key pressed";
    moveTableSelection(1);   // 向下移动1行
}

void PGMTool::handleKeyLeft()
{
    qDebug() << "Left key pressed";
    moveTableSelection(-10);  // 向上移动10行
}

void PGMTool::handleKeyRight()
{
    qDebug() << "Right key pressed";
    moveTableSelection(10);  // 向下移动10行
}

void PGMTool::handleKeyPageUp()
{
    qDebug() << "PageUp key pressed";
    ui->kPicListControl->selectRow(0);
    
    // 更新当前选中图片的地址信息
    updateCurrentImageAddresses(0);
    
    // 确保新选中的单元格可见
    ensureItemVisible();

    updateImageLookUpWindow(false);
}

void PGMTool::handleKeyPageDown()
{
    qDebug() << "PageDown key pressed";
    INT32 row = ui->kPicListControl->rowCount();
    ui->kPicListControl->selectRow(row-1);
    
    // 更新当前选中图片的地址信息
    updateCurrentImageAddresses(row-1);
    
    // 确保新选中的单元格可见
    ensureItemVisible();

    updateImageLookUpWindow(false);
}

void PGMTool::moveTableSelection(int rowDelta)
{
    // 获取当前选中的单元格
    int currentRow = ui->kPicListControl->currentRow();

    // 计算新的位置
    int newRow = currentRow + rowDelta;

    // 确保新位置在有效范围内
    newRow = qMax(0, qMin(newRow, ui->kPicListControl->rowCount() - 1));

    // 设置新的当前单元格
    ui->kPicListControl->selectRow(newRow);

    // 更新当前选中图片的地址信息
    updateCurrentImageAddresses(newRow);

    // 确保新选中的单元格可见
    ensureItemVisible();

    updateImageLookUpWindow(false);
}

void PGMTool::ensureItemVisible()
{
    // 获取当前选中的单元格
    QTableWidgetItem* currentItem = ui->kPicListControl->currentItem();
    if (currentItem) {
        // 滚动到当前项
        ui->kPicListControl->scrollToItem(currentItem, QAbstractItemView::PositionAtCenter);
    }
}

void PGMTool::lookHexData()
{
    QString strAddr = ui->kAddrEdit->text();
    QString strSize = ui->kHexLongEdit->text();

    bool ok;
    size_t addr = strAddr.toInt(&ok, 16);
    if (!ok) {
        Utils::showMessageBox(tr("错误"), tr("地址格式不正确"));
        return;
    }

    GameDisplay game = getCurrentGameDisplay();
    std::vector<uint8_t> prom = ReadFileToVector(game.promPath);

    if (addr >= prom.size()) {
        Utils::showMessageBox(tr("错误"), tr("读取的数据超出PROM最大长度！"));
        return;
    }

    long long size = strSize.toInt(&ok, 16);
    if (size <= 0)
    {
        size = 0x400;
    }
    else
    {
        if (size > prom.size()) {
            Utils::showMessageBox(tr("错误"), tr("读取的数据的长度超出PROM大小！"),QMessageBox::Warning);
            return;
        }
    }

    std::vector<uint16_t> HexArray = ReadBinaryData(game.promPath, addr, size);
    DealLookHexData(HexArray);
}

void PGMTool::DealLookHexData(std::vector<uint16_t>& HexArray)
{
    bool isSwap16 = ui->kIsSwap16Look->isChecked();
    if (!isSwap16) {
        Swap16Uint16Array(HexArray);
    }

    QString hexDatas = VectorToHexStringV3(HexArray);
    ui->kHexEdit->setText(hexDatas);
}

void PGMTool::writeHexData()
{
    QString strDataInput = ui->kHexEdit->toPlainText();
    if (strDataInput.isEmpty()) {
        Utils::showMessageBox(tr("错误"), tr("数据不能为空！"));
        return;
    }

    QMessageBox::StandardButton reply = Utils::showQuestionMessageBox(tr("确认"), tr("是否写入？"));

    if (reply == QMessageBox::Ok) {
        GameDisplay game = getCurrentGameDisplay();

        // Remove spaces and newlines
        strDataInput.remove(' ');
        strDataInput.remove('\n');
        strDataInput.remove('\r');

        std::vector<uint8_t> data = HexQStringToVector(strDataInput);

        if (!data.empty()) {
            bool ok;
            int addr = ui->kAddrEdit->text().toInt(&ok, 16);
            if (!ok) {
                Utils::showMessageBox(tr("错误"), tr("地址格式不正确"));
                return;
            }

            std::vector<uint8_t> prom = ReadFileToVector(game.promPath);
            if ((addr + data.size()) >= prom.size()) {
                Utils::showMessageBox(tr("错误"), tr("写入的数据超出PROM最大范围！"));
                return;
            }

            bool isSwap16 = ui->kIsSwap16Look->isChecked();
            if (!isSwap16) {
                Swap16Array(data);
            }

            bool success = WriteVectorToFile(game.promPath, data, addr);
            if (success) {
                Utils::showMessageBox(tr("成功"), tr("数据写入成功！"));
            }
        }
    }
}

// 查看hex数据
void PGMTool::on_pushButton_10_clicked()
{
    lookHexData();
}

// 写入hex数据
void PGMTool::on_pushButton_11_clicked()
{
    writeHexData();
}


void PGMTool::on_kIsSwap16Look_clicked()
{
    QString strDataInput = ui->kHexEdit->toPlainText();
    // Remove spaces and newlines
    strDataInput.remove(' ');
    strDataInput.remove('\n');
    strDataInput.remove('\r');
    std::vector<uint8_t> data = HexQStringToVector(strDataInput);
    std::vector<uint16_t> finalData = ConvertUint8VectorToUint16(data);
    Swap16Uint16Array(finalData);
    QString hexDatas = VectorToHexStringV3(finalData);
    ui->kHexEdit->setText(hexDatas);
}

void PGMTool::onExportPalette()
{
    QString address = ui->m_dumpPalEdit->text();
    if (address.isEmpty())
    {
        Utils::showMessageBox(tr("警告"), tr("地址为空！"));
        return;
    }

    bool ok;
    int palAddr = address.toInt(&ok, 16);
    if (!ok) {
        Utils::showMessageBox(tr("警告"), tr("地址格式不正确！"));
        return;
    }

    // 设置文件类型和过滤器
    QString fileType;
    QString fileName;
    QString fileFilter;

    switch (m_PalType)
    {
    case PAL:
        fileType = "pal";
        fileName = "色盘.pal";
        fileFilter = tr("调色板文件 (*.pal);;所有文件 (*.*)");
        break;
    case ACT:
        fileType = "act";
        fileName = "色盘.act";
        fileFilter = tr("ACT文件 (*.act);;所有文件 (*.*)");
        break;
    case ROM:
        fileType = "rom";
        fileName = "色盘.rom";
        fileFilter = tr("ROM文件 (*.rom);;所有文件 (*.*)");
        break;
    default:
        Q_ASSERT(false); // 未知类型
        return;
    }

    std::vector<uint16_t> PalArray;

    GameDisplay currentGame = getCurrentGameDisplay();
    if (currentGame.gameType == KOV1 || currentGame.gameType == KOV2)
    {
        PalArray = ReadBinaryData(currentGame.promPath, palAddr, 0x40);
    }
    else if (currentGame.gameType == PGM2 ||
             currentGame.gameType == PGM2_TYPE1 ||
             currentGame.gameType == PGM2_TYPE2)
    {
        std::vector<uint32_t> tempPalArray = ReadDwordBinaryData(currentGame.promPath, palAddr, 0x100);
        PalArray = ConvertABGRToRGB555(tempPalArray);
    }

    // 创建保存文件对话框
    QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("保存文件"),
        QDir(GetAppRootPath()).filePath(fileName),
        fileFilter
        );

    if (!filePath.isEmpty())
    {
        try
        {
            std::vector<uint8_t> Pals = ConvertToUint8Vector(PalArray);
            bool success = false;

            switch (m_PalType)
            {
            case PAL: {
                success = WriteRgb555toPalFile(filePath, Pals);
                break;
            }
            case ACT: {
                success = WriteRgb555toActFile(filePath, Pals);
                break;
            }
            case ROM: {
                QFile file(filePath);
                if (file.open(QIODevice::WriteOnly)) {
                    size_t bytesWritten = file.write(reinterpret_cast<const char*>(PalArray.data()), PalArray.size() * sizeof(uint16_t));
                    success = (bytesWritten == PalArray.size() * sizeof(uint16_t));
                    file.close();
                }
                break;
            }
            }

            if (success) {
                Utils::showMessageBox(tr("信息"), tr("保存文件成功！"),QMessageBox::Information);
            } else {
                Utils::showMessageBox(tr("错误"), tr("保存文件失败！"));
            }
        }
        catch (const std::exception& e)
        {
            Utils::showMessageBox(tr("错误"),tr("发生错误：%1").arg(e.what()));
        }
    }
}

// 根据地址导出色盘
void PGMTool::on_pushButton_13_clicked()
{
    onExportPalette();
}

void PGMTool::F015LookAction()
{
    QString address = ui->kF015LookBtn ->text();
    if (address.isEmpty()) {
        Utils::showMessageBox(tr("警告"), tr("地址为空！"));
        return;
    }

    ui->colorPicker->refreshColorSwitchSelected(-1);
    CurrentPalIndex = 0;

    // 保存配置
    QString configFilePath = GetAppRootPath() + "/Config.ini";
    ConfigReader configReader(configFilePath);
    configReader.setLastObjAddr(address);

    // 设置状态
    isObjLooking = true;
    ui->kPrePalBtn->setEnabled(false);
    ui->kNextPalBtn->setEnabled(false);
    isImagesLookObj = false;

    // 解析地址
    std::vector<DWORD> Addresses = ParseHexAddresses(address);
    if (Addresses.empty()) {
        Utils::showMessageBox(tr("警告"), tr("地址格式错误！"));
        return;
    }

    uint32_t addr = Addresses[0];
    GameDisplay game = getCurrentGameDisplay();
    uint32_t tempPal = 0;
    uint32_t imageCount = 0;
    uint32_t ImageDataAddr = 0;
    uint32_t orginAddr = 0;
    uint32_t OriginAdde = 0;

    // 读取对象数据
    ReadObjAsVariant(game.promPath, addr, objs, game.gameType);

    // 处理不同类型的对象
    if (const auto* pgm1Obj = std::get_if<PGM1_OBJ>(&objs)) {
        ReadImagePackAsVariant(game.promPath, KOVSWAP(pgm1Obj->Pic_Array), imagePack, game.gameType);
        if (const auto* pack = std::get_if<Kov1_ImgPack>(&imagePack)) {
            orginAddr = pack->ImgListPtr;
            ImageDataAddr = KOVSWAP(pack->ImgListPtr);
            OriginAdde = KOVSWAP(pgm1Obj->Origin_Array);
            tempPal = pack->ImgPal != 0 ? KOVSWAP(pack->ImgPal) : 0;
            imageCount = pack->ImgCnt;
        }
    }
    else if (const auto* pgm2Obj = std::get_if<PGM2_OBJ>(&objs)) {
        ReadImagePackAsVariant(game.promPath, PGM2ADDRESS(pgm2Obj->Pic_Array), imagePack, game.gameType);
        if (const auto* pack = std::get_if<PGM2_ImgPack>(&imagePack)) {
            orginAddr = pack->ImgListPtr;
            ImageDataAddr = PGM2ADDRESS(pack->ImgListPtr);
            OriginAdde = PGM2ADDRESS(pgm2Obj->Origin_Array);

            if (Addresses.size() < 2) {
                Utils::showMessageBox(tr("警告"), tr("色盘地址错误！"));
                return;
            }
            tempPal = Addresses[1];
            imageCount = pack->ImgCnt;
        }
    }

    if (orginAddr == 0) {
        Utils::showMessageBox(tr("警告"), tr("地址错误！"));
        return;
    }

    // 清空并读取新数据
    m_imageList.clear();
    ReadImageDataWithVariant(game.promPath, ImageDataAddr, m_imageList, imageCount, game.gameType);

    imageCoordinate.clear();
    ReadOBJCoordinateDataWithVariant(game.promPath, OriginAdde, imageCoordinate, imageCount);

    // 更新界面
    InsertDataIntoListCtrl();
    GetPalStringFromArray(game.promPath, tempPal, game.gameType);

    // 更新提示文本
    QString tips = QString(tr("图片组数据: 0/%1")).arg(imageCount - 1);
    ui->kPicStatic->setText(tips);

    updateImageLookUpWindow(true);
}

void PGMTool::on_pushButton_14_clicked()
{
    F015LookAction();
}

void PGMTool::ImageListLookAction()
{
    // TODO: 在此添加控件通知处理程序代码
    QString address = ui->kImageLookEdit->text();
    if (address.isEmpty())
    {
        Utils::showMessageBox(tr("警告"), tr("地址为空！"));
        return;
    }

    std::vector<DWORD>Addresses = ParseHexAddresses(address);
    if (Addresses.size() < 2)
    {
        Utils::showMessageBox(tr("警告"), tr("图片组地址错误！"));
        return;
    }
    ui->colorPicker->refreshColorSwitchSelected(-1);
    CurrentPalIndex = 0;

    QString configFilePath = GetAppRootPath() + "/Config.ini";
    ConfigReader configReader(configFilePath);
    configReader.setLastImagePackAddr(address);

    isObjLooking = true;
    ui->kPrePalBtn->setEnabled(false);
    ui->kNextPalBtn->setEnabled(false);

    GameDisplay game = getCurrentGameDisplay();

    INT32 tempPal = 0;
    INT32 imageCount = 0;
    INT32 ImageDataAddr = 0;
    if (game.gameType == KOV1 || game.gameType == KOV2)
    {
        objs = PGM1_OBJ{};
        auto* pgm1Obj = std::get_if<PGM1_OBJ>(&objs);
        pgm1Obj->Pic_Array = KOVSWAPNOADDR(Addresses.at(0));
        pgm1Obj->Base_Index = KOVSWAPNOADDR(Addresses.at(1));
        base_index=pgm1Obj->Base_Index;
        pgm1Obj->Origin_Array = 0;
        pgm1Obj->Coll_Data_Array = 0;
        pgm1Obj->Coll_Index_Array = 0;
        ReadImagePackAsVariant(game.promPath, KOVSWAPNOADDR(pgm1Obj->Pic_Array), imagePack, game.gameType);
        const Kov1_ImgPack* pack = std::get_if<Kov1_ImgPack>(&imagePack);
        ImageDataAddr = KOVSWAP(pack->ImgListPtr);
        tempPal = pack->ImgPal != 0 ? KOVSWAP(pack->ImgPal) : 0;
        imageCount = pack->ImgCnt;
    }
    else if (game.gameType == PGM2 || game.gameType == PGM2_TYPE1 || game.gameType == PGM2_TYPE2) {
        if (Addresses.size() < 4)
        {
            Utils::showMessageBox(tr("警告"), tr("图片组地址错误！"));
            return;
        }
        objs = PGM2_OBJ{};
        auto* pgm2Obj = std::get_if<PGM2_OBJ>(&objs);
        pgm2Obj->Pic_Array = (Addresses[0]);
        pgm2Obj->Origin_Array = 0;
        pgm2Obj->Coll_Data_Array = 0;
        pgm2Obj->Coll_Index_Array = 0;
        pgm2Obj->pBromIndex = (Addresses.at(1));
        pgm2Obj->pAromIndex = (Addresses.at(2));
        ReadImagePackAsVariant(game.promPath, (pgm2Obj->Pic_Array), imagePack, game.gameType);
        const PGM2_ImgPack* pack = std::get_if<PGM2_ImgPack>(&imagePack);
        ImageDataAddr = PGM2ADDRESS(pack->ImgListPtr);
        tempPal = (Addresses.at(3));
        imageCount = pack->ImgCnt;
    }
    m_imageList.clear();
    imageCoordinate.clear();
    imageCoordinate.resize(imageCount);
    ReadImageDataWithVariant(game.promPath, ImageDataAddr, m_imageList, imageCount, game.gameType);
    InsertDataIntoListCtrl();

    GetPalStringFromArray(game.promPath, (tempPal), game.gameType);
    // 更新提示文本
    QString tips = QString(tr("图片组数据: 0/%1")).arg(imageCount - 1);
    ui->kPicStatic->setText(tips);

    updateImageLookUpWindow(true);
}

void PGMTool::on_pushButton_15_clicked()
{
    ImageListLookAction();
}

//加解密工具
void PGMTool::on_action_triggered()
{
    DialogManager::showDialog(pedr, "加解密工具", this);
}

void PGMTool::on_pushButton_3_clicked()
{
    DialogManager::showDialog(coordinateDialog, "坐标查看器", this);
}

void PGMTool::on_pushButton_2_clicked()
{
    DialogManager::showDialog(judgeView, "判定计算器", this);
}


void PGMTool::on_kAddImageBtuuon_clicked()
{
    DialogManager::showDialog(imageAdd, "加图工具", this);
}


void PGMTool::on_kPicListControl_customContextMenuRequested(const QPoint &pos)
{
    GameDisplay game = getCurrentGameDisplay();
    if (game.gameType != PGM2 && game.gameType != PGM2_TYPE1 && game.gameType != PGM2_TYPE2) {
        contextMenu->exec(ui->kPicListControl->mapToGlobal(pos));
    }
}

void PGMTool::handleReplaceImage()
{
    qDebug() << "点击了替换当前图片";
    QTableWidgetItem *currentItem = ui->kPicListControl->currentItem();
    if (!currentItem) {
        Utils::showMessageBox("警告","请先选择一个单元格");
        return;
    }

    // 打开文件选择对话框
    QString fileName = QFileDialog::getOpenFileName(this, tr("选择BMP图片"), "", tr("BMP图片 (*.bmp)"));

    if (!fileName.isEmpty()) {
        if (!fileName.endsWith(".bmp", Qt::CaseInsensitive)) {
            Utils::showMessageBox("错误","请选择BMP格式的图片");
            return;
        }
        
        DialogManager::showDialog(repleaceImage, "替换图片", this);
        if (repleaceImage) {
            repleaceImage->imgpath1 = fileName;
            // 传递当前选中图片的地址信息
            repleaceImage->promAddr = m_currentPromAddr;
            repleaceImage->bromAddr = m_currentBromAddr;
            repleaceImage->aromAddr = m_currentAromAddr;
            repleaceImage->base_index = base_index;
            repleaceImage->UpdateAddress();
            qDebug() << "传递地址 - PROM:" << QString::number(m_currentPromAddr, 16).toUpper()
                    << "BROM:" << QString::number(m_currentBromAddr, 16).toUpper()
                    << "AROM:" << QString::number(m_currentAromAddr, 16).toUpper();
        }
    }
}


void PGMTool::on_RoroLookBtn_clicked()
{
    QString address = ui->RoroLinEdit ->text();
    if (address.isEmpty()) {
        Utils::showMessageBox(tr("警告"), tr("地址为空！"));
        return;
    }

    ui->colorPicker->refreshColorSwitchSelected(-1);
    CurrentPalIndex = 0;

    // 保存配置
    QString configFilePath = GetAppRootPath() + "/Config.ini";
    ConfigReader configReader(configFilePath);
    configReader.setLastRoleAddr(address);

    // 设置状态
    isObjLooking = false;
    ui->kPrePalBtn->setEnabled(false);
    ui->kNextPalBtn->setEnabled(false);
    isImagesLookObj = false;

    std::vector<DWORD> Addresses = ParseHexAddresses(address);
    if (Addresses.empty()) {
        Utils::showMessageBox(tr("警告"), tr("地址格式错误！"));
        return;
    }

    uint32_t addr = Addresses[0];
    INT32 index = ui->m_gameList->currentIndex();
    ReadCharData(index,0,addr);
}

