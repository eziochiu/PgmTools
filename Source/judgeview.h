#ifndef JUDGEVIEW_H
#define JUDGEVIEW_H

#include <QDialog>
#include "Tools/StructType.h"
#include "CommonHeader.h"

class PGMTool;
class ImageWidget;

namespace Ui {
class JudgeView;
}

class JudgeView : public QDialog
{
    Q_OBJECT

public:
    explicit JudgeView(QWidget *parent = nullptr);
    ~JudgeView();

    void OnUpdateView(bool flush);

private:
    void closeEvent(QCloseEvent* event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    Ui::JudgeView *ui;
    PGMTool *m_mainWindow;

    enum ScaleType {
        X1 = 0,
        X2,
        X3,
        X4
    };

    ScaleType m_ScaleType;

    QPoint m_startPoint;
    QPoint m_endPoint;
    bool m_attackState;
    QColor m_attackLineColor;
    QColor m_unattackLineColor;

    BMPImageInfo m_imageInfo;
    std::vector<uint16_t> m_palArray;
    std::vector<std::variant<UINT16, UINT32>> m_collIndexVector;
    std::vector<std::vector<Kov_CollDataElem>> m_collDataVector;
    std::vector<std::variant<UINT16, UINT32>> m_collIndexVectorCopy;
    std::vector<std::vector<Kov_CollDataElem>> m_collDataVectorCopy;

    void DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, INT32 current);

    void ackColorWidgetSelected(const QColor& color, int index);
    void defColorWidgetSelected(const QColor& color, int index);
    void onScaleButtonClicked(int id);
    void GetCollDataElemInfo();
    void updateView(bool flush);
    void OnUpdateInfo(INT32 current, QString & indexAddrss, QString& collDataAddrss, QString & indexData);

    void calculateKOV1Address(UINT16 collAddr, INT32 baseAddr, INT32 dataAddr, INT32 index, INT32 size, QString& indexAddrss, QString& indexData, QString& collDataAddrss) {
        INT32 indexAddr = KOVSWAP(baseAddr) + index * 2;
        indexAddrss = QString("%1").arg(indexAddr, 0, 16);
        indexData = QString("%1").arg(collAddr, 4, 16, QLatin1Char('0'));
        collDataAddrss = QString("%1").arg((collAddr >> 4) * size + KOVSWAP(dataAddr), 0, 16);
    }

    void calculatePGM2Address(UINT32 collAddr, INT32 baseAddr, INT32 dataAddr, INT32 index, INT32 size, bool isType2, QString& indexAddrss, QString& indexData, QString& collDataAddrss) {
        INT32 indexAddr = PGM2ADDRESS(baseAddr) + index * (isType2 ? 2 : 4);
        indexAddrss = QString("%1").arg(indexAddr, 0, 16);
        indexData = QString("%1").arg(collAddr, isType2 ? 4 : 8, 16, QLatin1Char('0'));

        if(isType2) {
            UINT16 temp = ((collAddr & 0xFFF) << 4) | ((collAddr >> 12) & 0xF);
            collDataAddrss = QString("%1").arg((temp >> 4) * size + PGM2ADDRESS(dataAddr), 0, 16);
        } else {
            collAddr &= 0xFFF;
            collDataAddrss = QString("%1").arg(collAddr * size + PGM2ADDRESS(dataAddr), 0, 16);
        }
    }
};

#endif // JUDGEVIEW_H
