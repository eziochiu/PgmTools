#include "encrypted_decrypted_rom.h"
#include "ui_encrypted_decrypted_rom.h"

#include "Tools/decrypt_PROM_PGM_1.h"
#include "Tools/decrypt_PROM_PGM_2.h"

#include <stdio.h>
#include <QApplication>
#include <QFileDialog>
#include <QDebug>
#include <QComboBox>
#include <QVBoxLayout>
#include <QWidget>
#include <QDir>

#include "FileCache.h"

// Windows 平台需要的头文件
#ifdef Q_OS_WIN
#include <windows.h>
#endif

// Linux 平台需要的头文件
#ifdef Q_OS_LINUX
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/uio.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#endif

// macOS 平台需要的头文件
#ifdef Q_OS_MAC
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <mach/mach_init.h>
#include <mach/mach_traps.h>
#include <mach/mach_types.h>
#include <mach/vm_map.h>
#include <mach/vm_region.h>
#endif

encrypted_decrypted_ROM::encrypted_decrypted_ROM(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::encrypted_decrypted_ROM)
{
    ui->setupUi(this);
    ui->comboBox->clear();

    QString mycomboboxString="00.PGM1-三国战纪1(115/117/119)[kov]\r\n01.PGM1-三国战纪1(风云再起)[kovsh]\r\n02.PGM1-三国战纪1(乱世枭雄)[kovshp]\r\n03.PGM1-三国战纪2[kov2]\r\n04.PGM1-三国战纪2(群雄争霸)[kov2p]\r\n05.PGM1-神剑伏魔录[theglad]\r\n06.PGM1-西游释厄传(群魔乱舞)[oldsplus]\r\n07.PGM1-大家来找茬[photoy2k]\r\n08.PGM1-大家来找茬2[py2k2]\r\n09.PGM1-魔幻星座[pstar]\r\n10.PGM1-魔域战线[dfront]\r\n11.PGM1-怒首领蜂II[ddp2]\r\n12.PGM1-形意拳[mm]\r\n13.PGM1-傲剑狂刀(加强版)[killbldp]\r\n14.PGM1-圣魔世纪[svg]\r\n15.PGM1-圣魔世纪(PCB)[svgpcb]\r\n16.PGM1-绊地狱[ket]\r\n17.PGM1-长空少年(圣战之翼)[espgal]\r\n18.PGM1-开心6合1[happy6in1]\r\n19.PGM1-开心泡泡鱼2[puzzli2]\r\n20.PGM1-龙虎争霸3[lhzb3]\r\n21.PGM1-龙虎争霸4[lhzb4]\r\n22.PGM1-超级斗地主[sddz]\r\n23.PGM1-圣诞五线[sdwx]\r\n24.PGM1-hauntedh[hauntedh]\r\n25.PGM1-chessc2[chessc2]\r\n26.PGM1-快乐西游记[klxyj]\r\n27.PGM1-gonefsh2[gonefsh2]\r\n28.PGM1-满贯福星[mgfx]\r\n29.PGM1-fearless[fearless]\r\n30.PGM1-闪亮三合一[pgm3in1]\r\n31.PGM2-西游释厄传2[orleg2]\r\n32.PGM2-m312cn[m312cn]\r\n33.PGM2-cjddzsp[cjddzsp]\r\n34.PGM2-cjdh2[cjdh2]\r\n35.PGM2-三国战记3 V100[kov3 V100]\r\n36.PGM2-三国战记3 V102[kov3 V102]\r\n37.PGM2-三国战记3 V104[kov3 V104]\r\n38.PGM2-三国战记2盖世英雄[kov2nl]\r\n39.PGM2-ddpdoj[ddpdo]\r\n40.PGM2-加密-西游释厄传2[orleg2]\r\n41.PGM2-加密-m312cn[m312cn]\r\n42.PGM2-加密-cjddzsp[cjddzsp]\r\n43.PGM2-加密-cjdh2[cjdh2]\r\n44.PGM2-加密-三国战记3 V100[kov3 V100]\r\n45.PGM2-加密-三国战记3 V102[kov3 V102]\r\n46.PGM2-加密-三国战记3 V104[kov3 V104]\r\n47.PGM2-加密-三国战记2盖世英雄[kov2nl]\r\n48.PGM2-加密-ddpdoj[ddpdo]\r\n49.PGM1-傲剑狂刀[killbld/killbld104]\r\n50.PGM2-西游释厄传2 图形ROM[orleg2]\r\n51.PGM2-三国战记2盖世英雄 图形ROM[kov2nl]\r\n52.PGM2-三国战记3 图形ROM[kov3]\r\n53.PGM2-西游释厄传2-加密-图形ROM[orleg2]\r\n54.PGM2-三国战记2盖世英雄-加密-图形ROM[kov2nl]\r\n55.PGM2-三国战记3-加密-图形ROM[kov3]";
    QStringList stringlist=mycomboboxString.split("\r\n");


    ui->comboBox->addItems(stringlist);
    ui->comboBox->setCurrentIndex(0);
}

