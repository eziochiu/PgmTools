/********************************************************************************
** Form generated from reading UI file 'coordinatecalculator.ui'
**
** Created by: Qt User Interface Compiler version 6.2.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COORDINATECALCULATOR_H
#define UI_COORDINATECALCULATOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>

QT_BEGIN_NAMESPACE

class Ui_CoordinateCalculator
{
public:

    void setupUi(QDialog *CoordinateCalculator)
    {
        if (CoordinateCalculator->objectName().isEmpty())
            CoordinateCalculator->setObjectName(QString::fromUtf8("CoordinateCalculator"));
        CoordinateCalculator->resize(400, 300);

        retranslateUi(CoordinateCalculator);

        QMetaObject::connectSlotsByName(CoordinateCalculator);
    } // setupUi

    void retranslateUi(QDialog *CoordinateCalculator)
    {
        CoordinateCalculator->setWindowTitle(QCoreApplication::translate("CoordinateCalculator", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CoordinateCalculator: public Ui_CoordinateCalculator {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COORDINATECALCULATOR_H
