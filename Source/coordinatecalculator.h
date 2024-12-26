#ifndef COORDINATECALCULATOR_H
#define COORDINATECALCULATOR_H

#include <QDialog>
#include "Tools/StructType.h"
#include "CommonHeader.h"

namespace Ui {
class CoordinateCalculator;
}

class PGMTool;
class ImageWidget;

class CoordinateCalculator : public QDialog
{
    Q_OBJECT

public:
    explicit CoordinateCalculator(QWidget *parent = nullptr);
    ~CoordinateCalculator();

public:
    void OnUpdateView(bool flush);

protected:
    bool pointInRect(const QPoint& point, const QRect& rect);
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_recoverBtn_pressed();

    void on_recoverAllBtn_pressed();

    void on_outputBtn_pressed();

    void on_showCenterCheck_stateChanged(int arg1);

    void on_showBackground_stateChanged(int arg1);

private:
    Ui::CoordinateCalculator *ui;

    PGMTool *m_mainWindow;  // 保存主窗口指针

    std::vector<uint16_t> m_palArray;

    BMPImageInfo imageInfo;

    // 坐标数据
    std::vector<Kov_Coordinate> m_coordinateInfosCopy;
    std::vector<Kov_Coordinate> m_coordinateInfos;

    // 拖动相关变量
    bool m_isDragging = false;
    QPoint m_lastMousePos;
    int m_lastXFix = 0;
    int m_lastYFix = 0;

    void updateInfo(int current);
    void showCurrentAddress(int current);
    void DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, ImageWidget* widget);
    void updateImagePostion();
    void centerColorWidgetSelected(const QColor& color, int index);
    void updateView(bool flush);
};

#endif // COORDINATECALCULATOR_H
