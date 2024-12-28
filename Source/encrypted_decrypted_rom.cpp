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
    case 52:
       {
            UINT32*pui=(UINT32*)pucRom;
            iga_u12_decode(pus,nLen,0);
            iga_u16_decode(pus,nLen,0);
            pgm2_dump_decrypted_mask_rom(pui,nLen,0xbce8a9b6);
        }
        break;
    case 55:
       {
            UINT32*pui=(UINT32*)pucRom;
            pgm2_dump_encrypted_mask_rom(pui,nLen,0xbce8a9b6);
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
    /*
    QString mycomboboxString="00.PGM1-三国战纪1(115/117/119)[kov]\r\n01.PGM1-三国战纪1(风云再起)[kovsh]\r\n02.PGM1-三国战纪1(乱世枭雄)[kovshp]\r\n03.PGM1-三国战纪2[kov2]\r\n04.PGM1-三国战纪2(群雄争霸)[kov2p]\r\n05.PGM1-神剑伏魔录[theglad]\r\n06.PGM1-西游释厄传(群魔乱舞)[oldsplus]\r\n07.PGM1-大家来找茬[photoy2k]\r\n08.PGM1-大家来找茬2[py2k2]\r\n09.PGM1-魔幻星座[pstar]\r\n10.PGM1-魔域战线[dfront]\r\n11.PGM1-怒首领蜂II[ddp2]\r\n12.PGM1-形意拳[mm]\r\n13.PGM1-傲剑狂刀(加强版)[killbldp]\r\n14.PGM1-圣魔世纪[svg]\r\n15.PGM1-圣魔世纪(PCB)[svgpcb]\r\n16.PGM1-绊地狱[ket]\r\n17.PGM1-长空少年(圣战之翼)[espgal]\r\n18.PGM1-开心6合1[happy6in1]\r\n19.PGM1-开心泡泡鱼2[puzzli2]\r\n20.PGM1-龙虎争霸3[lhzb3]\r\n21.PGM1-龙虎争霸4[lhzb4]\r\n22.PGM1-超级斗地主[sddz]\r\n23.PGM1-圣诞五线[sdwx]\r\n24.PGM1-hauntedh[hauntedh]\r\n25.PGM1-chessc2[chessc2]\r\n26.PGM1-快乐西游记[klxyj]\r\n27.PGM1-gonefsh2[gonefsh2]\r\n28.PGM1-满贯福星[mgfx]\r\n29.PGM1-fearless[fearless]\r\n30.PGM1-闪亮三合一[pgm3in1]\r\n31.PGM2-西游释厄传2[orleg2]\r\n32.PGM2-m312cn[m312cn]\r\n33.PGM2-cjddzsp[cjddzsp]\r\n34.PGM2-cjdh2[cjdh2]\r\n35.PGM2-三国战记3 V100[kov3 V100]\r\n36.PGM2-三国战记3 V102[kov3 V102]\r\n37.PGM2-三国战记3 V104[kov3 V104]\r\n38.PGM2-三国战记2盖世英雄[kov2nl]\r\n39.PGM2-ddpdoj[ddpdo]\r\n40.PGM2-加密-西游释厄传2[orleg2]\r\n41.PGM2-加密-m312cn[m312cn]\r\n42.PGM2-加密-cjddzsp[cjddzsp]\r\n43.PGM2-加密-cjdh2[cjdh2]\r\n44.PGM2-加密-三国战记3 V100[kov3 V100]\r\n45.PGM2-加密-三国战记3 V102[kov3 V102]\r\n46.PGM2-加密-三国战记3 V104[kov3 V104]\r\n47.PGM2-加密-三国战记2盖世英雄[kov2nl]\r\n48.PGM2-加密-ddpdoj[ddpdo]\r\n49.PGM1-傲剑狂刀[killbld/killbld104]";
    QStringList stringlist=mycomboboxString.split("\r\n");


    int nSel=ui->comboBox->currentIndex();
    ui->comboBox->setCurrentText(stringlist.at(nSel));
    */
}



