#ifndef COMMONHEADER_H
#define COMMONHEADER_H
#include <iostream>
#include <variant>
#include <QColor>
#include <QFile>
#include <QDataStream>
#include <QMessageBox>
#include <QVariant>
#include <vector>
#include <cassert>
#include <cstdint>
#include <QRgb>
#include <QMetaObject>
#include <QApplication>
#include <stdexcept>
#include "Tools/StructType.h"

#pragma execution_character_set("utf-8")

#ifdef QT_DEBUG
#include <cstdio> // for printf
#define DLog(...) printf(__VA_ARGS__);
#else
#define DLog(...) (void)0;
#endif

#define Swap16(value) (value >> 8) | (value << 8)

#define Swap32(value) ((value >> 24) & 0x000000FF) |\
((value >> 8) & 0x0000FF00) |\
    ((value << 8) & 0x00FF0000) |\
    ((value << 24) & 0xFF000000)
#define Swap64(value) ((value >> 56) & 0xff) |\
    ((value << 40) & 0xff000000000000) |\
    ((value << 24) & 0xff0000000000) |\
    ((value << 8) & 0xff00000000) |\
    ((value >> 8) & 0xff000000) |\
    ((value >> 24) & 0xff0000) |\
    ((value >> 40) & 0xff00) |\
    ((value << 56) & 0xff)

#define Swap16In32(value) (((value) >> 16) & 0x0000FFFF) | \
    (((value) & 0x0000FFFF) << 16)

#define UINT16_TO_INT16(x) static_cast<INT16>(x)

#define COLORREF_TO_QCOLOR(cr) QColor(GetRValue(cr), GetGValue(cr), GetBValue(cr))

//RenderImage()样式
#define RENDER_CENTER 0x1
#define RENDER_BG RENDER_CENTER
#define RENDER_FG 0x2
#define RENDER_FG_LEFT RENDER_FG
#define RENDER_HAND_FIX	0x4		//要显示拖动效果，就要加入这个风格

#define TRANSPARENT_COLOR	RGB(255,0,255)


#define ROW_COUNT 4 //定义行数
#define COL_COUNT 2048 //定义列数
#define KovCollDataElem "00000400000004000000"

#define AddressGap 0x00100000
#define AddressGap2 0x08000000
#define AddressGap3 0x10000000

#define KOVSWAP(value) ((Swap16In32(value))-AddressGap)
#define KOVSWAPNOADDR(value) ((Swap16In32(value)))
#define PGM2ADDRESS(value) (value - AddressGap3)

#define kLastSystem "LastSystem"
#define kLastCharacter "LastCharacter"

#define kSpaceString ""

#define kRoms "Roms"

#define MAX_MEM_PTR	0x100

#define UCHARADDRESS(pRomAddress)\
if (pRomAddress.left(2).toUpper() != "0X")\
    {\
            pRomAddress = "0x" + pRomAddress;\
    }\

namespace Utils {
// 异步显示消息框
    inline void showMessageBox(const QString& title, const QString& text, QMessageBox::Icon icon = QMessageBox::Critical, QWidget *parent = nullptr) {
        QMetaObject::invokeMethod(qApp, [=]() {
            QMessageBox msgBox(icon, title, text, QMessageBox::Ok, parent);
            msgBox.exec();
        }, Qt::QueuedConnection);
    }

    // 直接显示消息框
    inline void showMessageBoxDirect(const QString& title, const QString& text, QMessageBox::Icon icon = QMessageBox::Critical, QWidget *parent = nullptr) {
        QMessageBox msgBox(icon, title, text, QMessageBox::Ok, parent);
        msgBox.exec();
    }

    // 异步询问框
    inline QMessageBox::StandardButton showQuestionMessageBox(const QString& title, const QString& text, QMessageBox::StandardButtons buttons = QMessageBox::Ok | QMessageBox::Cancel, QWidget *parent = nullptr) {
        QMessageBox::StandardButton result = QMessageBox::Cancel;
        QMetaObject::invokeMethod(qApp, [&]() {
            result = QMessageBox::question(parent, title, text, buttons);
        }, Qt::BlockingQueuedConnection);
        return result;
    }

    // 直接询问框
    inline QMessageBox::StandardButton showQuestionMessageBoxDirect(const QString& title, const QString& text, QMessageBox::StandardButtons buttons = QMessageBox::Ok | QMessageBox::Cancel, QWidget *parent = nullptr) {
        return QMessageBox::question(parent, title, text, buttons);
    }
}


using Kov_CollElem = std::variant<UINT16, UINT32>;  // 定义Kov_CollElem类型
using Kov_Imgs = std::variant<Kov1_ImgList, Kov2_ImgList, PGM2_Image_List>;
using Kov_Img_Packges = std::variant<Kov1_ImgPack, PGM2_ImgPack>;
using Kov_Role = std::variant<KOV1_Role_Struc, KOV2_Role_Struc, PGM2Role, KOV2nl_Role_Struc>;
using Kov_Coordinate = std::variant<KOV1CoordinateInfo, KOV2CoordinateInfo, PGM2CoordinateInfo>;
using Kov_CollDataElem = std::variant<Kov1CollDataElem, Kov2CollDataElem, Kov3CollDataElem, Kov2nlCollDataElem>;
using Kov_OBJs = std::variant<PGM1_OBJ, PGM2_OBJ>;

/// 根据读取到的数据转换为结构体
template<typename T>
inline bool ReadDataAsStruct(const QString& filePath, UINT offset, T& outStruct)
{
    QFile file(filePath);

    // 尝试以只读和二进制模式打开文件
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        Utils::showMessageBox("错误", "无法打开文件: " + file.errorString());
        return false;
    }

    // 移动到指定的偏移量
    if (!file.seek(offset)) {
        Utils::showMessageBox("错误", "无法移动到指定偏移量: " + file.errorString());
        file.close();
        return false;
    }

    // 使用 QDataStream 读取数据
    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_5_15);  // 使用最新的 Qt 5.15 数据流版本，可以根据需要调整

    // 读取数据到 outStruct
    in.readRawData(reinterpret_cast<char*>(&outStruct), sizeof(T));

    if (in.status() != QDataStream::Ok) {
        Utils::showMessageBox("错误", "读取数据时发生错误" + file.errorString());
        file.close();
        return false;
    }

    file.close();
    return true;
}