encrypted_decrypted_ROM::~encrypted_decrypted_ROM()
{
    delete ui;
}

void encrypted_decrypted_ROM::on_pushButton_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(nullptr,tr("请选择ROM文件"),"",tr("所有文件(*.*)"));
    if(!fileName.isEmpty())
    {
        ui->lineEdit_ROM_path->setText(fileName);//显示ROM路径
    }
}

void encrypted_decrypted_ROM::processRomFile()
{



    QString filePath = ui->lineEdit_ROM_path->text();

    if (filePath.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请先选择ROM文件!"));
        return;
    }

#ifdef Q_OS_WIN
    FILE *fp = _wfopen(filePath.toStdWString().c_str(), L"rb");
#else
    FILE *fp = fopen(filePath.toLocal8Bit().constData(), "rb");
#endif

    if (NULL == fp) {
        QMessageBox::warning(this, "警告", "无法打开ROM文件!");
        qDebug() << "无法打开ROM文件!\r\n" << filePath;
        return;
    }

    fseek(fp, 0, SEEK_END);
    int nLen = ftell(fp);
    rewind(fp);
    UINT8 *pucRom = new UINT8[nLen];
    fread(pucRom, 1, nLen, fp);
    fclose(fp);

    UINT16 *pus = (UINT16*)pucRom;
    int nSel = ui->comboBox->currentIndex();

    switch(nSel) {
    case 0:
        pgm_decrypt_kov(pus,nLen);
        break;
    case 1:
        pgm_decrypt_kovsh(pus,nLen);
        break;
    case 2:
        pgm_decrypt_kovshp(pus,nLen);
        break;
    case 3:
        pgm_decrypt_kov2(pus,nLen);
        break;
    case 4:
        pgm_decrypt_kov2p(pus,nLen);
        break;
    case 5:
        pgm_decrypt_theglad(pus,nLen);
        break;
    case 6:
        pgm_decrypt_oldsplus(pus,nLen);
        break;
    case 7:
        pgm_decrypt_photoy2k(pus,nLen);
        break;
    case 8:
        pgm_decrypt_py2k2(pus,nLen);
        break;
    case 9:
        pgm_decrypt_pstar(pus,nLen);
        break;
    case 10:
        pgm_decrypt_dfront(pus,nLen);
        break;
    case 11:
        pgm_decrypt_ddp2(pus,nLen);
        break;
    case 12:
        pgm_decrypt_mm(pus,nLen);
        break;
    case 13:
        pgm_decrypt_killbldp(pus,nLen);
        break;
    case 14:
        pgm_decrypt_svg(pus,nLen);
        break;
    case 15:
        pgm_decrypt_svgpcb(pus,nLen);
        break;
    case 16:
        pgm_decrypt_ket(pus,nLen);
        break;
    case 17:
        pgm_decrypt_espgal(pus,nLen);
        break;
    case 18:
        pgm_decrypt_happy6in1(pus,nLen);
        break;
    case 19:
        pgm_decrypt_puzzli2(pus,nLen);
        break;
    case 20:
        pgm_decrypt_lhzb3(pus,nLen);
        break;
    case 21:
        pgm_decrypt_lhzb4(pus,nLen);
        break;
    case 22:
        pgm_decrypt_sddz(pus,nLen);
        break;
    case 23:
        pgm_decrypt_sdwx(pus,nLen);
        break;
    case 24:
        pgm_decrypt_chessc2(pus,nLen);
        break;
    case 25:
        pgm_decrypt_kov(pus,nLen);
        break;
    case 26:
        pgm_decrypt_klxyj(pus,nLen);
        break;
    case 27:
        pgm_decrypt_gonefsh2(pus,nLen);
        break;
    case 28:
        pgm_decrypt_mgfx(pus,nLen);
        break;
    case 29:
        pgm_decrypt_fearless(pus,nLen);
        break;
    case 30:
        pgm_decrypt_pgm3in1(pus,nLen);
        break;
    case 31:
        decrypter_rom(pus,nLen,orleg2_key);
        break;
    case 32:
        decrypter_rom(pus,nLen,m312cn_key);
        break;
    case 33:
        decrypter_rom(pus,nLen,cjddzsp_key);
        break;
    case 34:
        decrypter_rom(pus,nLen,cjdh2_key);
        break;
    case 35: {
        UINT16 *pus_kov3=new UINT16[nLen/2];
        for (int i = 0; i < nLen/2; i++) {
            pus_kov3[i] = pus[i^0x3e8aa8]^0xc530;
        }
        memcpy(pus,pus_kov3,nLen);
        decrypter_rom(pus,nLen,kov3_key);
        delete [] pus_kov3;
        break;
    }
    case 36: {
        UINT16 *pus_kov3=new UINT16[nLen/2];
        for (int i = 0; i < nLen/2; i++) {
            pus_kov3[i] = pus[i^0x021d37]^0x81d0;
        }
        memcpy(pus,pus_kov3,nLen);
        decrypter_rom(pus,nLen,kov3_key);
        delete [] pus_kov3;
        break;
    }
    case 37: {
        UINT16 *pus_kov3=new UINT16[nLen/2];
        for (int i = 0; i < nLen/2; i++) {
            pus_kov3[i] = pus[i^0x18ec71]^0xb89d;
        }
        memcpy(pus,pus_kov3,nLen);
        decrypter_rom(pus,nLen,kov3_key);
        delete [] pus_kov3;
        break;
    }
    case 38:
        decrypter_rom(pus,nLen,kov2_key);
        break;
    case 39:
        decrypter_rom(pus,nLen,ddpdoj_key);
        break;
    case 40:
        decrypter_rom_encrypt(pus,nLen,orleg2_key);
        break;
    case 41:
        decrypter_rom_encrypt(pus,nLen,m312cn_key);
        break;
    case 42:
        decrypter_rom_encrypt(pus,nLen,cjddzsp_key);
        break;
    case 43:
        decrypter_rom_encrypt(pus,nLen,cjdh2_key);
        break;
    case 44: {
        decrypter_rom_encrypt(pus,nLen,kov3_key);
        UINT16 *pus_kov3=new UINT16[nLen/2];
        for (int i = 0; i < nLen/2; i++) {
            pus_kov3[i] = pus[i^0x3e8aa8]^0xc530;
        }
        memcpy(pus,pus_kov3,nLen);
        delete [] pus_kov3;
        break;
    }
    case 45: {
        decrypter_rom_encrypt(pus,nLen,kov3_key);
        UINT16 *pus_kov3=new UINT16[nLen/2];
        for (int i = 0; i < nLen/2; i++) {
            pus_kov3[i] = pus[i^0x021d37]^0x81d0;
        }
        memcpy(pus,pus_kov3,nLen);
        delete [] pus_kov3;
        break;
    }
    case 46: {
        decrypter_rom_encrypt(pus,nLen,kov3_key);
        UINT16 *pus_kov3=new UINT16[nLen/2];
        for (int i = 0; i < nLen/2; i++) {
            pus_kov3[i] = pus[i^0x18ec71]^0xb89d;
        }
        memcpy(pus,pus_kov3,nLen);
        delete [] pus_kov3;
        break;
    }
    case 47:
        decrypter_rom_encrypt(pus,nLen,kov2_key);
        break;
    case 48:
        decrypter_rom_encrypt(pus,nLen,ddpdoj_key);
        break;
    case 49:
        pgm_decrypt_killbld(pus,nLen);
        break;
    case 50:
        //orleg2
       {
            UINT32*pui=(UINT32*)pucRom;
            iga_u12_decode(pus,nLen,0);
            iga_u16_decode(pus,nLen,0);
            pgm2_dump_decrypted_mask_rom(pui,nLen,0x86e2f9e3);
        }
        break;
    case 51:
        //kov2nl
       {
            UINT32*pui=(UINT32*)pucRom;
            iga_u12_decode(pus,nLen,0);
            iga_u16_decode(pus,nLen,0);
            pgm2_dump_decrypted_mask_rom(pui,nLen,0xc98501ed);
        }
        break;
    case 52:
        //kov3
       {
            UINT32*pui=(UINT32*)pucRom;
            iga_u12_decode(pus,nLen,0);
            iga_u16_decode(pus,nLen,0);
            pgm2_dump_decrypted_mask_rom(pui,nLen,0xb6a9e8bc);
        }
        break;
    case 53:
        //orleg2
       {
            UINT32*pui=(UINT32*)pucRom;
            pgm2_dump_encrypted_mask_rom(pui,nLen,0x86e2f9e3);
            iga_u16_encode(pus,nLen,0);
            iga_u12_encode(pus,nLen,0);
        }
        break;
    case 54:
        //kov2nl
       {
            UINT32*pui=(UINT32*)pucRom;
            pgm2_dump_encrypted_mask_rom(pui,nLen,0xc98501ed);
            iga_u16_encode(pus,nLen,0);
            iga_u12_encode(pus,nLen,0);
        }
        break;
    case 55:
        //kov3
       {
            UINT32*pui=(UINT32*)pucRom;
            pgm2_dump_encrypted_mask_rom(pui,nLen,0xb6a9e8bc);
            iga_u16_encode(pus,nLen,0);
            iga_u12_encode(pus,nLen,0);
        }
        break;
    default:
        QMessageBox::warning(this, "警告", "请选择游戏名称!");
        delete[] pucRom;
        return;
    }

#ifdef Q_OS_WIN
    FILE *fp2 = _wfopen(filePath.toStdWString().c_str(), L"wb");
#else
    FILE *fp2 = fopen(filePath.toLocal8Bit().constData(), "wb");
#endif

    if (NULL == fp2) {
        QMessageBox::warning(this, "警告", "无法写入ROM文件!");
        delete[] pucRom;
        return;
    }
    rewind(fp2);
    fwrite(pucRom, 1, nLen, fp2);
    fclose(fp2);

    if (pucRom) {
        delete[] pucRom;
        pucRom = nullptr;
    }
    QMessageBox::information(this, "恭喜", "操作成功!");
}


