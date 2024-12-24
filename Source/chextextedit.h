// CHexTextEdit.h
#ifndef CHEXTEXTEDIT_H
#define CHEXTEXTEDIT_H

#include <QTextEdit>

class CHexTextEdit : public QTextEdit {
    Q_OBJECT

public:
    explicit CHexTextEdit(QWidget *parent = nullptr);
    virtual ~CHexTextEdit() {}

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void insertFromMimeData(const QMimeData *source) override;

private:
    void formatHexText();
    QString formatHexString(const QString& input);
    bool isValidHexString(const QString& text);
};

#endif // CHEXTEXTEDIT_H
