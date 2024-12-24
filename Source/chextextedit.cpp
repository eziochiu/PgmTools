// CHexTextEdit.cpp
#include "CHexTextEdit.h"
#include <QKeyEvent>
#include <QRegularExpression>
#include <QMimeData>

CHexTextEdit::CHexTextEdit(QWidget *parent) : QTextEdit(parent) {
    document()->setUndoRedoEnabled(true);
}

void CHexTextEdit::keyPressEvent(QKeyEvent *event) {
    QString keyText = event->text();
    QRegularExpression hexRegex("[0-9A-Fa-f]");

    // 处理方向键
    if (event->key() == Qt::Key_Left ||
        event->key() == Qt::Key_Right ||
        event->key() == Qt::Key_Up ||
        event->key() == Qt::Key_Down ||
        event->key() == Qt::Key_Home ||
        event->key() == Qt::Key_End) {
        QTextEdit::keyPressEvent(event);
        return;
    }
    else if (hexRegex.match(keyText).hasMatch()) {
        // 原有的十六进制输入处理代码...
        QTextCursor cursor = textCursor();
        cursor.beginEditBlock();

        QString currentText = toPlainText().remove(" ");
        QString newChar = keyText.toUpper();

        int selectionStart = cursor.selectionStart();
        int selectionEnd = cursor.selectionEnd();

        int realSelectionStart = 0;
        int realSelectionEnd = 0;
        QString text = toPlainText();
        for (int i = 0; i < text.length(); i++) {
            if (i < selectionStart && text[i] != ' ') {
                realSelectionStart++;
            }
            if (i < selectionEnd && text[i] != ' ') {
                realSelectionEnd++;
            }
        }

        if (cursor.hasSelection()) {
            currentText.remove(realSelectionStart, realSelectionEnd - realSelectionStart);
        }

        currentText.insert(realSelectionStart, newChar);

        QString formattedText = formatHexString(currentText);
        cursor.select(QTextCursor::Document);
        cursor.removeSelectedText();
        cursor.insertText(formattedText);

        int newPosition = (realSelectionStart + 1) * 3 / 2;
        if ((realSelectionStart + 1) % 2 == 0) newPosition--;
        cursor.setPosition(newPosition);
        setTextCursor(cursor);

        cursor.endEditBlock();
    }
    else if (event->key() == Qt::Key_Backspace || event->key() == Qt::Key_Delete) {
        QTextCursor cursor = textCursor();
        cursor.beginEditBlock();

        if (cursor.hasSelection()) {
            cursor.removeSelectedText();
        } else {
            QTextEdit::keyPressEvent(event);
        }

        QString currentText = toPlainText().remove(" ");
        QString formattedText = formatHexString(currentText);

        cursor.select(QTextCursor::Document);
        cursor.removeSelectedText();
        cursor.insertText(formattedText);

        cursor.endEditBlock();
    }
    else if (event->modifiers() & Qt::ControlModifier) {
        switch (event->key()) {
        case Qt::Key_A:
            selectAll();
            return;
        case Qt::Key_C:
            copy();
            return;
        case Qt::Key_V:
            paste();
            return;
        case Qt::Key_X:
            cut();
            return;
        case Qt::Key_Z:
            undo();
            return;
        case Qt::Key_Y:
            redo();
            return;
        default:
            QTextEdit::keyPressEvent(event);
            return;
        }
    }
    else {
        event->ignore();
    }
}

void CHexTextEdit::formatHexText() {
    QTextCursor cursor = textCursor();
    cursor.beginEditBlock();

    QString currentText = toPlainText().remove(" ");
    QString formattedText = formatHexString(currentText);

    // 保存当前位置
    int position = cursor.position();

    // 使用cursor替换文本
    cursor.select(QTextCursor::Document);
    cursor.removeSelectedText();
    cursor.insertText(formattedText);

    // 恢复光标位置
    cursor.setPosition(qMin(position, formattedText.length()));
    setTextCursor(cursor);

    cursor.endEditBlock();
}

void CHexTextEdit::insertFromMimeData(const QMimeData *source) {
    if (source->hasText()) {
        QTextCursor cursor = textCursor();
        cursor.beginEditBlock();

        QString pastedText = source->text().toUpper();
        QString hexText;
        QRegularExpression hexRegex("[0-9A-F]");
        for (const QChar& ch : pastedText) {
            if (hexRegex.match(QString(ch)).hasMatch()) {
                hexText += ch;
            }
        }

        if (!hexText.isEmpty()) {
            QString formattedText = formatHexString(hexText);
            cursor.insertText(formattedText);
        }

        cursor.endEditBlock();
    }
}

QString CHexTextEdit::formatHexString(const QString& input) {
    QString result;
    for (int i = 0; i < input.length(); i++) {
        result += input[i];
        if (i % 2 == 1 && i < input.length() - 1) {
            result += " ";
        }
    }
    return result;
}

bool CHexTextEdit::isValidHexString(const QString& text) {
    QRegularExpression hexRegex("^[0-9A-F]*$");
    return hexRegex.match(text).hasMatch();
}
