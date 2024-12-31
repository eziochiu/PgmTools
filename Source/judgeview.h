#ifndef JUDGEVIEW_H
#define JUDGEVIEW_H

#include <QDialog>

namespace Ui {
class JudgeView;
}

class JudgeView : public QDialog
{
    Q_OBJECT

public:
    explicit JudgeView(QWidget *parent = nullptr);
    ~JudgeView();

private:
    Ui::JudgeView *ui;
};

#endif // JUDGEVIEW_H
