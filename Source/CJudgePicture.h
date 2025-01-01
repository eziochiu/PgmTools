// CJudgePicture.h
#ifndef CJUDGEWIDGET_H
#define CJUDGEWIDGET_H

#include <QWidget>
#include "CommonHeader.h"

class CJudgePicture : public QWidget
{
    Q_OBJECT

public:
    explicit CJudgePicture(QWidget *parent = nullptr);
    ~CJudgePicture() override = default;

    void updateView(BMPImageInfo& imageInfo, QVector<QRgb>& colorTable, std::vector<Kov_CollDataElem>& collDataElem, INT32 current, bool isAttack);
    void setZoom(int zoom) { m_zoom = zoom; update(); }
    void setAttackColor(const QColor& color) { m_attackColor = color; update(); }
    void setUnattackColor(const QColor& color) { m_unattackColor = color; update(); }

    void setDrawingRect(const QRect& rect) {
        m_drawingRect = rect;
        update();
    }
    void resetDrawingRect() {
        m_drawingRect = QRect();
        update();
    }

    bool m_isAttack{ false };

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QPoint drawImage(QPainter& painter);
    void drawCurrentRect(QPainter& painter, const QPoint& point);
    void drawRect(QPainter& painter, short nX, short nY, uint nWidth, uint nHeight, bool isAttack);

    BMPImageInfo m_imageInfo;
    QVector<QRgb> m_colorTable;
    std::vector<Kov_CollDataElem> m_collDataElem;
    INT32 m_current;
    int m_zoom{1};
    QColor m_attackColor{Qt::black};
    QColor m_unattackColor{Qt::green};
    QRect m_drawingRect;
};
#endif
