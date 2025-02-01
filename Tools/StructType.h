#include <QtGlobal>
#include <QString>
#include <QFile>
#include <QImage>


#ifdef Q_OS_WIN
#include <windows.h>
#else
typedef unsigned int        DWORD;
typedef int                 BOOL;
typedef unsigned char       BYTE;
typedef unsigned short      WORD;
typedef float               FLOAT;
typedef FLOAT               *PFLOAT;
typedef int                 INT;
typedef unsigned int        UINT;
typedef unsigned int        *PUINT;
typedef signed char         INT8, *PINT8;
typedef signed short        INT16, *PINT16;
typedef signed int          INT32, *PINT32;
typedef signed long int     INT64, *PINT64;
typedef unsigned char       UCHAR, UINT8, *PUINT8;
typedef unsigned short      UINT16, *PUINT16;
typedef unsigned int        UINT32, *PUINT32;
typedef unsigned long int   UINT64, *PUINT64;
typedef char CHAR;
typedef short SHORT;
typedef unsigned int LONG;
#endif

//
// The following types are guaranteed to be signed and 32 bits wide.
//

typedef signed int LONG32, *PLONG32;

//
// The following types are guaranteed to be unsigned and 32 bits wide.
//

typedef unsigned int ULONG32, *PULONG32;
typedef unsigned int DWORD32, *PDWORD32;

#pragma once
#pragma pack(push, 1) // 关闭自动填充，设置对齐为1字节

struct JoinRom_Structure
{
    UINT nAddA;
    UINT nAddB;
    QString sPicInfo;
};

//combo框元素的元数据
typedef struct weapon_s {
    QString strWeaponPath;
    int combo_idx;
    int xFix;
    int yFix;
}weapon_t;


//列表框元素的元数据
typedef struct character_s {
    QString strCharPath;
    int list_idx;
    int weapon_count;
    weapon_t* weapons;
}character_t;

enum GameType
{
    KOV1 = 0,//kov1,orleg1
    KOV2 = 1,//kov2
    PGM1_OTHER_GAME = 2,//神剑伏魔录之类的
    PGM2 = 3,//orleg2
    PGM2_TYPE1 = 4,//kov3
    PGM2_TYPE2 = 5,//kov2nl
};

struct GameDisplay {
    QString systemName;
    QString gameName;
    GameType gameType;
    QString promPath;
    QString bromPath;
    QString aromPath;
    QString tromPath;
    QString mromPath;
    QString textPath;
    QString internalArmPath;
    QString externalArmPath;
    QString extrabromPath;
};

struct RoleDisplay {
    QString charName;
    INT32 charAddr;
    INT32 palCount;
    INT32 WpCount;
    INT32 roleOrgin;
    INT32 roleJudgeIndex;
    INT32 roleJudgeData;
};

struct KOV1_Role_Struc {
    BYTE RoleId;  //人物id
    BYTE FlagRole;//敌我属性
    WORD RoleAttr;
    BYTE Fix40;
    BYTE Fix00;
    LONG FuncRet1;  //出场特效魔法
    LONG FuncRet2;  //死亡特效魔法
    LONG FuncRet3;  //未知
    LONG FuncRet4;  //未知
    LONG pAction;   //BYTE* 动作指针
    LONG SpCaning_Index;    //WORD * 人物被特殊攻击的反应索引表指针
    LONG FuncRet5;          // 未知
    LONG Damage3_Tbl;   //BYTE    *     动作TYPE3攻击力表,0xd
    LONG Damage3_Exp_Tbl;   //WORD  *   TYPE3经验值表
    LONG Damage6_Tbl;   //BYTE  *       动作TYPE6攻击力表0x55
    LONG Damage6_Exp_Tbl;   //WORD  *   TYPE6经验值表
    LONG Pal_Array; //颜色指针表指针
    LONG input; //出招方式、指向输入结构体数组的指针
    LONG Pic_Array; //图片信息指针
    LONG Origin_Array;  //WORD  *图像对齐原点数据
    LONG Coll_Index_Array;  //WORD  *碰撞判定数据索引和数量
    LONG Coll_Data_Array;   //碰撞判定数据
    LONG Base_Index;    //图片基址
    WORD HP;    //血量
    LONG Unknow_off_50; //未知
    LONG Weapon_Pic_Index; //属性剑坐标、武器坐标
    WORD Unknow_off_58;
    WORD Unknow_off_5A;
    WORD Unknow_off_5C;
    WORD Unknow_off_5E;
    WORD CaningSound3;  //死亡音效
    WORD CaningSound2;
    WORD CaningSound1;  //被打音效
    WORD CaningSound0;
    LONG Damage3_Ratio_Tbl;     //BYTE  *TYPE3攻击比率
    LONG Damage6_Ratio_Tbl;     //BYTE  *TYPE6攻击比率
    WORD Unknow_off_70;
    LONG AI_Assign;
    WORD Unknow_off_76;
    LONG Weapon_Pic_Array; //属性剑图片、武器图片
    LONG Func_List; //未知
    LONG Cancel_Action_Array;   //BYTE **动作取消相关指针
    LONG Unknow_off_84;
    LONG AI_Relate;
    LONG Unknow_off_8C;
    LONG Unknow_off_90;
};

