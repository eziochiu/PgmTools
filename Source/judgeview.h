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

private slots:
    void on_kActActionBtn_clicked();

    void on_kDefActionBtn_clicked();

    void on_kRecoverBtn_clicked();

    void on_kOutPutBtn_clicked();

    void on_k_ClearCurrentBtn_clicked();

    void on_k_ClearAllBtn_clicked();

private:
    void closeEvent(QCloseEvent* event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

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
    int m_zoom{1};

    bool m_isDrawing{false};
    QPoint m_currentPoint;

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
    void exportCollIndexVectorToBin(const QString& filePath);
    void InsertDataAtIndex(size_t index, const Kov_CollDataElem& newData);
    void RemoveDataFromEnd(size_t index);
    void RecalculateCollIndexVector();
    void setMouseTrackingForAllChildren(QWidget* widget);
};

#endif // JUDGEVIEW_H
