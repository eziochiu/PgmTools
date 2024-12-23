/********************************************************************************
** Form generated from reading UI file 'imagelookup.ui'
**
** Created by: Qt User Interface Compiler version 6.2.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IMAGELOOKUP_H
#define UI_IMAGELOOKUP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <imagewidget.h>

QT_BEGIN_NAMESPACE

class Ui_ImageLookup
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget;
    QGridLayout *gridLayout_2;
    QLabel *kTipsStatic;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout;
    QFrame *frame_5;
    QGridLayout *gridLayout_4;
    ImageWidget *charWidget;
    QFrame *frame_6;
    QVBoxLayout *verticalLayout_2;
    QFrame *frame_7;
    QGridLayout *gridLayout;
    ImageWidget *WEAPON;
    QGridLayout *gridLayout_5;
    QLabel *kWeaponStatic;
    QFrame *frame_8;
    QGridLayout *gridLayout_3;
    ImageWidget *WEAPON2;
    QGridLayout *gridLayout_6;
    QLabel *kWeaponStatic2;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QPushButton *kWeapon1Btn;
    QPushButton *kWeapon2Btn;
    QPushButton *kPreWeBtn;
    QPushButton *kNextWeBtn;
    QWidget *widget_4;
    QVBoxLayout *verticalLayout_3;
    QProgressBar *m_Progress;
    QWidget *widget_9;
    QHBoxLayout *horizontalLayout_3;
    QRadioButton *k1XButton;
    QRadioButton *k2XButton;
    QRadioButton *k3XButton;
    QRadioButton *k4XButton;
    QWidget *widget_10;
    QCheckBox *kCommbonCheck;
    QPushButton *pushButton_4;
    QPushButton *pushButton_3;
    QButtonGroup *scaleButtonGroup;

    void setupUi(QDialog *ImageLookup)
    {
        if (ImageLookup->objectName().isEmpty())
            ImageLookup->setObjectName(QString::fromUtf8("ImageLookup"));
        ImageLookup->resize(600, 450);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(ImageLookup->sizePolicy().hasHeightForWidth());
        ImageLookup->setSizePolicy(sizePolicy);
        ImageLookup->setMinimumSize(QSize(600, 450));
        ImageLookup->setAutoFillBackground(false);
        verticalLayout = new QVBoxLayout(ImageLookup);
        verticalLayout->setSpacing(4);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(ImageLookup);
        widget->setObjectName(QString::fromUtf8("widget"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy1);
        widget->setMinimumSize(QSize(0, 0));
        QFont font;
        font.setPointSize(9);
        widget->setFont(font);
        gridLayout_2 = new QGridLayout(widget);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 5, 0);
        kTipsStatic = new QLabel(widget);
        kTipsStatic->setObjectName(QString::fromUtf8("kTipsStatic"));
        sizePolicy.setHeightForWidth(kTipsStatic->sizePolicy().hasHeightForWidth());
        kTipsStatic->setSizePolicy(sizePolicy);
        kTipsStatic->setFont(font);
        kTipsStatic->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        gridLayout_2->addWidget(kTipsStatic, 0, 0, 1, 1);


        verticalLayout->addWidget(widget);

        widget_2 = new QWidget(ImageLookup);
        widget_2->setObjectName(QString::fromUtf8("widget_2"));
        sizePolicy.setHeightForWidth(widget_2->sizePolicy().hasHeightForWidth());
        widget_2->setSizePolicy(sizePolicy);
        widget_2->setMinimumSize(QSize(0, 0));
        widget_2->setFont(font);
        horizontalLayout = new QHBoxLayout(widget_2);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(5, 0, 0, 0);
        frame_5 = new QFrame(widget_2);
        frame_5->setObjectName(QString::fromUtf8("frame_5"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy2.setHorizontalStretch(2);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(frame_5->sizePolicy().hasHeightForWidth());
        frame_5->setSizePolicy(sizePolicy2);
        frame_5->setFont(font);
        frame_5->setAutoFillBackground(true);
        frame_5->setFrameShape(QFrame::Box);
        frame_5->setFrameShadow(QFrame::Sunken);
        gridLayout_4 = new QGridLayout(frame_5);
        gridLayout_4->setSpacing(0);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        gridLayout_4->setContentsMargins(0, 0, 0, 0);
        charWidget = new ImageWidget(frame_5);
        charWidget->setObjectName(QString::fromUtf8("charWidget"));
        charWidget->setAutoFillBackground(false);

        gridLayout_4->addWidget(charWidget, 0, 0, 1, 1);


        horizontalLayout->addWidget(frame_5);

        frame_6 = new QFrame(widget_2);
        frame_6->setObjectName(QString::fromUtf8("frame_6"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy3.setHorizontalStretch(1);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(frame_6->sizePolicy().hasHeightForWidth());
        frame_6->setSizePolicy(sizePolicy3);
        frame_6->setMinimumSize(QSize(0, 0));
        frame_6->setFont(font);
        verticalLayout_2 = new QVBoxLayout(frame_6);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 5, 0);
        frame_7 = new QFrame(frame_6);
        frame_7->setObjectName(QString::fromUtf8("frame_7"));
        frame_7->setFont(font);
        frame_7->setFrameShape(QFrame::Box);
        frame_7->setFrameShadow(QFrame::Raised);
        gridLayout = new QGridLayout(frame_7);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        WEAPON = new ImageWidget(frame_7);
        WEAPON->setObjectName(QString::fromUtf8("WEAPON"));
        gridLayout_5 = new QGridLayout(WEAPON);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        gridLayout_5->setContentsMargins(0, 0, 0, 0);
        kWeaponStatic = new QLabel(WEAPON);
        kWeaponStatic->setObjectName(QString::fromUtf8("kWeaponStatic"));
        kWeaponStatic->setSizeIncrement(QSize(0, 0));
        kWeaponStatic->setBaseSize(QSize(0, 0));
        QFont font1;
        font1.setPointSize(10);
        kWeaponStatic->setFont(font1);
        kWeaponStatic->setAutoFillBackground(true);
        kWeaponStatic->setFrameShape(QFrame::NoFrame);
        kWeaponStatic->setFrameShadow(QFrame::Raised);
        kWeaponStatic->setAlignment(Qt::AlignCenter);

        gridLayout_5->addWidget(kWeaponStatic, 0, 0, 1, 1);


        gridLayout->addWidget(WEAPON, 0, 0, 1, 1);


        verticalLayout_2->addWidget(frame_7);

        frame_8 = new QFrame(frame_6);
        frame_8->setObjectName(QString::fromUtf8("frame_8"));
        frame_8->setFont(font);
        frame_8->setFrameShape(QFrame::Box);
        frame_8->setFrameShadow(QFrame::Raised);
        gridLayout_3 = new QGridLayout(frame_8);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        WEAPON2 = new ImageWidget(frame_8);
        WEAPON2->setObjectName(QString::fromUtf8("WEAPON2"));
        gridLayout_6 = new QGridLayout(WEAPON2);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        gridLayout_6->setContentsMargins(0, 0, 0, 0);
        kWeaponStatic2 = new QLabel(WEAPON2);
        kWeaponStatic2->setObjectName(QString::fromUtf8("kWeaponStatic2"));
        kWeaponStatic2->setSizeIncrement(QSize(1, 1));
        kWeaponStatic2->setBaseSize(QSize(0, 0));
        kWeaponStatic2->setFont(font1);
        kWeaponStatic2->setAutoFillBackground(true);
        kWeaponStatic2->setFrameShape(QFrame::NoFrame);
        kWeaponStatic2->setFrameShadow(QFrame::Raised);
        kWeaponStatic2->setAlignment(Qt::AlignCenter);

        gridLayout_6->addWidget(kWeaponStatic2, 0, 0, 1, 1);


        gridLayout_3->addWidget(WEAPON2, 0, 0, 1, 1);


        verticalLayout_2->addWidget(frame_8);


        horizontalLayout->addWidget(frame_6);


        verticalLayout->addWidget(widget_2);

        widget_3 = new QWidget(ImageLookup);
        widget_3->setObjectName(QString::fromUtf8("widget_3"));
        sizePolicy1.setHeightForWidth(widget_3->sizePolicy().hasHeightForWidth());
        widget_3->setSizePolicy(sizePolicy1);
        widget_3->setMinimumSize(QSize(0, 0));
        widget_3->setFont(font);
        horizontalLayout_2 = new QHBoxLayout(widget_3);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(5, 0, 5, 0);
        label_3 = new QLabel(widget_3);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setFont(font);
        label_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_2->addWidget(label_3);

        kWeapon1Btn = new QPushButton(widget_3);
        kWeapon1Btn->setObjectName(QString::fromUtf8("kWeapon1Btn"));
        QSizePolicy sizePolicy4(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(kWeapon1Btn->sizePolicy().hasHeightForWidth());
        kWeapon1Btn->setSizePolicy(sizePolicy4);
        kWeapon1Btn->setFont(font);
        kWeapon1Btn->setAutoDefault(false);

        horizontalLayout_2->addWidget(kWeapon1Btn);

        kWeapon2Btn = new QPushButton(widget_3);
        kWeapon2Btn->setObjectName(QString::fromUtf8("kWeapon2Btn"));
        sizePolicy4.setHeightForWidth(kWeapon2Btn->sizePolicy().hasHeightForWidth());
        kWeapon2Btn->setSizePolicy(sizePolicy4);
        kWeapon2Btn->setFont(font);
        kWeapon2Btn->setAutoDefault(false);

        horizontalLayout_2->addWidget(kWeapon2Btn);

        kPreWeBtn = new QPushButton(widget_3);
        kPreWeBtn->setObjectName(QString::fromUtf8("kPreWeBtn"));
        sizePolicy4.setHeightForWidth(kPreWeBtn->sizePolicy().hasHeightForWidth());
        kPreWeBtn->setSizePolicy(sizePolicy4);
        QFont font2;
        font2.setPointSize(9);
        font2.setKerning(true);
        kPreWeBtn->setFont(font2);
        kPreWeBtn->setAutoDefault(false);

        horizontalLayout_2->addWidget(kPreWeBtn);

        kNextWeBtn = new QPushButton(widget_3);
        kNextWeBtn->setObjectName(QString::fromUtf8("kNextWeBtn"));
        sizePolicy4.setHeightForWidth(kNextWeBtn->sizePolicy().hasHeightForWidth());
        kNextWeBtn->setSizePolicy(sizePolicy4);
        kNextWeBtn->setFont(font);
        kNextWeBtn->setAutoDefault(false);

        horizontalLayout_2->addWidget(kNextWeBtn);


        verticalLayout->addWidget(widget_3);

        widget_4 = new QWidget(ImageLookup);
        widget_4->setObjectName(QString::fromUtf8("widget_4"));
        sizePolicy1.setHeightForWidth(widget_4->sizePolicy().hasHeightForWidth());
        widget_4->setSizePolicy(sizePolicy1);
        widget_4->setMinimumSize(QSize(0, 0));
        widget_4->setFont(font);
        verticalLayout_3 = new QVBoxLayout(widget_4);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(5, 0, 5, 5);
        m_Progress = new QProgressBar(widget_4);
        m_Progress->setObjectName(QString::fromUtf8("m_Progress"));
        m_Progress->setMinimumSize(QSize(0, 5));
        m_Progress->setMaximumSize(QSize(16777215, 5));
        m_Progress->setBaseSize(QSize(0, 0));
        m_Progress->setFont(font);
        m_Progress->setValue(0);
        m_Progress->setTextVisible(false);

        verticalLayout_3->addWidget(m_Progress);

        widget_9 = new QWidget(widget_4);
        widget_9->setObjectName(QString::fromUtf8("widget_9"));
        widget_9->setFont(font);
        horizontalLayout_3 = new QHBoxLayout(widget_9);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(5, 0, 5, 0);
        k1XButton = new QRadioButton(widget_9);
        scaleButtonGroup = new QButtonGroup(ImageLookup);
        scaleButtonGroup->setObjectName(QString::fromUtf8("scaleButtonGroup"));
        scaleButtonGroup->addButton(k1XButton);
        k1XButton->setObjectName(QString::fromUtf8("k1XButton"));
        sizePolicy4.setHeightForWidth(k1XButton->sizePolicy().hasHeightForWidth());
        k1XButton->setSizePolicy(sizePolicy4);
        k1XButton->setFont(font);
        k1XButton->setChecked(true);

        horizontalLayout_3->addWidget(k1XButton);

        k2XButton = new QRadioButton(widget_9);
        scaleButtonGroup->addButton(k2XButton);
        k2XButton->setObjectName(QString::fromUtf8("k2XButton"));
        sizePolicy4.setHeightForWidth(k2XButton->sizePolicy().hasHeightForWidth());
        k2XButton->setSizePolicy(sizePolicy4);
        k2XButton->setFont(font);

        horizontalLayout_3->addWidget(k2XButton);

        k3XButton = new QRadioButton(widget_9);
        scaleButtonGroup->addButton(k3XButton);
        k3XButton->setObjectName(QString::fromUtf8("k3XButton"));
        sizePolicy4.setHeightForWidth(k3XButton->sizePolicy().hasHeightForWidth());
        k3XButton->setSizePolicy(sizePolicy4);
        k3XButton->setFont(font);

        horizontalLayout_3->addWidget(k3XButton);

        k4XButton = new QRadioButton(widget_9);
        scaleButtonGroup->addButton(k4XButton);
        k4XButton->setObjectName(QString::fromUtf8("k4XButton"));
        sizePolicy4.setHeightForWidth(k4XButton->sizePolicy().hasHeightForWidth());
        k4XButton->setSizePolicy(sizePolicy4);
        k4XButton->setFont(font);

        horizontalLayout_3->addWidget(k4XButton);

        widget_10 = new QWidget(widget_9);
        widget_10->setObjectName(QString::fromUtf8("widget_10"));
        widget_10->setFont(font);

        horizontalLayout_3->addWidget(widget_10);

        kCommbonCheck = new QCheckBox(widget_9);
        kCommbonCheck->setObjectName(QString::fromUtf8("kCommbonCheck"));
        sizePolicy4.setHeightForWidth(kCommbonCheck->sizePolicy().hasHeightForWidth());
        kCommbonCheck->setSizePolicy(sizePolicy4);
        kCommbonCheck->setFont(font);
        kCommbonCheck->setTristate(false);

        horizontalLayout_3->addWidget(kCommbonCheck);

        pushButton_4 = new QPushButton(widget_9);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        sizePolicy4.setHeightForWidth(pushButton_4->sizePolicy().hasHeightForWidth());
        pushButton_4->setSizePolicy(sizePolicy4);
        pushButton_4->setFont(font);
        pushButton_4->setAutoDefault(false);

        horizontalLayout_3->addWidget(pushButton_4);

        pushButton_3 = new QPushButton(widget_9);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        sizePolicy4.setHeightForWidth(pushButton_3->sizePolicy().hasHeightForWidth());
        pushButton_3->setSizePolicy(sizePolicy4);
        pushButton_3->setFont(font);
        pushButton_3->setAutoDefault(false);

        horizontalLayout_3->addWidget(pushButton_3);


        verticalLayout_3->addWidget(widget_9);


        verticalLayout->addWidget(widget_4);


        retranslateUi(ImageLookup);

        QMetaObject::connectSlotsByName(ImageLookup);
    } // setupUi

    void retranslateUi(QDialog *ImageLookup)
    {
        ImageLookup->setWindowTitle(QCoreApplication::translate("ImageLookup", "Dialog", nullptr));
        kTipsStatic->setText(QString());
        kWeaponStatic->setText(QCoreApplication::translate("ImageLookup", "\346\227\240\346\255\246\345\231\250\345\233\276\347\211\207", nullptr));
        kWeaponStatic2->setText(QCoreApplication::translate("ImageLookup", "\346\227\240\346\255\246\345\231\250\345\233\276\347\211\207", nullptr));
        label_3->setText(QCoreApplication::translate("ImageLookup", "\342\206\221 \344\270\212\344\270\200\345\274\240 | \342\206\223\344\270\213\344\270\200\345\274\240 | \342\206\220 \344\270\21210\345\274\240 | \342\206\222 \344\270\21310\345\274\240 | PgUp \347\275\256\351\241\266 | PgDn \347\275\256\345\272\225", nullptr));
        kWeapon1Btn->setText(QCoreApplication::translate("ImageLookup", "\345\257\274\345\215\225\345\274\240\346\255\246\345\231\250", nullptr));
        kWeapon2Btn->setText(QCoreApplication::translate("ImageLookup", "\345\257\274\345\205\250\351\203\250\346\255\246\345\231\250", nullptr));
        kPreWeBtn->setText(QCoreApplication::translate("ImageLookup", "\342\206\220", nullptr));
        kNextWeBtn->setText(QCoreApplication::translate("ImageLookup", "\342\206\222", nullptr));
        k1XButton->setText(QCoreApplication::translate("ImageLookup", "1x", nullptr));
        k2XButton->setText(QCoreApplication::translate("ImageLookup", "2x", nullptr));
        k3XButton->setText(QCoreApplication::translate("ImageLookup", "3x", nullptr));
        k4XButton->setText(QCoreApplication::translate("ImageLookup", "4x", nullptr));
        kCommbonCheck->setText(QCoreApplication::translate("ImageLookup", "\346\213\274\345\220\210\346\255\246\345\231\250", nullptr));
        pushButton_4->setText(QCoreApplication::translate("ImageLookup", "\345\257\274\345\207\272\345\215\225\345\274\240", nullptr));
        pushButton_3->setText(QCoreApplication::translate("ImageLookup", "\345\257\274\345\207\272\345\205\250\351\203\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ImageLookup: public Ui_ImageLookup {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IMAGELOOKUP_H
