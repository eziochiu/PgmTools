#ifndef REPLEACEIMAGE_H
#define REPLEACEIMAGE_H

#include <QDialog>
#include <QShowEvent>
#include <QFileInfo>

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
    void UpdateAddress();
    QString imgpath1;
    uint32_t promAddr;   // 当前图片的PROM地址
    uint32_t bromAddr;   // 当前图片的BROM地址
    uint32_t aromAddr;   // 当前图片的AROM地址
    unsigned int base_index;//图片基址

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_NewBtn_clicked();

private:
    Ui::RepleaceImage *ui;
    PGMTool *m_mainWindow;
    void repleaceImage();
};

#endif // REPLEACEIMAGE_H
