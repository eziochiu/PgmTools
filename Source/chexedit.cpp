#include "CHexEdit.h"

CHexEdit::CHexEdit(QWidget *parent) : QLineEdit(parent) {
    // 设置正则表达式验证，只允许输入 0-9, A-F, a-f
    QRegularExpression  regExp("[0-9A-Fa-f,]*");
    setValidator(new QRegularExpressionValidator(regExp, this));
}

void CHexEdit::keyPressEvent(QKeyEvent *event) {
    // 处理 Ctrl+A, Ctrl+C, Ctrl+V, Ctrl+X
    if (event->modifiers() & Qt::ControlModifier) {
        switch (event->key()) {
        case Qt::Key_A:
            selectAll(); // 全选文本
            return;
        case Qt::Key_C:
            copy(); // 复制选定文本
            return;
        case Qt::Key_V:
            paste(); // 从剪贴板粘贴文本
            return;
        case Qt::Key_X:
            cut(); // 从剪贴板剪切文本
            return;
        }
    }
    QLineEdit::keyPressEvent(event); // 调用基类处理
}

void CHexEdit::resizeEvent(QResizeEvent *event) {
    QLineEdit::resizeEvent(event);
    // 调整文本位置（如需要，可以自定义边距等）
    QMargins margins = textMargins();
    setTextMargins(margins.left(), (height() - fontMetrics().height()) / 2 - 3, margins.right(), margins.bottom());
}
