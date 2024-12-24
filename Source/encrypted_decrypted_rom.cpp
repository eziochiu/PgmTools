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



QString fileName;
encrypted_decrypted_ROM::encrypted_decrypted_ROM(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::encrypted_decrypted_ROM)
{
    ui->setupUi(this);
    ui->comboBox->clear();

    QString mycomboboxString="00.PGM1-三国战纪1(115/117/119)[kov]\r\n01.PGM1-三国战纪1(风云再起)[kovsh]\r\n02.PGM1-三国战纪1(乱世枭雄)[kovshp]\r\n03.PGM1-三国战纪2[kov2]\r\n04.PGM1-三国战纪2(群雄争霸)[kov2p]\r\n05.PGM1-神剑伏魔录[theglad]\r\n06.PGM1-西游释厄传(群魔乱舞)[oldsplus]\r\n07.PGM1-大家来找茬[photoy2k]\r\n08.PGM1-大家来找茬2[py2k2]\r\n09.PGM1-魔幻星座[pstar]\r\n10.PGM1-魔域战线[dfront]\r\n11.PGM1-怒首领蜂II[ddp2]\r\n12.PGM1-形意拳[mm]\r\n13.PGM1-傲剑狂刀(加强版)[killbldp]\r\n14.PGM1-圣魔世纪[svg]\r\n15.PGM1-圣魔世纪(PCB)[svgpcb]\r\n16.PGM1-绊地狱[ket]\r\n17.PGM1-长空少年(圣战之翼)[espgal]\r\n18.PGM1-开心6合1[happy6in1]\r\n19.PGM1-开心泡泡鱼2[puzzli2]\r\n20.PGM1-龙虎争霸3[lhzb3]\r\n21.PGM1-龙虎争霸4[lhzb4]\r\n22.PGM1-超级斗地主[sddz]\r\n23.PGM1-圣诞五线[sdwx]\r\n24.PGM1-hauntedh[hauntedh]\r\n25.PGM1-chessc2[chessc2]\r\n26.PGM1-快乐西游记[klxyj]\r\n27.PGM1-gonefsh2[gonefsh2]\r\n28.PGM1-满贯福星[mgfx]\r\n29.PGM1-fearless[fearless]\r\n30.PGM1-闪亮三合一[pgm3in1]\r\n31.PGM2-西游释厄传2[orleg2]\r\n32.PGM2-m312cn[m312cn]\r\n33.PGM2-cjddzsp[cjddzsp]\r\n34.PGM2-cjdh2[cjdh2]\r\n35.PGM2-三国战记3 V100[kov3 V100]\r\n36.PGM2-三国战记3 V102[kov3 V102]\r\n37.PGM2-三国战记3 V104[kov3 V104]\r\n38.PGM2-三国战记2盖世英雄[kov2nl]\r\n39.PGM2-ddpdoj[ddpdo]\r\n40.PGM2-加密-西游释厄传2[orleg2]\r\n41.PGM2-加密-m312cn[m312cn]\r\n42.PGM2-加密-cjddzsp[cjddzsp]\r\n43.PGM2-加密-cjdh2[cjdh2]\r\n44.PGM2-加密-三国战记3 V100[kov3 V100]\r\n45.PGM2-加密-三国战记3 V102[kov3 V102]\r\n46.PGM2-加密-三国战记3 V104[kov3 V104]\r\n47.PGM2-加密-三国战记2盖世英雄[kov2nl]\r\n48.PGM2-加密-ddpdoj[ddpdo]\r\n49.PGM1-傲剑狂刀[killbld/killbld104]";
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
    fileName=QFileDialog::getOpenFileName(nullptr,tr("请选择ROM文件"),"",tr("所有文件(*.*)"));
    if(!fileName.isEmpty())
    {
        ui->lineEdit_ROM_path->setText(fileName);//显示ROM路径
    }
}


