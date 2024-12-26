#include "CTextEdit.h"
#include <QKeyEvent>
#include <QRegularExpression>

CTextEdit::CTextEdit(QWidget *parent) : QTextEdit(parent) {
}

void CTextEdit::keyPressEvent(QKeyEvent *event) {
    // 获取按键的字符
    QString keyText = event->text();

    // 正则表达式，限制只能输入十六进制字符 0-9, A-F, a-f
    QRegularExpression hexRegex("[0-9A-Fa-f]");

    // 检查输入的字符是否匹配十六进制格式
    if (hexRegex.match(keyText).hasMatch() || event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete) {
        // 如果是合法的十六进制字符或删除键，调用基类的处理
        QTextEdit::keyPressEvent(event);
    } else if (event->modifiers() & Qt::ControlModifier) {
        // 处理 Ctrl+A, Ctrl+C, Ctrl+V, Ctrl+X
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
            cut(); // 剪切选定文本
            return;
        }
    } else {
        // 如果输入的不是十六进制字符，则忽略该输入
        event->ignore();
    }
}
