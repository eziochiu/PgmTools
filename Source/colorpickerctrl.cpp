#include "ColorPickerCtrl.h"
#include <QGridLayout>
#include <QPainter>
#include <QColorDialog>

ColorPickerCtrl::ColorPickerCtrl(QWidget *parent)
    : QWidget(parent), m_nColorButtonCount(0), m_currentIndex(-1)
{
    // 设置布局
    auto layout = new QGridLayout(this);
    layout->setSpacing(1);
    layout->setContentsMargins(1, 1, 1, 1);
    setLayout(layout);
}

ColorPickerCtrl::~ColorPickerCtrl()
{
    // 销毁按钮
    for (auto &colorButton : m_colorButtons) {
        delete colorButton.button;
    }
}

void ColorPickerCtrl::setColorButtonCount(int count, int buttonCount, const QVector<QColor> &colors)
{
    // 在创建新按钮之前销毁并删除现有按钮
    for (auto &colorButton : m_colorButtons) {
        if (colorButton.button) {
            delete colorButton.button;
        }
    }
    m_colorButtons.clear();
    m_buttonColors = colors;
    m_nColorButtonMargin = buttonCount;
    m_nColorButtonCount = count;

    initializeButtons();
}

void ColorPickerCtrl::initializeButtons()
{
    clearZone();  // 清除现有按钮

    // 获取布局
    QGridLayout *layout = static_cast<QGridLayout *>(this->layout());

    int cols = m_nColorButtonMargin;  // 每行最多16个按钮
    int total_width = width();
    int buttonSize = total_width / cols;

    // 创建按钮并将其添加到布局中
    for (int i = 0; i < m_nColorButtonCount; ++i) {
        QPushButton *button = new QPushButton(this);
        button->setFixedSize(buttonSize - 2, buttonSize - 2);  // 设置按钮大小
        layout->addWidget(button, i / cols, i % cols);

        ColorButton colorButton;
        colorButton.button = button;
        colorButton.button->setFlat(true);
        colorButton.button->setStyleSheet("QPushButton { background-color: transparent; border: none; }");
        colorButton.color = m_buttonColors[i];

        m_colorButtons.append(colorButton);

        connect(button, &QPushButton::clicked, this, &ColorPickerCtrl::onColorButtonClicked);
    }
}

void ColorPickerCtrl::clearZone()
{
    QGridLayout *layout = static_cast<QGridLayout *>(this->layout());
    QLayoutItem *item;
    while ((item = layout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
}

void ColorPickerCtrl::onColorButtonClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button) return;

    int index = -1;
    for (int i = 0; i < m_colorButtons.size(); ++i) {
        if (m_colorButtons[i].button == button) {
            index = i;
            break;
        }
    }

    QColor initialColor = m_buttonColors[index];
    QColor selectedColor = QColorDialog::getColor(initialColor, this, "选择颜色", QColorDialog::ShowAlphaChannel);

    if (selectedColor.isValid()) {
        m_buttonColors[index] = selectedColor;
        m_colorButtons[index].color = selectedColor;
        button->update();  // 重新绘制按钮

        emit colorSelected(selectedColor, index);  // 发出颜色选择信号
    }
}

void ColorPickerCtrl::updateButtonColor(QColor color, int index)
{
    if (color.isValid()) {
        m_buttonColors[index] = color;
        m_colorButtons[index].color = color;
        m_colorButtons[index].button->update();  // 重新绘制按钮
    }
}

void ColorPickerCtrl::refreshColorPalette(const QVector<QColor> &colors)
{
    m_buttonColors = colors;

    // 更新按钮颜色并重新绘制
    for (int i = 0; i < m_colorButtons.size(); ++i) {
        m_colorButtons[i].color = m_buttonColors[i];
        m_colorButtons[i].button->update();
    }
}

void ColorPickerCtrl::refreshColorSwitchSelected(int index)
{
    if (index >= 0 && index < m_colorButtons.size()) {
        m_currentIndex = index;
        for (auto &colorButton : m_colorButtons) {
            colorButton.button->update();
        }
    }
}

void ColorPickerCtrl::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    QPainter painter(this);
    for (int i = 0; i < m_colorButtons.size(); ++i) {
        QPushButton *button = m_colorButtons[i].button;
        QRect buttonRect = button->geometry();

        QColor color = m_colorButtons[i].color;
        painter.fillRect(buttonRect, color);

        if (i == m_currentIndex) {
            painter.setPen(QPen(Qt::magenta, 2));  // 选中按钮的边框颜色
        } else {
            painter.setPen(QPen(Qt::gray, 1));     // 普通按钮的边框颜色
        }
        painter.drawRect(buttonRect);
    }
}