void encrypted_decrypted_ROM::on_pushButton_2_clicked()
{
    processRomFile();
}


void encrypted_decrypted_ROM::on_comboBox_activated(int index)
{

}


void encrypted_decrypted_ROM::on_comboBox_currentIndexChanged(int index)
{

}

void encrypted_decrypted_ROM::findAllFiles(const QString& path, QStringList& filenames) {
    QDir dir(path);
    QFileInfoList list = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

    for(const QFileInfo& fileInfo : list) {
        if(fileInfo.isDir()) {
            findAllFiles(fileInfo.absoluteFilePath(), filenames);
        } else {
            filenames.append(fileInfo.absoluteFilePath());
        }
    }
}

void encrypted_decrypted_ROM::dumpPromHex(const QString& promHex) {
    QString fileName = QFileDialog::getSaveFileName(this, tr("保存文件"), "promHex", tr("ROM Files (*.rom *.hex)"));

    if(fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly)) {
        Utils::showMessageBox(tr("错误"), tr("无法保存PromHex数据!"),QMessageBox::Warning);
        return;
    }

    QByteArray buffer;
    for(int i = 0; i < promHex.length() / 2; i++) {
        QString hexPair = "0x" + promHex.mid(2 * i, 2);
        unsigned char byte = StringToUintx(hexPair);
        buffer.append(byte);
    }

    file.write(buffer);
    file.close();

    Utils::showMessageBox(tr("成功"), tr("保存成功!"),QMessageBox::Information);
}

