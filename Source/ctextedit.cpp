#include "CTextEdit.h"
#include <QKeyEvent>
#include <QRegularExpression>

CTextEdit::CTextEdit(QWidget *parent) : QTextEdit(parent) {
    originalFont = font();
    originalFont.setFamily("Monospace");  // 使用通用等宽字体系列
    originalFont.setStyleHint(QFont::Monospace);
    setFont(originalFont);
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

void CTextEdit::resizeEvent(QResizeEvent *event) {
    QTextEdit::resizeEvent(event);
    adjustFontSize();
}

void CTextEdit::adjustFontSize() {
    // 获取文本编辑器的大小
    int editorWidth = viewport()->width();
    int editorHeight = viewport()->height();

    // 计算一行文本的大约字符数（假设每组4个字符，12组，加上空格）
    int charsPerLine = 12 * 4 + 11;  // 48个字符加11个空格

    // 计算合适的字体大小
    QFont currentFont = font();
    int fontSize = 1;

    while (fontSize < 72) {  // 设置一个最大字体尺寸限制
        currentFont.setPointSize(fontSize);
        QFontMetrics fm(currentFont);

        // 检查文本宽度
        int textWidth = fm.horizontalAdvance(QString(charsPerLine, 'W'));  // 使用'W'作为最宽字符参考
        int textHeight = fm.height();

        // 如果文本太大，使用上一个字体大小
        if (textWidth > editorWidth || textHeight > editorHeight / 3) {  // 假设至少显示3行
            fontSize--;
            if (fontSize < 1) fontSize = 1;
            currentFont.setPointSize(fontSize);
            break;
        }

        fontSize++;
    }

    setFont(currentFont);
}