/// 根据读取到的数据转换为结构体
inline bool ReadObjAsVariant(const QString& filePath, UINT offset, Kov_OBJs& outStruct, GameType type)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        Utils::showMessageBox("错误", "无法打开文件" + file.errorString());
        return false;
    }

    if (!file.seek(offset)) {
        Utils::showMessageBox("错误", "无法移动到指定偏移量" + file.errorString());
        file.close();
        return false;
    }

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_5_15);  // 使用 Qt 5.15 数据流版本，可以根据需要调整

    auto readObject = [&in](auto& obj) {
        in.readRawData(reinterpret_cast<char*>(&obj), sizeof(obj));
        return in.status() == QDataStream::Ok;
    };

    bool success = false;

    switch (type) {
    case GameType::KOV1:
    case GameType::KOV2: {
        PGM1_OBJ obj;
        success = readObject(obj);
        if (success) outStruct = obj;
        break;
    }
    case GameType::PGM2:
    case GameType::PGM2_TYPE1:
    case GameType::PGM2_TYPE2: {
        PGM2_OBJ obj;
        success = readObject(obj);
        if (success) outStruct = obj;
        break;
    }
    default:
        Utils::showMessageBox("错误", "未知的游戏类型");
        success = false;
    }

    if (!success) {
        Utils::showMessageBox("错误", "读取数据时发生错误");
    }

    file.close();
    return success;
}

inline bool ReadImagePackAsVariant(const QString& filePath, UINT offset, Kov_Img_Packges& outStruct, GameType type) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        Utils::showMessageBox("错误", "无法打开文件: " + file.errorString());
        return false;
    }

    if (!file.seek(offset)) {
        Utils::showMessageBox("错误", "无法移动到指定偏移量: " + file.errorString());
        file.close();
        return false;
    }

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_5_15);

    bool success = false;

    if (type == GameType::KOV1 || type == GameType::KOV2) {
        Kov1_ImgPack ImgPack;
        in.readRawData(reinterpret_cast<char*>(&ImgPack), sizeof(ImgPack));
        if (in.status() == QDataStream::Ok) {
            outStruct = ImgPack;
            success = true;
        }
    }
    else if (type == GameType::PGM2 || type == GameType::PGM2_TYPE1 || type == GameType::PGM2_TYPE2) {
        PGM2_ImgPack ImgPack;
        in.readRawData(reinterpret_cast<char*>(&ImgPack), sizeof(ImgPack));
        if (in.status() == QDataStream::Ok) {
            outStruct = ImgPack;
            success = true;
        }
    }
    else {
        assert(false); // 未知的 GameType
    }

    if (!success) {
        Utils::showMessageBox("错误", "读取数据时发生错误");
    }

    file.close();
    return success;
}

inline bool ReadRoleAsVariant(const QString& filePath, UINT offset, Kov_Role& outStruct, GameType type) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        return false;
    }

    if (!file.seek(offset)) {
        Utils::showMessageBox("错误", "无法移动到指定偏移量: " + file.errorString());
        file.close();
        return false;
    }

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_5_15);

    bool success = false;

    if (type == GameType::KOV1) {
        KOV1_Role_Struc role;
        in.readRawData(reinterpret_cast<char*>(&role), sizeof(role));
        if (in.status() == QDataStream::Ok) {
            outStruct = role;
            success = true;
        }
    }
    else if (type == GameType::KOV2) {
        KOV2_Role_Struc role;
        in.readRawData(reinterpret_cast<char*>(&role), sizeof(role));
        if (in.status() == QDataStream::Ok) {
            outStruct = role;
            success = true;
        }
    }
    else if (type == GameType::PGM2_TYPE2) {
        KOV2nl_Role_Struc role;
        in.readRawData(reinterpret_cast<char*>(&role), sizeof(role));
        if (in.status() == QDataStream::Ok) {
            outStruct = role;
            success = true;
        }
    }
    else if (type == GameType::PGM2 || type == GameType::PGM2_TYPE1) {
        PGM2Role role;
        in.readRawData(reinterpret_cast<char*>(&role), sizeof(role));
        if (in.status() == QDataStream::Ok) {
            outStruct = role;
            success = true;
        }
    }
    else {
        assert(false); // 未知的 GameType
    }

    if (!success) {
        Utils::showMessageBox("错误", "读取数据时发生错误");
    }

    file.close();
    return success;
}

template<typename T>
inline bool ReadBinaryDataWithStructArray(const QString& filePath, UINT offset, std::vector<T>& outData, UINT numElements) {
    Q_ASSERT(!filePath.isEmpty());
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        Utils::showMessageBox("错误", "无法打开文件: " + file.errorString());
        return false;
    }

    if (!file.seek(offset)) {
        Utils::showMessageBox("错误", "无法移动到指定偏移量: " + file.errorString());
        file.close();
        return false;
    }

    outData.resize(numElements);

    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_5_15);
    in.readRawData(reinterpret_cast<char*>(outData.data()), numElements * sizeof(T));

    file.close();

    if (in.status() != QDataStream::Ok) {
        Utils::showMessageBox("错误", "读取的数据量与期望不符 ");
        return false;
    }

    return true;
}

inline bool ReadImageDataWithVariant(const QString& filePath, UINT offset, std::vector<Kov_Imgs>& outData, UINT numElements, GameType gameType) {
    if (gameType == GameType::KOV1) {
        std::vector<Kov1_ImgList> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Imgs{ item });
            }
            return true;
        }
    }
    else if (gameType == GameType::KOV2) {
        std::vector<Kov2_ImgList> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Imgs{ item });
            }
            return true;
        }
    }
    else if (gameType == GameType::PGM2 || gameType == GameType::PGM2_TYPE1 || gameType == GameType::PGM2_TYPE2) {
        std::vector<PGM2_Image_List> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Imgs{ item });
            }
            return true;
        }
    }
    return false;
}

inline bool ReadCoordinateDataWithVariant(const QString& filePath, UINT offset, std::vector<Kov_Coordinate>& outData, UINT numElements, GameType gameType) {
    if (gameType == GameType::KOV1 || gameType == GameType::PGM2 || gameType == GameType::PGM2_TYPE1 || gameType == GameType::PGM2_TYPE2 || gameType == GameType::KOV2) {
        std::vector<KOV1CoordinateInfo> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Coordinate{ item });
            }
            return true;
        }
    }
    return false;
}

inline bool ReadOBJCoordinateDataWithVariant(const QString& filePath, UINT offset, std::vector<Kov_Coordinate>& outData, UINT numElements) {
    std::vector<KOV1CoordinateInfo> tempData;
    if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
        for (const auto& item : tempData) {
            outData.push_back(Kov_Coordinate{ item });
        }
        return true;
    }
    return false;
}

