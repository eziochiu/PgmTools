#ifndef CHEXEDIT_H
#define CHEXEDIT_H

#include <QLineEdit>
#include <QKeyEvent>
#include <QRegularExpressionValidator>

class CHexEdit : public QLineEdit {
    Q_OBJECT

public:
    explicit CHexEdit(QWidget *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
};

#endif // CHEXEDIT_H
