#ifndef IMAGELOOKUP_H
#define IMAGELOOKUP_H

#include <QDialog>
#include "Tools/StructType.h"
#include "CommonHeader.h"
#include <optional>

namespace Ui {
class ImageLookup;
}

class PGMTool;
class ImageWidget;

class ImageLookup : public QDialog
{
    Q_OBJECT

public:
    explicit ImageLookup(QWidget *parent = nullptr);
    ~ImageLookup();
    void OnUpdateView();
    INT currentWeaponIndex = 0;

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void setupKeyboardEvents();

private slots:
    void on_pushButton_4_clicked();
    void on_pushButton_3_clicked();
    void onCheckBoxClicked(bool checked);

    void on_kWeapon1Btn_clicked(bool checked);

    void on_kWeapon2Btn_clicked(bool checked);

    void on_kPreWeBtn_clicked(bool checked);

    void on_kNextWeBtn_clicked(bool checked);

    void updateWeaponVisibility(bool visible);

    // 处理键盘事件的槽函数
    void handleKeyUp();
    void handleKeyDown();
    void handleKeyLeft();
    void handleKeyRight();
    void handleKeyPageUp();
    void handleKeyPageDown();
    void moveTableSelection(int rowDelta);
    void ensureItemVisible();

signals:
    void weaponVisibilityChanged(bool visible);

private:
    Ui::ImageLookup *ui;
    PGMTool *m_mainWindow;  // 保存主窗口指针
    std::vector<Kov_Coordinate> imageCoordinate;//图片坐标数组
    std::vector<Kov_Coordinate> imageCoordinate2;//图片坐标数组
    enum ScaleType {
        X1 = 0,
        X2,
        X3,
        X4
    };

    ScaleType m_ScaleType;
    bool hasWeapon = false;
    bool hasWeapon2 = false;
    void onScaleButtonClicked(int id);
    BMPImageInfo getWeaponImageInfo(const GameDisplay& game, const Kov_Role& roleInfo, INT32 index, std::vector<uint16_t> pal, BOOL isWeapon2);
    void DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, ImageWidget* widget, bool hasWeapon, GameType gametype);
    void updateUIComponents(Kov_Role& roleInfo, BOOL isObjMode);
    void getPreWeBtnAndNextBtnStatus();
    void DrawUniteImage(BMPImageInfo& imageInfo, std::optional<BMPImageInfo> wpInfo1, std::optional<BMPImageInfo> wpInfo2, const std::vector<uint16_t>& palArray, ImageWidget *dlgItemId, INT32 currentIndex, bool outPut, QString filePath, GameType gametype);
    void getImageCoordinate();
    void updateData(bool flush);
    void outOne();
    void outAll();
    void OutOneImage(const QString& filePath, const std::vector<uint16_t>& palArray, const BMPImageInfo& imageInfo, GameType gametype);
    void OutOneWeapon();
    void OutAllWeapon();
    void ensureDirectoryExists(const QString& path);
};

#endif // IMAGELOOKUP_H
