#ifndef COLORPICKERCTRL_H
#define COLORPICKERCTRL_H

#include <QWidget>
#include <QPushButton>
#include <QColorDialog>
#include <QVector>
// µ÷ÓÃ
//QVector<QColor> colors = {
//    Qt::red, Qt::green, Qt::blue, Qt::yellow, Qt::cyan, Qt::magenta, Qt::gray,
//    Qt::darkRed, Qt::darkGreen, Qt::darkBlue, Qt::darkYellow, Qt::darkCyan,
//    Qt::darkMagenta, Qt::lightGray, QColor(255, 128, 0), QColor(128, 0, 255),
//    QColor(0, 255, 128), QColor(128, 255, 0), QColor(255, 0, 128), QColor(0, 128, 255),
//    QColor(128, 255, 255), QColor(255, 255, 128), QColor(128, 128, 255), QColor(255, 128, 255),
//    QColor(192, 192, 192), QColor(128, 128, 128), QColor(64, 64, 64), QColor(255, 64, 64),
//    QColor(64, 255, 64), QColor(64, 64, 255), QColor(255, 128, 64), QColor(64, 255, 128),
//    Qt::red, Qt::green, Qt::blue, Qt::yellow, Qt::cyan, Qt::magenta, Qt::gray,
//    Qt::darkRed, Qt::darkGreen, Qt::darkBlue, Qt::darkYellow, Qt::darkCyan,
//    Qt::darkMagenta, Qt::lightGray, QColor(255, 128, 0), QColor(128, 0, 255),
//    QColor(0, 255, 128), QColor(128, 255, 0), QColor(255, 0, 128), QColor(0, 128, 255),
//    QColor(128, 255, 255), QColor(255, 255, 128), QColor(128, 128, 255), QColor(255, 128, 255),
//    QColor(192, 192, 192), QColor(128, 128, 128), QColor(64, 64, 64), QColor(255, 64, 64),
//    QColor(64, 255, 64), QColor(64, 64, 255), QColor(255, 128, 64), QColor(64, 255, 128)
//};

//ui->colorPicker->setColorButtonCount(64,colors);

struct ColorButton {
    QPushButton *button;
    QColor color;
};

class ColorPickerCtrl : public QWidget
{
    Q_OBJECT

public:
    explicit ColorPickerCtrl(QWidget *parent = nullptr);
    ~ColorPickerCtrl();

    void setColorButtonCount(int count, int buttonCount, const QVector<QColor>& colors);
    void refreshColorPalette(const QVector<QColor>& colors);
    void refreshColorSwitchSelected(int index);
    void updateButtonColor(QColor color, int index);

signals:
    void colorSelected(const QColor &color, int index);

private slots:
    void onColorButtonClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void initializeButtons();
    void clearZone();

private:
    QVector<ColorButton> m_colorButtons;
    int m_nColorButtonCount;
    int m_nColorButtonMargin;
    QVector<QColor> m_buttonColors;
    int m_currentIndex;
};

#endif // COLORPICKERCTRL_H
