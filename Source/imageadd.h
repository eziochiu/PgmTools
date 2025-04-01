#ifndef IMAGEADD_H
#define IMAGEADD_H

#include <QDialog>

class PGMTool;

namespace Ui {
class ImageAdd;
}

class ImageAdd : public QDialog
{
    Q_OBJECT

public:
    explicit ImageAdd(QWidget *parent = nullptr);
    ~ImageAdd();
    void setupUI();

private slots:
    void on_openImageDirBtn_clicked();

    void on_ImportBtn_clicked();

    void on_LookBtn_clicked();

    void on_NextBtn_clicked();

    void onTypeButtonClicked(int id);

private:
    enum ImportType {
        Type1 = 0,
        Type2,
        Type3,
    };

    ImportType m_ImportType;
    Ui::ImageAdd *ui;
    PGMTool *m_mainWindow;  // 保存主窗口指针
};

#endif // IMAGEADD_H
