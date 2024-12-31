#include "judgeview.h"
#include "ui_judgeview.h"

JudgeView::JudgeView(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::JudgeView)
{
    ui->setupUi(this);
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
}

JudgeView::~JudgeView()
{
    delete ui;
}