struct KOV2_Role_Struc {
    BYTE RoleId;  //人物id
    BYTE FlagRole;//敌我属性
    WORD RoleAttr;
    BYTE Fix40;
    BYTE Fix00;
    LONG FuncRet1;  //出场特效魔法
    LONG FuncRet2;  //死亡特效魔法
    LONG FuncRet3;  //未知
    LONG FuncRet4;  //未知
    LONG pAction;   //BYTE* 动作指针
    LONG SpCaning_Index;    //WORD * 人物被特殊攻击的反应索引表指针
    LONG FuncRet5;          // 未知
    LONG Damage3_Tbl;   //BYTE    *     动作TYPE3攻击力表,0xd
    LONG Damage3_Exp_Tbl;   //WORD  *   TYPE3经验值表
    LONG Damage6_Tbl;   //BYTE  *       动作TYPE6攻击力表0x55
    LONG Damage6_Exp_Tbl;   //WORD  *   TYPE6经验值表
    LONG Pal_Array; //颜色指针表指针
    LONG input; //出招方式、指向输入结构体数组的指针
    LONG Empty;
    LONG Pic_Array; //图片信息指针
    LONG Origin_Array;  //WORD  *图像对齐原点数据
    LONG Coll_Index_Array;  //WORD  *碰撞判定数据索引和数量
    LONG Coll_Data_Array;   //碰撞判定数据
    LONG Shadow_Pic_Array;    //影子图片信息指针
    LONG Base_Index;    //图片基址
    WORD HP;    //血量
    LONG Unknow_off_50; //未知
    LONG Weapon_Pic_Index; //属性剑坐标、武器坐标
    LONG Unknow_off_58;
    LONG Unknow_off_5A;
    LONG Unknow_off_5C;
    LONG Unknow_off_5E;
    LONG Unknow_off_5F;  //死亡音效
    LONG Unknow_off_60;
    LONG Unknow_off_61;  //被打音效
    LONG Weapon_Pic_Array; //属性剑图片、武器图片
    LONG Unknow_off_62;     //BYTE  *TYPE3攻击比率
    LONG Unknow_off_63;     //BYTE  *TYPE6攻击比率
    LONG Unknow_off_64;
    LONG Unknow_off_65;
    LONG Unknow_off_66;
    LONG Unknow_off_67; //属性剑图片、武器图片
};

struct KOV2nl_Role_Struc {
    WORD RoleId;  //人物id
    WORD FlagRole;//敌我属性
    LONG RoleAttr;
    LONG FuncRet1;  //出场特效魔法
    LONG FuncRet2;  //死亡特效魔法
    LONG FuncRet3;  //未知
    LONG FuncRet4;  //未知
    LONG pAction;   //BYTE* 动作指针
    LONG SpCaning_Index;    //WORD * 人物被特殊攻击的反应索引表指针
    LONG FuncRet5;          // 未知
    LONG Damage3_Tbl;   //BYTE    *     动作TYPE3攻击力表,0xd
    LONG Damage3_Exp_Tbl;   //WORD  *   TYPE3经验值表
    LONG Damage6_Tbl;   //BYTE  *       动作TYPE6攻击力表0x55
    LONG Damage6_Exp_Tbl;   //WORD  *   TYPE6经验值表
    LONG Pal_Array; //颜色指针表指针
    LONG input; //出招方式、指向输入结构体数组的指针
    LONG Empty;
    LONG Pic_Array; //图片信息指针
    LONG Origin_Array;  //WORD  *图像对齐原点数据
    LONG Coll_Index_Array;  //WORD  *碰撞判定数据索引和数量
    LONG Coll_Data_Array;   //碰撞判定数据
    LONG Shadow_Pic_Array;    //影子图片信息指针
    LONG pBrom;	//BROM指针
    LONG pArom;	//AROM指针
    LONG Unknow_off_50; //未知
    LONG Unknow_off_51; //未知
    LONG Weapon_Pic_Index; //属性剑坐标、武器坐标
    LONG Unknow_off_58;
    LONG Unknow_off_5A;
    LONG Unknow_off_5C;
    LONG Unknow_off_5E;
    LONG Unknow_off_5F;  //死亡音效
    LONG Unknow_off_60;
    LONG Unknow_off_61;  //被打音效
    LONG Weapon_Pic_Array; //属性剑图片、武器图片
    LONG Unknow_off_62;     //BYTE  *TYPE3攻击比率
    LONG Unknow_off_63;     //BYTE  *TYPE6攻击比率
    LONG Unknow_off_64;
    LONG Unknow_off_65;
    LONG Unknow_off_66;
    LONG Unknow_off_67; //属性剑图片、武器图片
};


