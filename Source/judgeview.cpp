#include "judgeview.h"
#include "ui_judgeview.h"

JudgeView::JudgeView(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::JudgeView)
{
    ui->setupUi(this);
}

JudgeView::~JudgeView()
{
    delete ui;
}
