#include "imagewidget.h"

ImageWidget::ImageWidget(QWidget *parent)
    : QWidget(parent)
{
    // 设置背景色
    setAttribute(Qt::WA_TranslucentBackground);
}

void ImageWidget::setImage(const QPixmap& pixmap)
{
    m_pixmap = pixmap;
    update();  // 触发重绘
}

void ImageWidget::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    // 绘制背景
    painter.fillRect(rect(), QColor(240, 240, 240));

    if (!m_pixmap.isNull()) {
        // 确保绘制在中心
        QRect targetRect = m_pixmap.rect();
        targetRect.moveCenter(rect().center());
        painter.drawPixmap(targetRect.topLeft(), m_pixmap);
    }
}