inline bool ReadWeaponCoordinateDataWithVariant(const QString& filePath, UINT offset, std::vector<Kov_Coordinate>& outData, UINT numElements, GameType gameType) {
    if (gameType == GameType::KOV1 || gameType == GameType::PGM2_TYPE2) {
        std::vector<KOV1CoordinateInfo> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Coordinate{ item });
            }
            return true;
        }
    }
    else if (gameType == GameType::KOV2) {
        std::vector<KOV2CoordinateInfo> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Coordinate{ item });  // Assuming there's a conversion constructor
            }
            return true;
        }
    }
    else if (gameType == GameType::PGM2 || gameType == GameType::PGM2_TYPE1) {
        std::vector<PGM2CoordinateInfo> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_Coordinate{ item });  // Assuming there's a conversion constructor
            }
            return true;
        }
    }
    return false;
}

inline bool ReadCollDataWithVariant(const QString& filePath, UINT offset, std::vector<Kov_CollDataElem>& outData, UINT numElements, GameType gameType) {
    if (gameType == GameType::KOV1) {
        numElements = numElements & 0xF;
        std::vector<Kov1CollDataElem> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_CollDataElem{ item });
            }
            return true;
        }
    }
    else if (gameType == GameType::KOV2) {
        numElements = (numElements >> 16) & 0xF;
        std::vector<Kov2CollDataElem> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_CollDataElem{ item });
            }
            return true;
        }
    }
    else if (gameType == GameType::PGM2_TYPE2) {
        numElements = numElements & 0xF;
        std::vector<Kov2nlCollDataElem> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_CollDataElem{ item });
            }
            return true;
        }
    }
    else if (gameType == GameType::PGM2 || gameType == GameType::PGM2_TYPE1) {
        numElements = (numElements >> 12) & 0xF;
        std::vector<Kov3CollDataElem> tempData;
        if (ReadBinaryDataWithStructArray(filePath, offset, tempData, numElements)) {
            for (const auto& item : tempData) {
                outData.push_back(Kov_CollDataElem{ item });
            }
            return true;
        }
    }
    return false;
}

// 读取二进制文件中的 WORD 值 (16 位)
inline uint16_t ReadWordFromBinFile(const QString& filePath, uint32_t offset, bool swap) {
    QFile file(filePath);
    uint16_t intValue = 0;

    if (file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        file.seek(offset);
        if (file.read(reinterpret_cast<char*>(&intValue), sizeof(uint16_t)) == sizeof(uint16_t)) {
            file.close();
            return swap ? Swap16(intValue) : intValue;  // 字节序交换
        }
        file.close();
    } else {
        Utils::showMessageBox("错误", "无法打文件");
    }

    return 0;
}

// 读取二进制文件中的 32 位整数
inline uint32_t ReadAddressFromBinFile(const QString& filePath, uint32_t offset, bool swap) {
    QFile file(filePath);
    uint32_t intValue = 0;

    if (file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        file.seek(offset);
        if (file.read(reinterpret_cast<char*>(&intValue), sizeof(uint32_t)) == sizeof(uint32_t)) {
            file.close();
            return swap ? KOVSWAPNOADDR(intValue) : intValue;  // 字节序交换
        }
        file.close();
    } else {
        Utils::showMessageBox("错误", "无法打文件");
    }

    return 0;
}

// 将十六进制字符串每两位之间插入空格
inline QString convertStringWithSpace(const QString& hexStr) {
    QString spacedHexStr;
    for (int i = 0; i < hexStr.length(); i += 2) {
        spacedHexStr += hexStr.mid(i, 2);
        if (i < hexStr.length() - 2) {
            spacedHexStr += " ";
        }
    }
    return spacedHexStr;
}

// 读取二进制文件中的 uint16_t 数据
inline std::vector<uint16_t> ReadBinaryData(const QString& filePath, uint32_t offset, uint32_t dataSize) {
    QFile file(filePath);
    std::vector<uint16_t> data;

    if (file.open(QIODevice::ReadOnly)) {
        file.seek(offset);

        uint32_t elementCount = dataSize / sizeof(uint16_t);
        data.resize(elementCount);

        qint64 bytesRead = file.read(reinterpret_cast<char*>(data.data()), elementCount * sizeof(uint16_t));

        // 如果读取的字节数少于请求的字节数，调整 std::vector 大小
        uint32_t elementsRead = bytesRead / sizeof(uint16_t);
        data.resize(elementsRead);

        file.close();
    } else {
        Utils::showMessageBox("错误", "无法打文件");
    }

    return data;
}

inline std::vector<uint8_t> ReadUint8BinaryData(const QString& filePath, uint32_t offset, uint32_t dataSize) {
    QFile file(filePath);
    std::vector<uint8_t> data;

    if (file.open(QIODevice::ReadOnly)) {
        file.seek(offset);
        // For uint8_t, dataSize is directly the number of elements since sizeof(uint8_t) == 1
        data.resize(dataSize);

        qint64 bytesRead = file.read(reinterpret_cast<char*>(data.data()), dataSize);
        // Adjust vector size if fewer bytes were read than requested
        data.resize(bytesRead);

        file.close();
    }
    else {
        Utils::showMessageBox("错误", "无法打文件");
    }

    return data;
}

// 读取二进制文件中的 uint32_t 数据
inline std::vector<uint32_t> ReadDwordBinaryData(const QString& filePath, uint32_t offset, uint32_t dataSize) {
    QFile file(filePath);
    std::vector<uint32_t> data;

    if (file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        file.seek(offset);

        uint32_t elementCount = dataSize / sizeof(uint32_t);
        data.resize(elementCount);

        qint64 bytesRead = file.read(reinterpret_cast<char*>(data.data()), elementCount * sizeof(uint32_t));

        // 如果读取的字节数少于请求的字节数，调整 std::vector 大小
        uint32_t elementsRead = bytesRead / sizeof(uint32_t);
        data.resize(elementsRead);

        file.close();
    } else {
        Utils::showMessageBox("错误", "无法打文件");
    }

    return data;
}

// 根据游戏类型读取数据，并处理不同的格式
inline bool ReadCollIndexWithVariant(const QString& filePath, uint32_t offset, std::vector<Kov_CollElem>& outData, uint32_t numElements, GameType gameType) {
    if (gameType == KOV1 || gameType == PGM2_TYPE2) {
        std::vector<uint16_t> tempData = ReadBinaryData(filePath, offset, numElements);
        for (const auto& item : tempData) {
            if (gameType == PGM2_TYPE2) {
                uint16_t temp = ((item & 0xFFF) << 4) | ((item >> 12) & 0xF);
                outData.push_back(temp);
            } else {
                outData.push_back(item);
            }
        }
        return true;
    } else if (gameType == KOV2 || gameType == PGM2 || gameType == PGM2_TYPE1) {
        std::vector<uint32_t> tempData = ReadDwordBinaryData(filePath, offset, numElements);
        for (const auto& item : tempData) {
            outData.push_back(item);
        }
        return true;
    }

    return false;
}