void encrypted_decrypted_ROM::on_k_ImportBtn_clicked()
{
    if(ui->k_sndPathEdit->text().isEmpty()) {
        Utils::showMessageBox(tr("错误"), tr("SND路径不存在！"),QMessageBox::Warning);
        return;
    }

    QString blankAddress = ui->k_blankmEdit->text();
    UCHARADDRESS(blankAddress);

    QStringList filenames;
    findAllFiles(ui->k_sndPathEdit->text(), filenames);

    if(filenames.isEmpty()) {
        Utils::showMessageBox(tr("错误"), tr("路径内没有任何snd文件！"),QMessageBox::Warning);
        return;
    }

    QString promHex;
    QFile mromFile(ui->k_mromPathEdit->text());
    if(!mromFile.open(QIODevice::ReadWrite)) {
        Utils::showMessageBox(tr("错误"), tr("无法打开MROM文件！"),QMessageBox::Warning);
        return;
    }

    int baseAddr = StringToUintx(blankAddress);
    if(baseAddr <= 0) {
        baseAddr = 0;
    }

    uint currentSection = baseAddr >> 20;

    for(const QString& filename : filenames) {
        if(filename.toLower().endsWith(".snd")) {
            QFile file(filename);
            if(!file.open(QIODevice::ReadOnly)) continue;

            qint64 fileSize = file.size();
            file.close();

            uint sectionEnd = ((currentSection + 1) << 20) - 1;
            uint remainSpace = sectionEnd - baseAddr + 1;

            if(fileSize > remainSpace) {
                currentSection++;

                if(currentSection > 0xF) {
                    Utils::showMessageBox(tr("警告"), tr("文件 %1 及后续文件无法写入，已超出ROM最大地址范围！").arg(filename),QMessageBox::Warning);
                    break;
                }

                baseAddr = currentSection << 20;

                Utils::showMessageBox(tr("提示信息"), tr("文件 %1 (大小：0x%2) 将写入新区域，起始地址: 0x%3").arg(filename).arg(QString::number(fileSize, 16).toUpper()).arg(QString::number(baseAddr, 16).toUpper()),QMessageBox::Information);
            }

            qint64 tempLength = writeFileToMrom(mromFile, filename, baseAddr);
            promHex += getPromHex(baseAddr, tempLength, filename);

            baseAddr += tempLength;

            if((baseAddr >> 20) != (int)currentSection) {
                currentSection = baseAddr >> 20;
                baseAddr = currentSection << 20;
            }
        }
    }

    mromFile.close();
    dumpPromHex(promHex);
    Utils::showMessageBox(tr("成功"), tr("导入完成！"),QMessageBox::Information);
}