//图片包结构体
struct Kov1_ImgPack {
    DWORD ImgPal;//图片包整体色盘,一般为0
    DWORD ImgListPtr;//图片列表指针
    WORD ImgCnt;//图片数量 sizeof(ImgListPtr/10)
};

struct Kov1_ImgList {
    DWORD BromPtr;//拼图数据指针
    BYTE height;//图片高
    BYTE width;//图片宽
    DWORD Fix00;
};

struct Kov2_ImgList {
    DWORD BromPtr;//拼图数据指针
    BYTE height;//图片高
    BYTE width;//图片宽
    WORD Fix00;
};

struct BMPImageInfo
{
    QImage hg_ImageInfo;
    UINT32 nLen_ImageInfo;
    UINT width;
    UINT height;
    UINT32 direct;
};

struct KOV1CoordinateInfo {//坐标结构体
    WORD x;
    WORD y;

    void serialize(QFile& file) const {
        file.write(reinterpret_cast<const char*>(&x), sizeof(x));
        file.write(reinterpret_cast<const char*>(&y), sizeof(y));
    }
};

struct KOV2CoordinateInfo {//坐标结构体
    WORD x;
    WORD y;
    DWORD flag;
    void serialize(QFile& file) const {
        file.write(reinterpret_cast<const char*>(&x), sizeof(x));
        file.write(reinterpret_cast<const char*>(&y), sizeof(y));
        file.write(reinterpret_cast<const char*>(&flag), sizeof(flag));
    }
};

struct PGM1_OBJ {
    DWORD ScriptPtr1;				//脚本指针1 const BYTE*     0
    DWORD Origin_Array;				//图片原点数据指针 const WORD*      4
    DWORD Coll_Index_Array;			//碰撞判定数据索引和数量 const WORD*        8
    DWORD Coll_Data_Array;			//碰撞判定数据 struct CollDataElem*         0xC
    DWORD Pic_Array;						//图片结构数组 struct PicArray *   0x10
    DWORD Base_Index;							//B ROM的OFFSET             0x14
    BYTE HasColl;									//是否有判定？            0x18
    BYTE u819;                    //受打击间隔时间      0x19
    BYTE BYTE1A;                                        //0x1a
    BYTE u81B;									//颜色相关参数 0x1b
    DWORD Var1C;    //0x1c
    DWORD Var20;    //0x20
    DWORD Var24;    //0x24
    DWORD Var28;    //0x28
    BYTE u82C;      //0x2C
    BYTE FoodId;    //0x2D
    BYTE WeaponId;  //0x2E
    BYTE u82F;      //0x2F
    BYTE u830;      //0x30
    BYTE u831;      //0x31
    DWORD Var32;    //0x32
    DWORD ScriptPtr2;		//攻击属性相关 const BYTE*      0x36
    DWORD Var3A;    //0x3A
    BYTE Acttype;				//关联的动作类型    0x3E
    BYTE ActId;					//关联的动作编号(取攻击力等用)  0x3F
    BYTE Var40;                 //0x40
    BYTE Var41;                 //0x41
    DWORD ShadowImage;                  //影子图片指针      //0x42
    WORD ImageIndex;                  //图片编号    //0x46
    DWORD Var48;					//自定义敌方受创动作结构指针 //0x48
    DWORD Var4C;                    //0x5C
    DWORD Var50;                    //0x50
    DWORD Var54;                    //0x54
    DWORD Var58;                    //0x58
    DWORD Var5C;                    //0x6C
    BYTE Var60;                     //0x60
    BYTE Var61;                     //0x61
    BYTE Var62;                     //0x62
    BYTE Var63;                     //0x63
    DWORD brokenImage; //敌方被击动作图片   //0x64
    BYTE brokenCount; //攻击破碎次数，多用于箱子obj //0x68
    BYTE Var69;                     //0x69
    BYTE Var6A;                     //0x6A
    BYTE Var6B;                     //0x6B
    DWORD Var6C;                    //0x6C
    DWORD Var70;                    //0x70
};

