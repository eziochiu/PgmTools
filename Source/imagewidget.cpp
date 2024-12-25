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
    painter.setRenderHint(QPainter::Antialiasing);

    // 计算图片的目标区域
    QRect targetRect;
    if (!m_pixmap.isNull()) {
        targetRect = m_pixmap.rect();
        targetRect.moveCenter(rect().center());

        // 绘制图片
        painter.drawPixmap(targetRect.topLeft(), m_pixmap);
    } else {
        targetRect = rect();
    }

    // 获取主题颜色
    QColor themeColor = getThemeColor();

    // 绘制边框
    if (m_showBorder) {
        QPen pen(m_useCustomBorderColor ? m_customBorderColor : themeColor,
                 m_borderWidth);
        painter.setPen(pen);
        painter.drawRect(targetRect);
    }

    // 绘制十字线
    if (m_showCrossLine) {
        QPen pen(m_useCustomCrossLineColor ? m_customCrossLineColor : themeColor, m_crossLineWidth);
        QVector<qreal> dashes;
        dashes << 2 << 2;  // 2像素线段，2像素空白
        pen.setDashPattern(dashes);
        pen.setWidth(m_crossLineWidth);
        painter.setPen(pen);

        int centerX = targetRect.center().x();
        int centerY = targetRect.center().y();

        painter.drawLine(targetRect.left(), centerY, targetRect.right(), centerY);
        painter.drawLine(centerX, targetRect.top(), centerX, targetRect.bottom());
    }
}

// 当主题改变时更新颜色
void ImageWidget::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::PaletteChange) {
        update();
    }
    QWidget::changeEvent(event);
}
