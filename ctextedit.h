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
};

#endif // CTEXTEDIT_H