struct PGM2Role {
    WORD	Flag;	//人物类型 0可选及援军 1BOSS 2小兵
    WORD	Id;	//人物真实ID，各种寻址用
    UINT32	Off_4;	//
    UINT32	Off_8;	//
    UINT32	pActionTbl;	//动作表指针
    UINT32	Reversed_10;	//保留
    UINT32	pImageIdTbl;	//图片编号表指针
    UINT32	pPalTbl;	//人物颜色表指针
    UINT32 pInputTbl;	//出招表
    UINT32	pImageTbl;	//图片表指针
    UINT32	pImageAxisTbl;	//图片坐标指针
    UINT32	pCollIndexTbl;	//碰撞判定索引指针
    UINT32	pCollTbl;	//碰撞判定指针
    UINT32	pBrom;	//BROM指针
    UINT32	pArom;	//AROM指针
    WORD	DeadSound1;	//死亡声音1
    WORD	DeadSound2;	//死亡声音2
    WORD	DeadSound3;	//死亡声音3
    WORD	DeadSound4;	//死亡声音4
    UINT32	Off_40;	//
    UINT32	Off_44;	//
    UINT32	Off_48;	// 这里应为2个short 为了不影响编译，现在暂时不做结构体修改
    UINT32	Off_4C;	//
    UINT32	Off_50;	//
    UINT32	Off_54;	//
    UINT32	pSkillCancleTbl;	//招式Cancel表指针，确定了可以互相Cancel的招式 援军似乎指向空数据
    UINT32	Off_5C;	//
    UINT32	Off_60;	//
    UINT32	Off_64;	//
    UINT32	Off_68;	//
    UINT32	Off_6C;	//
    UINT32	Off_70;	//		这里被0x20056FBD4的off_128引用了
    UINT32	Off_74;	//
    UINT32	Off_78;	//
    UINT32	OrgWeaponId;	//初始武器ID
    UINT32	pWeaponImageTbl;	//武器图指针
    UINT32	pWeaponImageAxisTbl;	//武器图坐标指针
    UINT32	pWeaponLayerAttr;	//武器图层优先级定义 用于武器分段遮盖
};

//一张图的信息结构
struct PGM2_Image_List {
    mutable UINT32 pic_wh;
    mutable UINT32 bm_start;
    mutable UINT32 bm_end;
    mutable UINT32 cg_start;
    mutable UINT32 cg_end;
};

//图片数组结构
struct PGM2_ImgPack {
    UINT32 ImgListPtr;
    WORD ImgCnt;//图片数
    WORD reserved;
};

struct PGM2CoordinateInfo {//坐标结构体
    WORD x;
    WORD y;
    WORD flag;
    void serialize(QFile& file) const {
        file.write(reinterpret_cast<const char*>(&x), sizeof(x));
        file.write(reinterpret_cast<const char*>(&y), sizeof(y));
        file.write(reinterpret_cast<const char*>(&flag), sizeof(flag));
    }
};

//OBJ结构,0x54字节
struct PGM2_OBJ {
    LONG ScriptPtr1;				//脚本指针1
    LONG Origin_Array;				//图片原点数据指针
    LONG Coll_Index_Array;			//碰撞判定数据索引和数量
    LONG Coll_Data_Array;			//碰撞判定数据
    LONG Pic_Array;						//图片结构数组

    LONG pBromIndex;							//B ROM的OFFSET
    LONG pAromIndex;							//B ROM的OFFSET

    LONG Byte18;
    LONG Byte19;
    LONG Byte1A;
    LONG Byte1B;

    LONG Var1C;
    LONG Var20;
    LONG Var24;
    LONG Var28;

    LONG Byte2C;
    LONG Byte2D;
    LONG Byte2E;
    LONG Byte2F;
    LONG Byte30;
    LONG Byte31;

    LONG Var32;
    LONG Var33;		//攻击属性相关
    LONG Var3A;


    LONG Acttype;
    LONG ActId;
    LONG Var40;
    LONG Var41;

    LONG Var42;

    LONG Var46;
    LONG Var48;
    LONG Var4C;
};

//"00 00 04 00 0000 04 00 0000"
struct Kov1CollDataElem {
    BYTE yHeight = 0;
    BYTE yAxis = 0;
    BYTE zHeight1 = 0;
    BYTE collAttr1 = 0;
    WORD xAxis = 0;
    BYTE zHeight2 = 0;
    BYTE collAttr2 = 0;
    WORD Width = 0; //实际是width*4

