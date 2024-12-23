#ifndef COORDINATECALCULATOR_H
#define COORDINATECALCULATOR_H

#include <QDialog>

namespace Ui {
class CoordinateCalculator;
}

class CoordinateCalculator : public QDialog
{
    Q_OBJECT

public:
    explicit CoordinateCalculator(QWidget *parent = nullptr);
    ~CoordinateCalculator();

private:
    Ui::CoordinateCalculator *ui;
};

#endif // COORDINATECALCULATOR_H
