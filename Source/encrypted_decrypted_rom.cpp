#include "encrypted_decrypted_rom.h"
#include "ui_encrypted_decrypted_rom.h"

#include <stdio.h>
#include <windows.h>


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

}


void encrypted_decrypted_ROM::on_comboBox_activated(int index)
{
    /*
    QString mycomboboxString="00.PGM1-三国战纪1(115/117/119)[kov]\r\n01.PGM1-三国战纪1(风云再起)[kovsh]\r\n02.PGM1-三国战纪1(乱世枭雄)[kovshp]\r\n03.PGM1-三国战纪2[kov2]\r\n04.PGM1-三国战纪2(群雄争霸)[kov2p]\r\n05.PGM1-神剑伏魔录[theglad]\r\n06.PGM1-西游释厄传(群魔乱舞)[oldsplus]\r\n07.PGM1-大家来找茬[photoy2k]\r\n08.PGM1-大家来找茬2[py2k2]\r\n09.PGM1-魔幻星座[pstar]\r\n10.PGM1-魔域战线[dfront]\r\n11.PGM1-怒首领蜂II[ddp2]\r\n12.PGM1-形意拳[mm]\r\n13.PGM1-傲剑狂刀(加强版)[killbldp]\r\n14.PGM1-圣魔世纪[svg]\r\n15.PGM1-圣魔世纪(PCB)[svgpcb]\r\n16.PGM1-绊地狱[ket]\r\n17.PGM1-长空少年(圣战之翼)[espgal]\r\n18.PGM1-开心6合1[happy6in1]\r\n19.PGM1-开心泡泡鱼2[puzzli2]\r\n20.PGM1-龙虎争霸3[lhzb3]\r\n21.PGM1-龙虎争霸4[lhzb4]\r\n22.PGM1-超级斗地主[sddz]\r\n23.PGM1-圣诞五线[sdwx]\r\n24.PGM1-hauntedh[hauntedh]\r\n25.PGM1-chessc2[chessc2]\r\n26.PGM1-快乐西游记[klxyj]\r\n27.PGM1-gonefsh2[gonefsh2]\r\n28.PGM1-满贯福星[mgfx]\r\n29.PGM1-fearless[fearless]\r\n30.PGM1-闪亮三合一[pgm3in1]\r\n31.PGM2-西游释厄传2[orleg2]\r\n32.PGM2-m312cn[m312cn]\r\n33.PGM2-cjddzsp[cjddzsp]\r\n34.PGM2-cjdh2[cjdh2]\r\n35.PGM2-三国战记3 V100[kov3 V100]\r\n36.PGM2-三国战记3 V102[kov3 V102]\r\n37.PGM2-三国战记3 V104[kov3 V104]\r\n38.PGM2-三国战记2盖世英雄[kov2nl]\r\n39.PGM2-ddpdoj[ddpdo]\r\n40.PGM2-加密-西游释厄传2[orleg2]\r\n41.PGM2-加密-m312cn[m312cn]\r\n42.PGM2-加密-cjddzsp[cjddzsp]\r\n43.PGM2-加密-cjdh2[cjdh2]\r\n44.PGM2-加密-三国战记3 V100[kov3 V100]\r\n45.PGM2-加密-三国战记3 V102[kov3 V102]\r\n46.PGM2-加密-三国战记3 V104[kov3 V104]\r\n47.PGM2-加密-三国战记2盖世英雄[kov2nl]\r\n48.PGM2-加密-ddpdoj[ddpdo]\r\n49.PGM1-傲剑狂刀[killbld/killbld104]\r\n";
    QStringList stringlist=mycomboboxString.split("\r\n");
    for(const QString& subString : stringlist)
    {

    }
    */

    ui->comboBox->addItem("1");
}


void encrypted_decrypted_ROM::on_comboBox_currentIndexChanged(int index)
{
    ui->comboBox->addItem("1");
}