//music-11250.snd->速度值为 11250（十进制）
//0044->0,0045->1,0046->2,0047->3,0048->4,0049->5,004A->6,004B->7,004C->8,004D->9,004E->10,004F->11,0050->12,0051->13,0052->14,0053->15
QString encrypted_decrypted_ROM::getPromHex(uint baseAddr, uint length, const QString& fileName) {
    QString startIndex = QString::number(baseAddr, 16);
    int index = StringToUintx(startIndex.left(1));

    QString header;
    if(index >= 0 && index <= 15) {
        header = QString("004%1").arg(QChar('4' + index));
    } else {
        header = "0044";
    }

    int firstLocation = fileName.indexOf("-");
    if(firstLocation == -1) {
        header += "2B11";
    } else {
        int lastLocation = fileName.toLower().indexOf(".snd");
        QString speedString = fileName.mid(firstLocation + 1, lastLocation - firstLocation - 1);
        header += QString("%1").arg(speedString.toInt(), 4, 16, QChar('0')).toUpper();
    }

    header += convertSwap32Hex((baseAddr - (index << 20)) << 12);
    header += convertSwap32Hex((((baseAddr + length - 1) - (index << 20)) << 12));

    return header;
}

qint64 encrypted_decrypted_ROM::writeFileToMrom(QFile& mromFile, const QString& filePath, int blankAddress) {
    mromFile.seek(blankAddress);

    QFile inputFile(filePath);
    if(!inputFile.open(QIODevice::ReadOnly)) {
        return 0;
    }

    QByteArray data = inputFile.readAll();
    inputFile.close();

    mromFile.write(data);
    return data.size();
}

void encrypted_decrypted_ROM::on_kOpenMromPathBtn_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("打开文件"), QString(), tr("所有文件 (*.*)"));

    if(!filePath.isEmpty()) {
        ui->k_mromPathEdit->setText(filePath);
    }
}


