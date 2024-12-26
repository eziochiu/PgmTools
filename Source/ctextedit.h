#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H

#include <QTextEdit>
#include <QKeyEvent>

class CTextEdit : public QTextEdit {
    Q_OBJECT

public:
    explicit CTextEdit(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void adjustFontSize();
    QFont originalFont;
};

#endif // CTEXTEDIT_H