// 将 std::vector<uint16_t> 转换为带空格的十六进制字符串
inline QString VectorToHexStringV2(const std::vector<uint16_t>& data) {
    QString result;
    int byteCount = 0;

    for (size_t i = 0; i < data.size(); ++i) {
        result += QString::asprintf("%04X", data[i]);

        if (i < data.size() - 1) {
            result += " ";
        }
#ifdef Q_OS_MAC
        if (++byteCount == 12) {
#else
        if (++byteCount == 11) {
#endif
            result += "\n";
            byteCount = 0;
        }
    }

    return result;
}

inline QString VectorToHexStringV3(const std::vector<uint16_t>& data) {
    QString result;
    for (size_t i = 0; i < data.size(); i++) {
        // 先把uint16_t转成4位十六进制字符串
        QString hexStr = QString("%1").arg(data[i], 4, 16, QChar('0')).toUpper();

        // 分别取出高低字节字符串并添加到结果中
        result += hexStr.mid(0, 2);  // 取高字节
        result += " ";
        result += hexStr.mid(2, 2);  // 取低字节

        // 除了最后一个uint16_t的低字节，每个字节后面都加空格
        if (i < data.size() - 1) {
            result += " ";
        }
    }
    return result;
}

// 将字符转换为对应的十六进制值
inline uint8_t HexCharToValue(QChar ch) {
    if (ch.isDigit()) {
        return ch.toLatin1() - '0';
    } else if (ch >= 'A' && ch <= 'F') {
        return 10 + (ch.toLatin1() - 'A');
    } else if (ch >= 'a' && ch <= 'f') {
        return 10 + (ch.toLatin1() - 'a');
    }
    return 0;
}

// 将16进制字符串转换为字节数组
inline std::vector<uint8_t> HexQStringToVector(const QString& hexStr)
{
    std::vector<uint8_t> result;
    int length = hexStr.length();

    // 确保字符串有偶数个字符
    if ((length % 2) != 0) {
        Utils::showMessageBox("错误", "写入的数据应为偶数！");
        return result;
    }

    for (int i = 0; i < length; i += 2) {
        uint8_t high = HexCharToValue(hexStr[i]);
        uint8_t low = HexCharToValue(hexStr[i + 1]);
        uint8_t value = (high << 4) | low;
        result.push_back(value);
    }

    return result;
}

// 将 std::vector<uint16_t> 转换为十六进制字符串
inline QString VectorToHexString(const std::vector<uint16_t>& data) {
    QString result;
    int byteCount = 0;

    for (size_t i = 0; i < data.size(); ++i) {
        QString temp = QString("%1").arg(data[i], 4, 16, QChar('0')).toUpper();

        result += temp.left(2) + temp.mid(2);

        if (i < data.size() - 1) {
            result += " ";
        }

        if (++byteCount == 16) {
            result += "\n";
            byteCount = 0;
        }
    }

    return result;
}

// 读取文件内容到 std::vector<uint8_t>
inline std::vector<uint8_t> ReadFileToVector(const QString& filePath) {
    std::vector<uint8_t> data;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        Utils::showMessageBox("错误", "无法打开文件进行读取！ ");
        return data;
    }

    QByteArray fileData = file.readAll();
    data.assign(fileData.begin(), fileData.end());

    file.close();
    return data;
}

// 写入逆字节顺序
inline void WriteReversedBytes(const std::vector<uint16_t>& data, const QString& filePath) {
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        std::vector<uint16_t> reversedData = data;

        for (auto& value : reversedData) {
            value = (value >> 8) | (value << 8);
        }

        file.write(reinterpret_cast<const char*>(reversedData.data()), reversedData.size() * sizeof(uint16_t));
        file.close();
    } else {
        Utils::showMessageBox("错误", "无法打开文件进行写入！ ");
    }
}

// Swap 16-bit array for std::vector<uint8_t>
inline void Swap16Array(std::vector<uint8_t>& data) {
    if (data.size() % 2 != 0) {
        throw std::runtime_error("Vector size must be even for 16-bit swap.");
    }

    for (size_t i = 0; i < data.size(); i += 2) {
        std::swap(data[i], data[i + 1]);
    }
}

// Swap 16-bit for std::vector<uint16_t>
inline void Swap16Uint16Array(std::vector<uint16_t>& data) {
    for (auto& value : data) {
        value = (value >> 8) | (value << 8);
    }
}

inline void Swap32Array(std::vector<uint8_t>& data) {
    // 确保数据长度是4的倍数
    if (data.size() % 4 != 0) {
        throw std::runtime_error("Vector size must be a multiple of 4 for 32-bit swap.");
    }

    for (size_t i = 0; i < data.size(); i += 4) {
        // 交换第1个和第4个字节
        std::swap(data[i], data[i + 3]);
        // 交换第2个和第3个字节
        std::swap(data[i + 1], data[i + 2]);
    }
}

inline void Swap32Uint32Array(std::vector<uint16_t>& data) {
    // 确保数据长度是2的倍数，以确保可以被看作是32位数的集合
    if (data.size() % 2 != 0) {
        throw std::runtime_error("Vector size must be even for 32-bit swap.");
    }

    for (size_t i = 0; i < data.size(); i += 2) {
        // 交换相邻的两个 uint16_t 值
        std::swap(data[i], data[i + 1]);
    }
}

// 写入数据到文件并交换字节顺序
inline bool WriteVectorToFile(const QString& filePath, std::vector<uint8_t>& data, qint64 index)
{
    try {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadWrite)) {
            return false;
        }

        file.seek(index);
        if (!data.empty()) {
            Swap16Array(data);
            file.write(reinterpret_cast<const char*>(data.data()), data.size());
        }

        file.close();
        return true;
    } catch (...) {
        return false;
    }
}

// 从文件读取数据到 std::vector<uint16_t>
inline std::vector<uint16_t> ReadFileToVector16(const QString& filePath) {
    std::vector<uint16_t> data16;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Unbuffered)) {
        return data16;
    }

    QByteArray fileData = file.readAll();
    std::vector<uint8_t> data(fileData.begin(), fileData.end());

    data16.reserve(data.size() / 2);
    for (size_t i = 0; i < data.size(); i += 2) {
        if (i + 1 < data.size()) {
            uint16_t combined = static_cast<uint16_t>(data[i]) | (static_cast<uint16_t>(data[i + 1]) << 8);
            data16.push_back(combined);
        }
    }

    file.close();
    return data16;
}

