#ifndef PGMTOOL_H
#define PGMTOOL_H

#include <QMainWindow>
#include "CommonHeader.h"
#include <QTableWidgetItem>
#include "imagelookup.h"
#include "coordinatecalculator.h"
#include "Tools/DialogManager.h"
#include "encrypted_decrypted_rom.h"
#include "judgeview.h"
#include "imageadd.h"
#include "repleaceimage.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class PGMTool;
}
QT_END_NAMESPACE

class ImageLookup;
class CoordinateCalculator;
class ImageAdd;
class RepleaceImage;

class PGMTool : public QMainWindow
{
    Q_OBJECT

public:
    PGMTool(QWidget *parent = nullptr);
    ~PGMTool();
    QString GetAppRootPath();
    void AddIniFilesToListBox();
    void GetTopIniConfig();
    void GetGameConfigPath(bool refresh);
    bool isObjLooking = false;
    bool isImagesLookObj = false;
    std::vector<GameDisplay> m_gameList;
    std::vector<RoleDisplay> m_roleList;
    std::vector<Kov_Imgs> m_imageList;
    void ResetData(bool refresh, INT32 charIndex);
    void ReadCharData(INT32 gameIndex, INT32 charIndex, INT32 fromInput = -1);
    Kov_Role character;
    Kov_OBJs objs;
    Kov_Img_Packges imagePack;//图片组地址结构体
    std::vector<Kov_Coordinate> imageCoordinate;//图片坐标数组
    std::vector<uint16_t> PalHexArray;
    std::vector<uint16_t> PalHexArrayCopy;

    GameDisplay getCurrentGameDisplay() const;
    RoleDisplay getCurrentRoleDisplay() const;
    const Kov_Imgs& getCurrentImageList() const;
    const Kov_Coordinate& getCurrentCoordinateList() const;
    INT32 getCurrentSel() const;


    std::vector<uint8_t> bromHandle;
    std::vector<uint8_t> aromHandle;
    Ui::PGMTool* getUi() { return ui; }
    bool loadGameData(const GameDisplay& game);
    void handleKeyUp();
    void handleKeyDown();
    void ImageListLookAction();
public slots:
    void on_m_gameList_activated(int index);

    void on_m_charactersList_activated(int index);

    void on_kPicListControl_itemClicked(QTableWidgetItem *item);

    void on_pushButton_8_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_9_clicked();

    void on_pushButton_6_clicked();

    void on_kPrePalBtn_clicked();

    void on_kNextPalBtn_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_10_clicked();

    void on_pushButton_11_clicked();

    void on_kIsSwap16Look_clicked();

    void on_pushButton_13_clicked();

    void on_pushButton_14_clicked();

    void on_pushButton_15_clicked();

    void on_action_triggered();

    void on_pushButton_3_clicked();

    void on_pushButton_2_clicked();

    void on_kAddImageBtuuon_clicked();

    void on_kPicListControl_customContextMenuRequested(const QPoint &pos);

    void on_RoroLookBtn_clicked();

    void on_pushButton_clicked();

    void updateImageLookUpWindow(bool resetWeapon);

    void InsertDataIntoListCtrl();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void setupKeyboardEvents();

private:
    Ui::PGMTool *ui;
    void OnRadioButtons(UINT nID);
    enum PalType
    {
        PAL = 0,
        ACT = 1,
        ROM = 2
    };

    PalType m_PalType;
    void closeEvent(QCloseEvent *event) override;
    void GetPalStringFromArray(const QString& filePath, INT32 palAddr, GameType gameType);
    void SetMonospaceFont();
    void setColumnWidth(GameDisplay &game);
    void GetDefaultBackgroundColor();
    void defaultBackgroundSelected(const QColor &color, int index);
    void normalColorSelected(const QColor &color, int index);
    ImageLookup *imageLook = nullptr;
    CoordinateCalculator *coordinateDialog = nullptr;
    encrypted_decrypted_ROM *pedr=nullptr;
    JudgeView *judgeView = nullptr;
    ImageAdd *imageAdd = nullptr;
    RepleaceImage *repleaceImage = nullptr;
    void OutportPalFile();
    void ImportPalFile();
    void WritePalHex();
    INT32 CurrentPalIndex = 0;
    void PreviousPal();
    void NextPal();

    // 处理键盘事件的槽函数
    void handleKeyLeft();
    void handleKeyRight();
    void handleKeyPageUp();
    void handleKeyPageDown();
    void moveTableSelection(int rowDelta);
    void ensureItemVisible();

    void lookHexData();
    void DealLookHexData(std::vector<uint16_t>& HexArray);
    void writeHexData();

    void onExportPalette();
    void F015LookAction();

    void handleReplaceImage();

    QMenu *contextMenu;
    QAction *replaceImageAction;

    // 存储当前选中图片的地址信息
    UINT32 m_currentPromAddr;   // 当前图片的PROM地址
    UINT32 m_currentBromAddr;   // 当前图片的BROM地址
    UINT32 m_currentAromAddr;   // 当前图片的AROM地址
    UINT32 base_index;

    void updateCurrentImageAddresses(int row);
};
#endif // PGMTOOL_H
