#ifndef REPLEACEIMAGE_H
#define REPLEACEIMAGE_H

#include <QDialog>

class PGMTool;

namespace Ui {
class RepleaceImage;
}

class RepleaceImage : public QDialog
{
    Q_OBJECT

public:
    explicit RepleaceImage(QWidget *parent = nullptr);
    ~RepleaceImage();

private:
    Ui::RepleaceImage *ui;
    PGMTool *m_mainWindow;
};

#endif // REPLEACEIMAGE_H