// 将 RGB555 数据转换为 QRgb 的色盘（转换前 32 个 RGB555 数据）
inline QVector<QRgb> RGB555ToQRgb(const std::vector<uint16_t>& rgb555Data) {
    QVector<QRgb> colorTable(256); // 初始化大小为 256 的 QVector

    for (size_t i = 0; i < rgb555Data.size() && i < 256; ++i) {
        uint16_t nColour = rgb555Data[i];

        int r = (nColour & 0x7C00) >> 7;  // Red
        r |= r >> 5;
        int g = (nColour & 0x03E0) >> 2;  // Green
        g |= g >> 5;
        int b = (nColour & 0x001F) << 3;  // Blue
        b |= b >> 5;

        // 使用 qRgb 构建 QRgb 并存储到 colorTable 中
        colorTable[i] = qRgb(r, g, b);
    }

    return colorTable;
}

// 将 RGB555 数据转换为 QColor 的色盘（转换全部 RGB555 数据）
inline QVector<QColor> PalHexToQColor(const std::vector<uint16_t>& rgb555Data) {
    QVector<QColor> colorTable(256); // 根据输入大小初始化 QVector
    for (size_t i = 0; i < rgb555Data.size() && i < 256; ++i) {
        uint16_t nColour = rgb555Data[i];
        int r = (nColour & 0x7C00) >> 7;  // Red
        r |= r >> 5;
        int g = (nColour & 0x03E0) >> 2;  // Green
        g |= g >> 5;
        int b = (nColour & 0x001F) << 3;  // Blue
        b |= b >> 5;
        // 使用 QColor 构建颜色并存储到 colorTable 中
        colorTable[i] = QColor(r, g, b);
    }
    return colorTable;
}

// 将 RGB555 数据转换为 QRgb 的色盘（转换全部 RGB555 数据）
inline QVector<QRgb> PalHexToQRgb(const std::vector<uint16_t>& rgb555Data) {
    QVector<QRgb> colorTable(256); // 根据输入大小初始化 QVector

    for (size_t i = 0; i < rgb555Data.size() && i < 256; ++i) {
        uint16_t nColour = rgb555Data[i];

        int r = (nColour & 0x7C00) >> 7;  // Red
        r |= r >> 5;
        int g = (nColour & 0x03E0) >> 2;  // Green
        g |= g >> 5;
        int b = (nColour & 0x001F) << 3;  // Blue
        b |= b >> 5;

        // 使用 qRgb 构建 QRgb 并存储到 colorTable 中
        colorTable[i] = qRgb(r, g, b);
    }

    return colorTable;
}

inline std::vector<UINT16> ConvertABGRToRGB555(const std::vector<UINT32>& abgrVec) {
    std::vector<UINT16> rgb555Vec;

    for (UINT32 abgr : abgrVec) {
        // 提取 ABGR 分量
        UINT32 a = (abgr >> 16) & 0xFF;
        UINT32 b = (abgr >> 8) & 0xFF;
        UINT32 g = (abgr >> 0) & 0xFF;
        UINT32 r = abgr & 0xFF;

        UINT16 u1 = a >> 3;
        UINT16 u2 = b >> 3;
        UINT16 u3 = g >> 3;
        UINT16 rgb555 = (u1 << 10) | (u2 << 5) | u3;
        if (rgb555)
        {
            rgb555 |= 0x8000;
        }

        rgb555Vec.push_back(rgb555);
    }

    return rgb555Vec;
}

inline QImage Create8BitBitmapInfo(const std::vector<uint16_t>& rgb555Data, int width, int height, GameType gametype, const QRgb& color) {
    // 创建一个 8 位索引颜色图像
    QImage image(width, height, QImage::Format_Indexed8);

    // 获取 RGB555 的颜色表并转换为 RGBQUAD
    QVector<QRgb> colorTable = PalHexToQRgb(rgb555Data);

    INT colorIndex = 0;
    if (gametype == GameType::KOV1 || gametype == GameType::KOV2)
        colorIndex = 255;

    colorTable[colorIndex] = color;

    // 设置调色板
    image.setColorTable(colorTable);

    return image;
}

inline std::vector<uint8_t> ConvertToUint8Vector(const std::vector<uint16_t>& input) {
    std::vector<uint8_t> output;

    // 预留足够的空间以避免重复分配
    output.reserve(input.size() * 2);

    for (uint16_t value : input) {
        // 提取高8位和低8位
        uint8_t highByte = value >> 8;
        uint8_t lowByte = value & 0xFF;

        // 将这两个字节添加到输出向量中
        output.push_back(highByte);
        output.push_back(lowByte);
    }

    return output;
}

inline std::vector<uint16_t> ConvertUint8VectorToUint16(const std::vector<uint8_t>& vec8) {
    std::vector<uint16_t> vec16;
    // 预留足够的空间。如果vec8有奇数个元素，最后一个元素将单独处理。
    vec16.reserve((vec8.size() + 1) / 2);

    size_t i = 0;
    // 处理vec8中的每个元素，每次处理两个元素。
    for (; i + 1 < vec8.size(); i += 2) {
        // 将两个uint8_t合并为一个uint16_t，vec8[i]作为高位字节。
        uint16_t value = (static_cast<uint16_t>(vec8[i]) << 8) | vec8[i + 1];
        vec16.push_back(value);
    }

    // 如果vec8有奇数个元素，处理最后一个元素。
    if (i < vec8.size()) {
        // 可以选择将最后一个元素放在结果的高位或低位。
        // 这里将其放在高位，低位填充0。
        uint16_t lastValue = static_cast<uint16_t>(vec8[i]) << 8;
        vec16.push_back(lastValue);
    }

    return vec16;
}

inline bool WriteRgb555toActFile(QString & filePath, std::vector<uint8_t>& usPalette) {
    int colorCount = usPalette.size() / 2; // 计算颜色数量

    std::vector<uint8_t> ucPalette(768, 0); // 初始化为0，以填充不足768字节的部分
    for (int i = 0; i < colorCount && i < 256; ++i) { // 确保不超过256种颜色
        UINT16 nColour = (usPalette[i * 2] << 8) + usPalette[i * 2 + 1];
        UINT8 r = (nColour & 0x7C00) >> 7;    // Red
        UINT8 g = (nColour & 0x03E0) >> 2;    // Green
        UINT8 b = (nColour & 0x001F) << 3;    // Blue

        ucPalette[i * 3] = r;
        ucPalette[i * 3 + 1] = g;
        ucPalette[i * 3 + 2] = b;
    }
    ucPalette[765] = ucPalette[767] = 0xFF; // 设置特定位置的值

    // 使用QFile打开文件并写入数据
    QFile file(filePath);
    file.open(QIODevice::WriteOnly);
    // 写入数据到文件
    file.write(reinterpret_cast<const char*>(ucPalette.data()), ucPalette.size());
    // 关闭文件
    file.close();
    return true;
}

