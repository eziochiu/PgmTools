#include "imagewidget.h"
#include <QPainter>
#include <QPen>
#include <QStyleOption>
#include <QEvent>

ImageWidget::ImageWidget(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
}

void ImageWidget::setImage(const QPixmap& pixmap)
{
    m_pixmap = pixmap;
    update();
}

void ImageWidget::setBorderVisible(bool visible)
{
    m_showBorder = visible;
    update();
}

void ImageWidget::setCrossLineVisible(bool visible)
{
    m_showCrossLine = visible;
    update();
}

void ImageWidget::setBorderColor(const QColor& color)
{
    m_customBorderColor = color;
    m_useCustomBorderColor = true;
    update();
}

void ImageWidget::setCrossLineColor(const QColor& color)
{
    m_customCrossLineColor = color;
    m_useCustomCrossLineColor = true;
    update();
}

void ImageWidget::setBorderWidth(double width)
{
    m_borderWidth = width;
    update();
}

void ImageWidget::setCrossLineWidth(double width)
{
    m_crossLineWidth = width;
    update();
}

QColor ImageWidget::getThemeColor() const
{
    // 获取当前主题的文本颜色
    return palette().color(QPalette::Text);
}

void ImageWidget::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    int tenCenterX = rect().width() / 2 - m_borderWidth;
    int tenCenterY = rect().height() / 2;
    int crossSize = 10;

    QRect crossRect(tenCenterX - crossSize, tenCenterY - crossSize, crossSize * 2, crossSize * 2);
    painter.fillRect(crossRect, palette().color(QPalette::Window));

    // 计算图片的目标区域和中心点坐标
    QRect targetRect;
    QPoint centerPoint = rect().center();

    if (!m_pixmap.isNull()) {
        targetRect = m_pixmap.rect();
        QPoint targetCenter;
        if (m_needOffset) {
            int centerX = rect().width() / 2 - 2 * m_borderWidth;
            int centerY = rect().height() / 2 - m_borderWidth;
            int imageX = centerX + m_pixmap.width()/2;
            int imageY = centerY + m_pixmap.height()/2;
            imageX -= m_offset.x();
            imageY -= m_offset.y();
            targetCenter.setX(imageX);
            targetCenter.setY(imageY);
        } else {
            targetCenter = rect().center();
        }
        targetRect.moveCenter(targetCenter);

        // 绘制图片
        painter.drawPixmap(targetRect.topLeft(), m_pixmap);
    } else {
        targetRect = rect();
    }

    QColor themeColor = getThemeColor();

    if (m_showBorder) {
        if (m_pixmap.isNull()) {
            targetRect.adjust(m_borderWidth, m_borderWidth, -m_borderWidth, -m_borderWidth);
        }
        QPen pen(m_useCustomBorderColor ? m_customBorderColor : themeColor, m_borderWidth);
        painter.setPen(pen);
        painter.drawRect(targetRect);
    }

    if (m_showCrossLine) {
        QPen pen(m_useCustomCrossLineColor ? m_customCrossLineColor : themeColor, m_crossLineWidth);
        QVector<qreal> dashes;
        dashes << 2 << 2;
        pen.setDashPattern(dashes);
        pen.setWidth(m_crossLineWidth);
        painter.setPen(pen);

        // 十字线始终保持在widget中心
        painter.drawLine(0, centerPoint.y(), width(), centerPoint.y());
        painter.drawLine(centerPoint.x(), 0, centerPoint.x(), height());
    }

    // 画十字准星

    QPen pen(m_showCenter ? m_centerColor : Qt::transparent, 1);
    painter.setPen(pen);

    painter.drawLine(tenCenterX - crossSize, tenCenterY, tenCenterX + crossSize, tenCenterY);
    painter.drawLine(tenCenterX, tenCenterY - crossSize, tenCenterX, tenCenterY + crossSize);
}

// 当主题改变时更新颜色
void ImageWidget::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::PaletteChange) {
        update();
    }
    QWidget::changeEvent(event);
}
