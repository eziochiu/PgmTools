
// imagewidget.cpp
#include "CJudgePicture.h"
#include <QPainter>

CJudgePicture::CJudgePicture(QWidget *parent)
    : QWidget(parent)
{
    setBackgroundRole(QPalette::Base);
    setAutoFillBackground(true);
}

void CJudgePicture::updateView(BMPImageInfo& imageInfo, QVector<QRgb>& colorTable, std::vector<Kov_CollDataElem>& collDataElem, INT32 current, bool isAttack)
{
    m_imageInfo = imageInfo;
    m_colorTable = colorTable;
    m_collDataElem = collDataElem;
    m_current = current;
    m_isAttack = isAttack;
    update();
}

void CJudgePicture::paintEvent(QPaintEvent* /*event*/)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    QRect frameRect = rect().adjusted(0, 0, -1, -1);
    painter.setPen(palette().dark().color());
    painter.drawRect(frameRect);

    QRect contentRect = frameRect.adjusted(1, 1, -1, -1);
    painter.fillRect(contentRect, QColor(240, 240, 240));

    QPoint imagePos = drawImage(painter);
    drawCurrentRect(painter, imagePos);

    if (!m_drawingRect.isNull()) {
        painter.save();
        painter.setRenderHint(QPainter::Antialiasing, false);
        QPen pen(m_isAttack ? m_attackColor : m_unattackColor);
        pen.setStyle(Qt::DashLine);
        pen.setWidth(0);
        pen.setCosmetic(true);
        painter.setPen(pen);
        painter.drawRect(m_drawingRect);
        painter.restore();
    }
}

QPoint CJudgePicture::drawImage(QPainter& painter)
{
    QRect contentRect = rect().adjusted(1, 1, -1, -1);

    int new_width = qMin((int)m_imageInfo.width, contentRect.width());
    int new_height = qMin((int)m_imageInfo.height, contentRect.height());
    new_width *= m_zoom;
    new_height *= m_zoom;

    int centerX = contentRect.width() / 2;
    int centerY = contentRect.height() / 2;
    int startX = centerX - (new_width / 2);
    int startY = centerY - (new_height / 2);

    painter.setClipRect(contentRect);

    QImage image = m_imageInfo.hg_ImageInfo;
    image.setColorTable(m_colorTable);

    QPixmap pixmap = QPixmap::fromImage(image);

    QPixmap scaledPixmap;
    if (m_zoom > 1) {
        scaledPixmap = pixmap.scaled(new_width, new_height, Qt::IgnoreAspectRatio, Qt::FastTransformation);
    }
    else {
        scaledPixmap = pixmap;
    }

    painter.drawPixmap(startX, startY, scaledPixmap);

    painter.setClipRect(rect());

    return QPoint(startX, startY);
}

void CJudgePicture::drawCurrentRect(QPainter& painter, const QPoint& point)
{
    QRect contentRect = rect().adjusted(1, 1, -1, -1);

    for (const auto& elem : m_collDataElem) {
        uint nX, nY, nH, nW;
        bool isAttack;

        std::visit([&](const auto& data) {
            if constexpr (std::is_same_v<std::decay_t<decltype(data)>, Kov1CollDataElem>) {
                nX = data.xAxis;
                nY = data.yAxis;
                nH = data.yHeight;
                nW = data.Width / 4;
                isAttack = data.collAttr2;
            }
            else if constexpr (std::is_same_v<std::decay_t<decltype(data)>, Kov2CollDataElem>) {
                nX = data.xAxis;
                nY = data.yAxis;
                nH = data.yHeight & 0xFF;
                nW = data.Width;
                isAttack = data.collAttr2;
            }
            else {
                nX = data.xAxis;
                nY = data.yAxis;
                nH = data.yHeight;
                nW = data.Width;
                isAttack = data.collAttr2;
            }
        }, elem);

        drawRect(painter,
                 nX * m_zoom + contentRect.left() + point.x(),
                 nY * m_zoom + contentRect.top() + point.y(),
                 nW * m_zoom,
                 nH * m_zoom,
                 isAttack);
    }
}

void CJudgePicture::drawRect(QPainter& painter, short nX, short nY, uint nWidth, uint nHeight, bool isAttack)
{
    painter.save();

    painter.setRenderHint(QPainter::Antialiasing, false);

    QPen pen(isAttack ? m_attackColor : m_unattackColor);
    pen.setWidth(0);
    pen.setCosmetic(true);

    painter.setPen(pen);

    QRect rect(nX, nY, nWidth, nHeight);
    painter.drawRect(rect);

    painter.restore();
}