void encrypted_decrypted_ROM::on_kOpenSndPathBtn_clicked()
{
    QString dirPath = QFileDialog::getExistingDirectory(this, tr("选择文件夹"), ui->k_sndPathEdit->text(), QFileDialog::ShowDirsOnly);

    if(!dirPath.isEmpty()) {
        ui->k_sndPathEdit->setText(dirPath);
    }
}
void encrypted_decrypted_ROM::on_test_JoinPic_clicked()
{
    /*
    //pgm1加图举例
    GameDisplay gd1;
    gd1.gameType=KOV1;//
    gd1.promPath="D:/Documents/PgmToolsNewVersion_/build/release/Roms/kovshp/p.rom";
    gd1.bromPath="D:/Documents/PgmToolsNewVersion_/build/release/Roms/kovshp/b.rom";
    gd1.aromPath="D:/Documents/PgmToolsNewVersion_/build/release/Roms/kovshp/a.rom";
    QString suffix1="",pad1="0x600000",bad1="0x000000",aad1="0x3000000",basebad1="0x0",imgpath1="D:/Documents/PgmToolsNewVersion/build/release/ImageOut/kov3_102/guanyu/000.bmp";
    INT nCount1=525;
    struct JoinRom_Structure sjs_pgm=Cache::FileCache::GetInstance().joinImageToRoms(gd1,2,suffix1,pad1,bad1,aad1,basebad1,nCount1,imgpath1,0);
    QMessageBox::information(this,tr("恭喜"),tr("加图成功!\r\n图片信息地址为:")+sjs_pgm.sPicInfo.toLocal8Bit().constData());


    //pgm2加图举例
    GameDisplay gd;
    gd.gameType=PGM2;//
    gd.promPath="D:/Documents/PgmToolsNewVersion_/build/release/Roms/orl2/orleg2.rom";
    gd.bromPath="D:/Documents/PgmToolsNewVersion_/build/release/Roms/orl2/ig-a_bm_d.rom";
    gd.aromPath="D:/Documents/PgmToolsNewVersion_/build/release/Roms/orl2/ig-a_cg_d.rom";
    QString suffix="",pad="0x700000",bad="0x1800000",aad="0x3000000",basebad="0x0",baseaad="0x0",imgpath="D:/Documents/PgmToolsNewVersion/build/release/ImageOut/kov3_102/guanyu/000.bmp";
    INT nCount=525;
    struct JoinRom_Structure sjs_pgm2=Cache::FileCache::GetInstance().joinImageToPGM2Roms(gd,suffix,pad,bad,aad,basebad,baseaad,nCount,imgpath,0);
    QMessageBox::information(this,tr("恭喜"),tr("加图成功!"));
    */
    // 特征数据保持不变，使用Qt的QByteArray
    const QByteArray ucSpecialData = QByteArray::fromHex(
        "474920534750204D4C5054414F464D52432050"
        "4F525947495448632820293931"
        );

    quint64 foundAddr = 0;
    bool success = false;
    quint32 countFound = 0;

#ifdef Q_OS_WIN
    // Windows 实现
    HANDLE processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, 4660);
    if (!processHandle) {
        Utils::showMessageBox(tr(""),tr("无法访问进程!"),QMessageBox::Warning);
        return;
    }

    DWORD exitCode;
    if (!GetExitCodeProcess(processHandle, &exitCode) || exitCode != STILL_ACTIVE) {
        CloseHandle(processHandle);
        Utils::showMessageBox(tr(""),tr("请刷新进程!"),QMessageBox::Warning);
        return;
    }

    MEMORY_BASIC_INFORMATION mbi;
    quint64 searchPos = 0x400000;

    while (searchPos < 0x7fff0000) {
        if (VirtualQueryEx(processHandle, (LPCVOID)searchPos, &mbi, sizeof(mbi))) {
            if (mbi.State == MEM_COMMIT &&
                (mbi.Protect == PAGE_READWRITE || mbi.Protect == PAGE_READONLY)) {

                QByteArray buffer;
                buffer.resize(mbi.RegionSize);
                SIZE_T bytesRead;

                if (ReadProcessMemory(processHandle, mbi.BaseAddress, buffer.data(), mbi.RegionSize, &bytesRead)) {
                    int pos = 0;
                    while ((pos = buffer.indexOf(ucSpecialData, pos)) != -1) {
                        foundAddr = searchPos + pos - 0x200;
                        countFound++;
                        pos++;
                        success = true;
                    }
                }
            }
            searchPos += mbi.RegionSize;
        } else {
            searchPos += 4096;
        }
    }

    CloseHandle(processHandle);