inline bool WriteRgb555toPalFile(const QString& filePath, const std::vector<uint8_t>& usPalette) {
    // 打开文件
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        Utils::showMessageBox("错误", "无法创建文件");
        return false;
    }

    const DWORD colorDataSize = static_cast<DWORD>(usPalette.size() / 2 * 4);
    const DWORD fileSize = 4 + (4 + 4) + (4 + 4 + 2 + 2 + colorDataSize); // "PAL "和"data" + 数据块定义 + 颜色数据

    // 写入RIFF头
    file.write("RIFF", 4);
    file.write(reinterpret_cast<const char*>(&fileSize), 4);
    file.write("PAL ", 4);

    // 写入数据块头
    file.write("data", 4);
    file.write(reinterpret_cast<const char*>(&colorDataSize), 4);

    // 写入版本和颜色数量
    UINT16 version = 0x0300;
    UINT16 colorCount = static_cast<UINT16>(usPalette.size() / 2);
    file.write(reinterpret_cast<const char*>(&version), 2);
    file.write(reinterpret_cast<const char*>(&colorCount), 2);

    int colorTotal = usPalette.size() / 2; // 计算颜色数量

    for (int i = 0; i < 256; ++i) { // 确保不超过256种颜色

        if (i < colorTotal)
        {
            UINT16 nColour = (usPalette[i * 2] << 8) + usPalette[i * 2 + 1];
            UINT8 r = (nColour & 0x7C00) >> 7;    // Red
            UINT8 g = (nColour & 0x03E0) >> 2;    // Green
            UINT8 b = (nColour & 0x001F) << 3;    // Blue
            UINT8 palColor[4] = { r, g, b, 0 };
            file.write(reinterpret_cast<const char*>(palColor), sizeof(palColor));
        }
        else if (i == 255)
        {
            UINT8 palColor[4] = { 0xff, 0, 0xff, 0 };
            file.write(reinterpret_cast<const char*>(palColor), sizeof(palColor));
        }
        else
        {
            UINT8 palColor[4] = { 0 };
            file.write(reinterpret_cast<const char*>(palColor), sizeof(palColor));
        }
    }

    // 关闭文件
    file.close();
    return true;
}

inline std::vector<uint16_t> ReadPGM1Act2RomHex(const QString& filePath, INT32 count)
{
    QFile file(filePath);
    std::vector<uint16_t> usPalette(count);
    if (file.open(QIODevice::ReadOnly | QIODevice::Unbuffered))
    {
        UINT64 fileSize = file.size(); // 获取文件大小
        std::vector<BYTE> ucPalette(fileSize);
        file.read(reinterpret_cast<char*>(ucPalette.data()), fileSize); // 读取文件内容

        file.close();

        for (INT32 i = 0; i < count; ++i)
        {
            BYTE uc1 = ucPalette[3 * i + 0];
            BYTE uc2 = ucPalette[3 * i + 1];
            BYTE uc3 = ucPalette[3 * i + 2];

            UINT16 u1 = uc1 >> 3;
            UINT16 u2 = uc2 >> 3;
            UINT16 u3 = uc3 >> 3;
            UINT16 u = (u1 << 10) | (u2 << 5) | u3;
            if(u)
            {
                u |= 0x8000;
            }
            usPalette[i] = u;
        }
    }
    return usPalette;
}

inline std::vector<uint16_t> ReadPGM1Pal2RomHex(const QString& filePath, INT32 count)
{
    QFile file(filePath);
    std::vector<uint16_t> usPalette(count);
    if (file.open(QIODevice::ReadOnly | QIODevice::Unbuffered))
    {
        UINT64 fileSize = file.size(); // 获取文件大小
        std::vector<BYTE> ucPalette(fileSize);
        file.read(reinterpret_cast<char*>(ucPalette.data()), fileSize); // 读取文件内容
        file.close();

        for (INT32 i = 0; i < count; ++i)
        {
            BYTE uc1 = ucPalette[24 + 4 * i + 0];
            BYTE uc2 = ucPalette[24 + 4 * i + 1];
            BYTE uc3 = ucPalette[24 + 4 * i + 2];

            UINT16 u1 = uc1 >> 3;
            UINT16 u2 = uc2 >> 3;
            UINT16 u3 = uc3 >> 3;
            UINT16 u = (u1 << 10) | (u2 << 5) | u3;
            if (u)
            {
                u |= 0x8000;
            }
            usPalette[i] = u;
        }
    }
    return usPalette;
}

inline uint16_t RGBQUADToRGB555(const QRgb& color)
{
    uint8_t red = qRed(color);
    uint8_t green = qGreen(color);
    uint8_t blue = qBlue(color);

    // 将每个通道的值压缩到 5 位
    uint16_t rgb555 = ((red >> 3) & 0x1F) << 10 | ((green >> 3) & 0x1F) << 5 | ((blue >> 3) & 0x1F);

    if (rgb555)
    {
        rgb555 |= 0x8000;
    }

    return rgb555;
}

inline std::vector<BYTE> ExpandBitmap(BYTE* originalPixels, int newWidth, int newHeight, int originalWidth, int originalHeight, int paddingTop, int paddingBottom, int paddingLeft, int paddingRight, INT32 blankPal = 255) {

    std::vector<BYTE> newPixels(newWidth * newHeight, blankPal);

    for (int y = 0; y < originalHeight; ++y) {
        for (int x = 0; x < originalWidth; ++x) {
            int newX = x + paddingLeft;
            int newY = (newHeight - 1) - (y + paddingBottom);
            int newIndex = newY * newWidth + newX;
            int oldIndex = ((originalHeight - 1) - y) * originalWidth + x;
            newPixels[newIndex] = originalPixels[oldIndex];
        }
    }

    return newPixels;
}

inline std::vector<BYTE> MergeBitmaps(const BYTE* backgroundPixels, int bgWidth, int bgHeight, const BYTE* foregroundPixels, int fgX, int fgY, int fgWidth, int fgHeight, INT32 blankPal = 255) {
    int width = bgWidth;
    int height = bgHeight;

    std::vector<BYTE> mergedPixels(width * height);
    memcpy(mergedPixels.data(), backgroundPixels, width * height);

    for (int y = 0; y < fgHeight; ++y) {
        for (int x = 0; x < fgWidth; ++x) {
            int bgX = fgX + x;
            int bgY = fgY + y;
            if (bgX < 0 || bgX >= width || bgY < 0 || bgY >= height) continue;

            BYTE pixel = foregroundPixels[y * fgWidth + x];
            if (pixel != blankPal) { // 255是透明色
                mergedPixels[bgY * width + bgX] = pixel;
            }
        }
    }

    return mergedPixels;
}

inline void FlipHorizontal(BYTE* pixels, int width, int height) {
    for (int y = 0; y < height; ++y) {
        BYTE* row = pixels + y * width;
        for (int x = 0; x < width / 2; ++x) {
            BYTE temp = row[x];
            row[x] = row[width - 1 - x];
            row[width - 1 - x] = temp;
        }
    }
}