void encrypted_decrypted_ROM::on_pushButton_2_clicked()
{

    int nSel=ui->comboBox->currentIndex();
    qDebug()<<nSel;

    FILE *fp=fopen(fileName.toStdString().c_str(),"rb");
    if(NULL==fp)
    {
        QMessageBox::warning(0,"警告","无法打开ROM文件!");
        qDebug()<<"无法打开ROM文件!"<<fileName.toStdString().c_str();
        return;
    }
    fseek(fp,0,SEEK_END);
    int nLen=ftell(fp);
    rewind(fp);
    UINT8 *pucRom=new UINT8[nLen];
    fread(pucRom,1,nLen,fp);
    fclose(fp);

    UINT16 *pus=(UINT16*)pucRom;
    int nf=nLen;

    switch(nSel)
    {
    case 0:
        pgm_decrypt_kov(pus,nf);
        break;
    case 1:
        pgm_decrypt_kovsh(pus,nf);
        break;
    case 2:
        pgm_decrypt_kovshp(pus,nf);
        break;
    case 3:
        pgm_decrypt_kov2(pus,nf);
        break;
    case 4:
        pgm_decrypt_kov2p(pus,nf);
        break;
    case 5:
        pgm_decrypt_theglad(pus,nf);
        break;
    case 6:
        pgm_decrypt_oldsplus(pus,nf);
        break;
    case 7:
        pgm_decrypt_photoy2k(pus,nf);
        break;
    case 8:
        pgm_decrypt_py2k2(pus,nf);
        break;
    case 9:
        pgm_decrypt_pstar(pus,nf);
        break;
    case 10:
        pgm_decrypt_dfront(pus,nf);
        break;
    case 11:
        pgm_decrypt_ddp2(pus,nf);
        break;
    case 12:
        pgm_decrypt_mm(pus,nf);
        break;
    case 13:
        pgm_decrypt_killbldp(pus,nf);
        break;
    case 14:
        pgm_decrypt_svg(pus,nf);
        break;
    case 15:
        pgm_decrypt_svgpcb(pus,nf);
        break;
    case 16:
        pgm_decrypt_ket(pus,nf);
        break;
    case 17:
        pgm_decrypt_espgal(pus,nf);
        break;
    case 18:
        pgm_decrypt_happy6in1(pus,nf);
        break;
    case 19:
        pgm_decrypt_puzzli2(pus,nf);
        break;
    case 20:
        pgm_decrypt_lhzb3(pus,nf);
        break;
    case 21:
        pgm_decrypt_lhzb4(pus,nf);
        break;
    case 22:
        pgm_decrypt_sddz(pus,nf);
        break;
    case 23:
        pgm_decrypt_sdwx(pus,nf);
        break;
    case 24:
        pgm_decrypt_chessc2(pus,nf);
        break;
    case 25:
        pgm_decrypt_kov(pus,nf);
        break;
    case 26:
        pgm_decrypt_klxyj(pus,nf);
        break;
    case 27:
        pgm_decrypt_gonefsh2(pus,nf);
        break;
    case 28:
        pgm_decrypt_mgfx(pus,nf);
        break;
    case 29:
        pgm_decrypt_fearless(pus,nf);
        break;
    case 30:
        pgm_decrypt_pgm3in1(pus,nf);
        break;
    /*
    case 31:
        rom=pus;
        size=nf;
        decrypter_rom(orleg2_key);
        break;
    case 32:
        rom=pus;
        size=nf;
        decrypter_rom(m312cn_key);
        break;
    case 33:
        rom=pus;
        size=nf;
        decrypter_rom(cjddzsp_key);
        break;
    case 34:
        rom=pus;
        size=nf;
        decrypter_rom(cjdh2_key);
        break;
        // 		case 35:
        // 			rom=pus;
        // 			size=nf;
        // 			decrypter_rom(kov3_key);
        // 			break;
    case 35://kov100
        rom=pus;
        size=nf;
        hg_kov3=GlobalAlloc(GPTR,size);
        pus_kov3=(unsigned short*)hg_kov3;
        {
            for (int i = 0; i < size/2; i++)
            {
                pus_kov3[i] = rom[i^0x3e8aa8]^0xc530;
            }
        }
        memcpy(rom,pus_kov3,size);
        GlobalFree(hg_kov3);
        hg_kov3=0;
        decrypter_rom(kov3_key);

        break;
    case 36://kov102
        rom=pus;
        size=nf;
        hg_kov3=GlobalAlloc(GPTR,size);
        pus_kov3=(unsigned short*)hg_kov3;
        {
            for (int i = 0; i < size/2; i++)
            {
                pus_kov3[i] = rom[i^0x021d37]^0x81d0;
            }
        }
        memcpy(rom,pus_kov3,size);
        GlobalFree(hg_kov3);
        hg_kov3=0;
        decrypter_rom(kov3_key);
        break;
    case 37://kov104
        rom=pus;
        size=nf;
        hg_kov3=GlobalAlloc(GPTR,size);
        pus_kov3=(unsigned short*)hg_kov3;
        {
            for (int i = 0; i < size/2; i++)
            {
                pus_kov3[i] = rom[i^0x18ec71]^0xb89d;
            }
        }
        memcpy(rom,pus_kov3,size);
        GlobalFree(hg_kov3);
        hg_kov3=0;
        decrypter_rom(kov3_key);
        break;
    case 38:
        rom=pus;
        size=nf;
        decrypter_rom(kov2_key);
        break;
    case 39:
        rom=pus;
        size=nf;
        decrypter_rom(ddpdoj_key);
        break;
    case 40:
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(orleg2_key);
        break;
    case 41:
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(m312cn_key);
        break;
    case 42:
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(cjddzsp_key);
        break;
    case 43:
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(cjdh2_key);
        break;
    case 44://kov100
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(kov3_key);
        hg_kov3=GlobalAlloc(GPTR,size);
        pus_kov3=(unsigned short*)hg_kov3;
        {
            for (int i = 0; i < size/2; i++)
            {
                pus_kov3[i] = rom[i^0x3e8aa8]^0xc530;
            }
        }
        memcpy(rom,pus_kov3,size);
        GlobalFree(hg_kov3);
        hg_kov3=0;
        break;
    case 45://kov102
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(kov3_key);
        hg_kov3=GlobalAlloc(GPTR,size);
        pus_kov3=(unsigned short*)hg_kov3;
        {
            for (int i = 0; i < size/2; i++)
            {
                pus_kov3[i] = rom[i^0x021d37]^0x81d0;
            }
        }
        memcpy(rom,pus_kov3,size);
        GlobalFree(hg_kov3);
        hg_kov3=0;
        break;
    case 46://kov104
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(kov3_key);
        hg_kov3=GlobalAlloc(GPTR,size);
        pus_kov3=(unsigned short*)hg_kov3;
        {
            for (int i = 0; i < size/2; i++)
            {
                pus_kov3[i] = rom[i^0x18ec71]^0xb89d;
            }
        }
        memcpy(rom,pus_kov3,size);
        GlobalFree(hg_kov3);
        hg_kov3=0;
        break;
    case 47:
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(kov2_key);
        break;
    case 48:
        rom=pus;
        size=nf;
        decrypter_rom_encrypt(ddpdoj_key);
        break;
    */
    case 49:
        pgm_decrypt_killbld(pus,nf);
        break;

    case 50:
        break;

      }
    FILE *fp2=fopen(fileName.toStdString().c_str(),"wb");
    if(NULL==fp2)
    {
        QMessageBox::warning(0,"警告","无法写入ROM文件!");
        return;
    }
    rewind(fp2);
    fwrite(pucRom,1,nLen,fp2);
    fclose(fp2);

    QString str((const char *)pucRom);
    qDebug()<<str;
    if(pucRom)
    {
        delete[]pucRom;
        pucRom=0;
    }
    QMessageBox::information(this, "恭喜","操作成功!");

    //QMessageBox(0,0);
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