#elif defined(Q_OS_LINUX)
    // Linux 实现
    pid_t pid = 4660;

    if (ptrace(PTRACE_ATTACH, pid, nullptr, nullptr) == -1) {
        Utils::showMessageBox(tr(""),tr("无法附加到进程!"),QMessageBox::Warning);
        return;
    }

    waitpid(pid, nullptr, 0);

    // 读取 /proc/[pid]/maps 获取内存映射
    QString mapsPath = QString("/proc/%1/maps").arg(pid);
    QFile mapsFile(mapsPath);

    if (!mapsFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        ptrace(PTRACE_DETACH, pid, nullptr, nullptr);
        Utils::showMessageBox(tr(""),tr("无法读取进程内存映射!"),QMessageBox::Warning);
        return;
    }

    quint64 searchPos = 0x400000;
    while (!mapsFile.atEnd() && searchPos < 0x7fff0000) {
        QString line = mapsFile.readLine();
        QStringList parts = line.split(" ");
        if (parts.isEmpty()) continue;

        QStringList range = parts[0].split("-");
        if (range.size() != 2) continue;

        bool ok1, ok2;
        quint64 start = range[0].toULongLong(&ok1, 16);
        quint64 end = range[1].toULongLong(&ok2, 16);

        if (!ok1 || !ok2) continue;
        if (start < searchPos) continue;

        // 读取内存区域
        QByteArray buffer;
        buffer.resize(end - start);

        size_t bytesRead = 0;
        for (size_t i = 0; i < buffer.size(); i += sizeof(long)) {
            long data = ptrace(PTRACE_PEEKDATA, pid, start + i, nullptr);
            if (errno == 0) {
                memcpy(buffer.data() + bytesRead, &data, sizeof(long));
                bytesRead += sizeof(long);
            }
        }

        if (bytesRead > 0) {
            int pos = 0;
            while ((pos = buffer.indexOf(ucSpecialData, pos)) != -1) {
                foundAddr = start + pos - 0x200;
                countFound++;
                pos++;
                success = true;
            }
        }

        searchPos = end;
    }

    mapsFile.close();
    ptrace(PTRACE_DETACH, pid, nullptr, nullptr);

#elif defined(Q_OS_MAC)
    // macOS 实现
    mach_port_t task;
    kern_return_t kr = task_for_pid(mach_task_self(), 4660, &task);
    if (kr != KERN_SUCCESS) {
        Utils::showMessageBox(tr(""),tr("无法访问进程!"),QMessageBox::Warning);
        return;
    }

    mach_vm_address_t address = 0x400000;
    mach_vm_size_t size = 0;
    vm_region_basic_info_data_64_t info;
    mach_msg_type_number_t info_count = VM_REGION_BASIC_INFO_COUNT_64;
    mach_port_t object_name;

    while (address < 0x7fff0000) {
        kr = mach_vm_region(task, &address, &size, VM_REGION_BASIC_INFO_64, (vm_region_info_t)&info, &info_count, &object_name);

        if (kr != KERN_SUCCESS) {
            address += 4096;
            continue;
        }

        if (info.protection & VM_PROT_READ) {
            QByteArray buffer;
            buffer.resize(size);
            mach_vm_size_t bytesRead;

            kr = mach_vm_read_overwrite(task, address, size, (mach_vm_address_t)buffer.data(), &bytesRead);

            if (kr == KERN_SUCCESS && bytesRead > 0) {
                int pos = 0;
                while ((pos = buffer.indexOf(ucSpecialData, pos)) != -1) {
                    foundAddr = address + pos - 0x200;
                    countFound++;
                    pos++;
                    success = true;
                }
            }
        }

        address += size;
    }

    mach_port_deallocate(mach_task_self(), task);

#else
    Utils::showMessageBox(tr(""),tr("不支持当前操作系统!"));
    return;
#endif

    if (countFound == 0) {
        Utils::showMessageBox(tr(""),tr("未发现数据!"),QMessageBox::Warning);
        return;
    }

    QString qshow = QString("%1").arg(foundAddr, 8, 16, QChar('0'));
    Utils::showMessageBox(tr(""),qshow);
}