inline void FlipVertical(BYTE* pixels, int width, int height) {
    BYTE* tempRow = new BYTE[width];
    for (int y = 0; y < height / 2; ++y) {
        BYTE* topRow = pixels + y * width;
        BYTE* bottomRow = pixels + (height - 1 - y) * width;
        memcpy(tempRow, topRow, width); // 复制上面的行到临时行
        memcpy(topRow, bottomRow, width); // 将下面的行复制到上面的行
        memcpy(bottomRow, tempRow, width); // 将临时行（原上面的行）复制到下面的行
    }
    delete[] tempRow;
}

inline void FlipBoth(BYTE* pixels, int width, int height) {
    int size = width * height;
    BYTE* tempPixels = new BYTE[size];
    memcpy(tempPixels, pixels, size);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int srcIndex = y * width + x;
            int destIndex = (height - 1 - y) * width + (width - 1 - x);
            pixels[destIndex] = tempPixels[srcIndex];
        }
    }

    delete[] tempPixels;
}

// 声明用于转换十六进制字符串到DWORD的函数
inline DWORD HexStringToDword(const QString& hexStr) {
    bool ok;
    DWORD value = hexStr.toUInt(&ok, 16); // 16 表示十六进制
    return value;
}

// 解析逗号分隔的十六进制地址字符串，返回包含数值的向量
inline std::vector<DWORD> ParseHexAddresses(const QString& input) {
    std::vector<DWORD> addresses;
    QStringList tokens = input.split(",");

    for (const QString& token : tokens) {
        addresses.push_back(HexStringToDword(token.trimmed())); // 使用 trimmed() 去除可能的空白字符
    }
    return addresses;
}

inline UINT HexStringToUint(const QString& hexStr)
{
    UINT len = hexStr.length(), result = 0;
    QChar ch;
    for (UINT i = 0; i < len; ++i)
    {
        ch = hexStr.at(i);
        if ((ch >= 'A' && ch <= 'F') || (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f'))
        {
            if (ch >= '0' && ch <= '9')
                result = result * 16 + (ch.unicode() - '0');
            else if (ch >= 'A' && ch <= 'F')
                result = result * 16 + (10 + ch.unicode() - 'A');
            else
                result = result * 16 + (10 + ch.unicode() - 'a');
        }
        else
        {
            return result;
        }
    }
    return result;
}

/// <summary>
/// 写入坐标
/// </summary>
/// <param name="coordinates"></param>
/// <param name="filePath"></param>
inline void serializeKovCoordinates(const std::vector<Kov_Coordinate>& coordinates, const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadWrite | QIODevice::Unbuffered)) {
        std::cerr << "Failed to open file for writing.\n";
        return;
    }

    for (const auto& coord : coordinates) {
        std::visit([&file](auto&& arg) {
            arg.serialize(file);
        }, coord);
    }

    file.close();
}

inline void serializeCollElemDatas(const std::vector<std::vector<Kov_CollDataElem>>& collDataElems, const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadWrite)) {
        std::cerr << "Failed to open file for writing.\n";
        return;
    }

    for (const auto& elems : collDataElems) {
        for (const auto& elem : elems) {
            std::visit([&file](auto&& arg) {
                arg.serialize(file);
            }, elem);
        }
    }

    file.close();
}

inline bool JudgeHex_Char(QChar a) {
    if ((a >= '0' && a <= '9') || (a >= 'a' && a <= 'f') || (a >= 'A' && a <= 'F'))
    {
        return 1;
    }
    return 0;
}

inline bool JudgeHex_String(QString b) {
    if (b.isEmpty()) return false;
    int nLen = b.length();
    int i = 0;
    while (i < nLen)
    {
        if (0 == JudgeHex_Char(b.at(i)))
        {
            return 0;
        }
        i++;
    };
    return true;
}

inline bool CFx(int a, int b, UINT& c)
{
    c = 1;
    if (0 == b && 0 != a)
    {
        c = 1;
    }
    else if (1 == b)
    {
        c = a;
    }
    else if (2 <= b)
    {
        for (int i = 1; i <= b; i++)
        {
            c = c * a;
        }

    }
    else
    {
        return -1;
    }
    return 1;
}

inline int GetUIntFromHexStringx(QString s, unsigned int& ui)
{
    s = s.trimmed();  // 去除左边和右边的空白字符
    int x = 0;

    // 跳过前导的'0'
    while (x < s.length() && s.at(x) == '0') {
        x++;
    }

    s = s.mid(x);  // 获取去掉前导0的字符串

    // 检查长度是否超限
    if (s.length() >= 9) {
        ui = static_cast<unsigned int>(-5);
        return -1;
    }

    s = "0" + s;  // 防止字符串为空

    ui = 0;
    if (s.isEmpty()) {
        return -2;
    }

    // 检查是否为合法的十六进制字符串
    if (JudgeHex_String(s) == 0) {
        ui = 0;
        return 0;
    }

    int nLen = s.length();
    unsigned char c1, c2;
    unsigned int ul;
    ui = 0;

    // 逐个字符处理
    for (int i = 0; i < nLen; i++) {
        c1 = s.at(i).toLatin1();

        // 转换字符为对应的十六进制值
        if ('0' <= c1 && c1 <= '9') {
            c2 = c1 - '0';
        } else if ('a' <= c1 && c1 <= 'f') {
            c2 = c1 - 'a' + 0xa;
        } else if ('A' <= c1 && c1 <= 'F') {
            c2 = c1 - 'A' + 0xA;
        } else {
            return -3;  // 非法字符
        }

        // 根据字符位置和进制计算对应值
        CFx(16, (nLen - 1 - i), ul);
        ui += c2 * ul;
    }
    return 1;
}


inline UINT StringToUintxReal(QString a)
{
    a = a.toLower();     // 转换为小写
    a = a.trimmed();     // 去除左右空格

    // 如果不是以 "0x" 开头的十六进制字符串
    if (!a.startsWith("0x")) {
        return a.toUInt(nullptr, 16);  // 将字符串按16进制转换为整数
    }

    UINT ui;
    // 去掉 "0x" 前缀并调用 GetUIntFromHexStringx
    GetUIntFromHexStringx("0" + a.mid(2), ui);

    return ui;
}