    void serialize(QFile& file) const {
        file.write(reinterpret_cast<const char*>(&yHeight), sizeof(yHeight));
        file.write(reinterpret_cast<const char*>(&yAxis), sizeof(yAxis));
        file.write(reinterpret_cast<const char*>(&zHeight1), sizeof(zHeight1));
        file.write(reinterpret_cast<const char*>(&collAttr1), sizeof(collAttr1));
        file.write(reinterpret_cast<const char*>(&xAxis), sizeof(xAxis));
        file.write(reinterpret_cast<const char*>(&zHeight2), sizeof(zHeight2));
        file.write(reinterpret_cast<const char*>(&collAttr2), sizeof(collAttr2));
        file.write(reinterpret_cast<const char*>(&Width), sizeof(Width));
    }
};

//"0000 0000 00 00 0000 00 00 0000 00000000"
struct Kov2CollDataElem {
    WORD yAxis = 0;
    WORD yHeight = 0;
    BYTE zHeight1 = 0;
    BYTE collAttr1 = 0;
    WORD xAxis = 0;
    BYTE collAttr2 = 0;
    BYTE zHeight2 = 0;
    WORD Width = 0; //实际的WIDTH
    LONG Reserved = 0; //保留

    void serialize(QFile& file) const {
        file.write(reinterpret_cast<const char*>(&yAxis), sizeof(yAxis));
        file.write(reinterpret_cast<const char*>(&yHeight), sizeof(yHeight));
        file.write(reinterpret_cast<const char*>(&zHeight1), sizeof(zHeight1));
        file.write(reinterpret_cast<const char*>(&collAttr1), sizeof(collAttr1));
        file.write(reinterpret_cast<const char*>(&xAxis), sizeof(xAxis));
        file.write(reinterpret_cast<const char*>(&collAttr2), sizeof(collAttr2));
        file.write(reinterpret_cast<const char*>(&zHeight2), sizeof(zHeight2));
        file.write(reinterpret_cast<const char*>(&Width), sizeof(Width));
        file.write(reinterpret_cast<const char*>(&Reserved), sizeof(Reserved));
    }
};

struct Kov2nlCollDataElem {
    BYTE yAxis = 0;
    BYTE yHeight = 0;
    BYTE zHeight1 = 0;
    BYTE collAttr1 = 0;
    WORD xAxis = 0;
    BYTE collAttr2 = 0;
    BYTE zHeight2 = 0;
    WORD Width = 0; //实际的WIDTH

    void serialize(QFile& file) const {
        file.write(reinterpret_cast<const char*>(&yAxis), sizeof(yAxis));
        file.write(reinterpret_cast<const char*>(&yHeight), sizeof(yHeight));
        file.write(reinterpret_cast<const char*>(&zHeight1), sizeof(zHeight1));
        file.write(reinterpret_cast<const char*>(&collAttr1), sizeof(collAttr1));
        file.write(reinterpret_cast<const char*>(&xAxis), sizeof(xAxis));
        file.write(reinterpret_cast<const char*>(&collAttr2), sizeof(collAttr2));
        file.write(reinterpret_cast<const char*>(&zHeight2), sizeof(zHeight2));
        file.write(reinterpret_cast<const char*>(&Width), sizeof(Width));
    }
};

struct Kov3CollDataElem {
    WORD yAxis = 0;
    WORD yHeight = 0;
    BYTE collAttr1 = 0;
    BYTE zHeight1 = 0;
    WORD xAxis = 0;
    BYTE collAttr2 = 0;
    BYTE zHeight2 = 0;
    WORD Width = 0; //实际的WIDTH

    void serialize(QFile &file) const {
        file.write(reinterpret_cast<const char*>(&yAxis), sizeof(yAxis));
        file.write(reinterpret_cast<const char*>(&yHeight), sizeof(yHeight));
        file.write(reinterpret_cast<const char*>(&collAttr1), sizeof(collAttr1));
        file.write(reinterpret_cast<const char*>(&zHeight1), sizeof(zHeight1));
        file.write(reinterpret_cast<const char*>(&xAxis), sizeof(xAxis));
        file.write(reinterpret_cast<const char*>(&collAttr2), sizeof(collAttr2));
        file.write(reinterpret_cast<const char*>(&zHeight2), sizeof(zHeight2));
        file.write(reinterpret_cast<const char*>(&Width), sizeof(Width));
    }
};

#pragma pack(pop) // 恢复默认对齐
