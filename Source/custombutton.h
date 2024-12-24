#include <QPushButton>
#include <QPainter>
#include <QMouseEvent>
#include <QEnterEvent>

class CustomButton : public QPushButton {
    Q_OBJECT

public:
    CustomButton(QWidget *parent = nullptr)
        : QPushButton(parent), m_bgColor(QColor(255, 0, 255)), m_textColor(QColor(255, 255, 255)),
        m_bPressed(false), m_showBorder(false) {}

    void setButtonBgColor(const QColor &color, bool showBorder) {
        m_bgColor = color;
        m_showBorder = showBorder;
        update();
    }

    void setButtonTextColor(const QColor &color) {
        m_textColor = color;
        update();
    }

    void setButtonBorderColor(const QColor &color) {
        m_borderColor = color;
        m_showBorder = true;
        update();
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        Q_UNUSED(event);
        QPainter painter(this);
        QRect rect = this->rect();

        // 绘制背景
        if (m_showBorder) {
            painter.setBrush(QBrush(m_borderColor));
            painter.drawRect(rect);
        }

        painter.setBrush(QBrush(m_bgColor));
        painter.drawRect(rect.adjusted(1, 1, -1, -1));

        // 设置文本颜色
        painter.setPen(m_textColor);
        painter.setFont(QFont("黑体", 10)); // 设置字体
        painter.drawText(rect, Qt::AlignCenter, text());
    }

    void mousePressEvent(QMouseEvent *event) override {
        m_bPressed = true;
        update();
        QPushButton::mousePressEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent *event) override {
        m_bPressed = false;
        update();
        QPushButton::mouseReleaseEvent(event);
    }

    void enterEvent(QEnterEvent *event) override {
        m_showBorder = true;
        update();
        QPushButton::enterEvent(event);
    }

    void leaveEvent(QEvent *event) override {
        m_showBorder = false;
        update();
        QPushButton::leaveEvent(event);
    }

private:
    QColor m_bgColor;       // 背景色
    QColor m_textColor;     // 字体颜色
    QColor m_borderColor;   // 边框颜色
    bool m_bPressed;        // 按钮是否被按下
    bool m_showBorder;      // 是否显示边框
};