inline UINT HexStringToUintNew(QString m_HexStr)
{
    UINT len = m_HexStr.length(), result = 0;
    QChar ch;  // 使用 QChar 来处理单个字符
    for (UINT i = 0; i < len; i++)
    {
        ch = m_HexStr.at(i);  // 使用 at() 方法获取字符
        if ((ch <= 'F' && ch >= 'A') || (ch >= '0' && ch <= '9') || (ch <= 'f' && ch >= 'a'))
        {
            if (ch <= '9' && ch >= '0')
                result = result * 16 + (ch.toLatin1() - '0');  // 将 QChar 转为 Latin1 编码处理
            else if (ch <= 'F' && ch >= 'A')
                result = result * 16 + (10 + ch.toLatin1() - 'A');
            else
                result = result * 16 + (10 + ch.toLatin1() - 'a');
        }
        else
            return result;  // 如果发现不是有效的十六进制字符，直接返回当前结果
    }
    return result;
}


inline UINT StringToUintx(QString a)
{
    if ("-" != a.left(1))
    {
        return StringToUintxReal(a);
    }
    else
    {
        return ((0xffffffff - StringToUintxReal(a.mid(1))) + 1);
    }
}

inline QString Swap32String(QString s_Dz)
{
    QString sTemp = s_Dz;

    // 如果字符串不包含 "0x" 前缀，则添加并进行格式化
    if (!s_Dz.contains("0x", Qt::CaseInsensitive)) {
        s_Dz = QString("%1").arg(StringToUintx("0x" + sTemp), 8, 16, QChar('0')).toUpper();
    } else {
        s_Dz = QString("%1").arg(StringToUintx(sTemp), 8, 16, QChar('0')).toUpper();
    }

    QString s_Zz;

    // 判断是否为有效的十六进制字符串
    if (!JudgeHex_String(s_Dz)) {
        return "0";
    } else {
        // 如果长度不是 8 则返回 "0"
        if (s_Dz.length() != 8) {
            return "0";
        }

        // 按照顺序交换字符串中的字节
        s_Zz = QString("%1%2%3%4")
                   .arg(s_Dz.right(2))     // 取出右边 2 位
                   .arg(s_Dz.mid(4, 2))    // 取出中间的 4-6 位
                   .arg(s_Dz.mid(2, 2))    // 取出中间的 2-4 位
                   .arg(s_Dz.left(2));     // 取出左边的 2 位

        return s_Zz;
    }
}


inline QString Swap16String(QString s_Dz)
{
    QString sTemp = s_Dz;

    // 如果字符串不包含 "0x"，则进行格式化处理
    if (!s_Dz.contains("0x", Qt::CaseInsensitive)) {
        s_Dz = QString("%1").arg(StringToUintx("0x" + sTemp), 8, 16, QChar('0')).toUpper();
    } else {
        s_Dz = QString("%1").arg(StringToUintx(sTemp), 8, 16, QChar('0')).toUpper();
    }

    QString s_Zz;

    // 判断是否为有效的十六进制字符串
    if (!JudgeHex_String(s_Dz)) {
        return "0";
    } else {
        // 如果长度不是 8，则返回 "0"
        if (s_Dz.length() != 8) {
            return "0";
        }

        // 格式化字符串，按 16 位交换字节顺序
        s_Zz = QString("%1%2%3%4")
                   .arg(s_Dz.mid(2, 2))   // 从索引 2 开始的两位
                   .arg(s_Dz.left(2))     // 从索引 0 开始的两位
                   .arg(s_Dz.right(2))    // 取出最右边的两位
                   .arg(s_Dz.mid(4, 2));  // 从索引 4 开始的两位
        return s_Zz;
    }
}

inline QString convertSwap32Hex(LONG hex)
{
    // 将 LONG 型数字格式化为 8 位十六进制字符串
    QString str = QString("%1").arg(hex, 8, 16, QChar('0')).toUpper();

    // 先调用 Swap32String，然后调用 Swap16String 进行进一步处理
    str = Swap32String(str);
    str = Swap16String(str);
    return str;
}

/*********************************************************************************
**函数名称:ConvertSpriteToMask
**函数功能:把图片转换成bROM
**输入参数:Tile图片数据,Buffer要转换的数据
**输出参数:无
*********************************************************************************/

inline void ConvertSpriteToMask(BYTE* Tile, BYTE* Buffer, DWORD width, DWORD height, UINT32& nWritedData)
{
    nWritedData = 0;
    for (DWORD OuterLoop = 0; OuterLoop < height * width / 8; OuterLoop++)
    {
        BYTE	Mask = 0;

        for (DWORD InnerLoop = 0; InnerLoop < 8; InnerLoop++)
        {
            if (0xff == *Tile)
            {
                Mask |= (1 << InnerLoop);
            }

            Tile++;
        }

        *Buffer = Mask;
        Buffer++;
        nWritedData++;
    }

}

inline void ConvertSpriteToBuffer(BYTE* Tile, WORD* Buffer, DWORD width, DWORD height, UINT32& nWritedData)
{
    nWritedData = 0;
    for (DWORD Loop = 0; Loop < height * width;)
    {
        while (*Tile == 0xff)
        {
            Tile++;
            Loop++;
        }

        WORD	Pixel1 = (WORD)(*Tile & 0x1F);
        Tile++;
        Loop++;

        while (*Tile == 0xff)
        {
            Tile++;
            Loop++;
        }

        WORD	Pixel2 = (WORD)(*Tile & 0x1F);
        Tile++;
        Loop++;

        while (*Tile == 0xff)
        {
            Tile++;
            Loop++;
        }

        WORD	Pixel3 = (WORD)(*Tile & 0x1F);
        Tile++;
        Loop++;

        WORD	Pixel = 0x8000 | (Pixel3 << 10) | (Pixel2 << 5) | (Pixel1);

        *Buffer = Pixel;

        Buffer++;
        nWritedData += 2;
    }

}

inline QString ConvertQString_DzToZz2(QString s_Dz)
{
    QString s_Zz;

    // 判断是否为有效的十六进制字符串
    if (!JudgeHex_String(s_Dz)) {
        return "0";
    } else {
        // 检查第一个字符是否为 'f'（0xf） 或 字符串长度不为6
        if (s_Dz.left(1).toInt(nullptr, 16) == 0xF || s_Dz.length() != 6) {
            return "0";
        }

        // 格式化字符串，按要求转换并组合
        s_Zz = QString("%1%200%3%4")
                   .arg(s_Dz.left(1).toInt() + 1, 0, 16)   // 第一个字符转换为整数后加 1
                   .arg(s_Dz.mid(1, 1))                    // 获取中间的字符
                   .arg(s_Dz.right(2))                     // 获取最右边的两位
                   .arg(s_Dz.mid(2, 2));                   // 获取从索引 2 开始的两位

        return s_Zz;
    }
}

inline UINT StringToUintab(QString a)
{
    if ("-" != a.left(1))
    {
        return StringToUintxReal(a);
    }
    else
    {
        return ((0xffffffff - StringToUintxReal(a.mid(1))) + 1);
    }
}


#endif // COMMONHEADER_H
