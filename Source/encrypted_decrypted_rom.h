#ifndef ENCRYPTED_DECRYPTED_ROM_H
#define ENCRYPTED_DECRYPTED_ROM_H

#include <QDialog>
#include <QFile>


#include "Source/CommonHeader.h"

namespace Ui {
class encrypted_decrypted_ROM;
}

class encrypted_decrypted_ROM : public QDialog
{
    Q_OBJECT

public:
    explicit encrypted_decrypted_ROM(QWidget *parent = nullptr);
    ~encrypted_decrypted_ROM();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_comboBox_activated(int index);

    void on_comboBox_currentIndexChanged(int index);

    void processRomFile();

    void on_k_ImportBtn_clicked();

    void on_kOpenMromPathBtn_clicked();

    void on_kOpenSndPathBtn_clicked();


    void on_test_JoinPic_clicked();

private:
    Ui::encrypted_decrypted_ROM *ui;
    void dumpPromHex(const QString& promHex);
    void findAllFiles(const QString& path, QStringList& filenames);
    QString getPromHex(uint baseAddr, uint length, const QString& fileName);
    qint64 writeFileToMrom(QFile& mromFile, const QString& filePath, int blankAddress);
    HANDLE haGame;
    DWORD dwGame;
};

#endif // ENCRYPTED_DECRYPTED_ROM_H
