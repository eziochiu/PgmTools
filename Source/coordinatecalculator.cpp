#include "coordinatecalculator.h"
#include "ui_coordinatecalculator.h"

CoordinateCalculator::CoordinateCalculator(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CoordinateCalculator)
{
    ui->setupUi(this);
    ui->k_imageView->setBorderVisible(true);
    ui->k_imageView->setCrossLineVisible(true);
}

CoordinateCalculator::~CoordinateCalculator()
{
    delete ui;
}

void CoordinateCalculator::on_recoverBtn_pressed()
{

}

void CoordinateCalculator::on_recoverAllBtn_pressed()
{

}

void CoordinateCalculator::on_outputBtn_pressed()
{

}

