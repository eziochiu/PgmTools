#include "coordinatecalculator.h"
#include "ui_coordinatecalculator.h"

CoordinateCalculator::CoordinateCalculator(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CoordinateCalculator)
{
    ui->setupUi(this);
}

CoordinateCalculator::~CoordinateCalculator()
{
    delete ui;
}
