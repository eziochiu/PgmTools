#include "ConfigReader.h"
#include <QStringDecoder>

ConfigReader::ConfigReader(const QString &filePath, QObject *parent)
    : QObject(parent), settings(new QSettings(filePath, QSettings::IniFormat, this))
{
}

void ConfigReader::loadCharacters(const QString& iniPath, const QString& section) {
    QFile file(iniPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "无法打开文件:" << iniPath;
        return;
    }

    QTextStream in(&file);

    bool inSection = false;  // 是否进入指定的 section
    QString line;

    while (!in.atEnd()) {
        line = in.readLine().trimmed();  // 读取一行并去除两端的空格

        // 跳过注释或空行
        if (line.isEmpty() || line.startsWith(";") || line.startsWith("#")) {
            continue;
        }

        // 检查是否是 section 名
        if (line.startsWith("[") && line.endsWith("]")) {
            QString currentSection = line.mid(1, line.length() - 2).trimmed();
            inSection = (currentSection == section);  // 判断是否进入目标 section
            continue;
        }

        // 只处理目标 section 中的内容
        if (inSection) {
            QStringList keyValuePair = line.split("=", Qt::SkipEmptyParts);
            if (keyValuePair.size() != 2) {
                continue;  // 如果不符合 key=value 形式，跳过
            }

            QString key = keyValuePair[0].trimmed();
            QString value = keyValuePair[1].trimmed();

            // 将 value 分割
            QStringList parts = value.split(',', Qt::SkipEmptyParts);  // 分割为 parts

            // 填充角色信息
            RoleDisplay role;
            role.charName = key;  // 角色名

            // 解析各个部分的内容
            role.charAddr = parts.size() > 0 ? parts[0].trimmed().toLong(nullptr, 16) : 0;  // 地址部分
            role.palCount = parts.size() > 1 ? parts[1].trimmed().toInt() : 0;  // 数量部分
            role.WpCount = parts.size() > 2 ? parts[2].trimmed().toInt() : 0;   // 数量部分
            role.roleOrgin = parts.size() > 3 ? parts[3].trimmed().toLong(nullptr, 16) : 0;  // 角色来源
            role.roleJudgeIndex = parts.size() > 4 ? parts[4].trimmed().toLong(nullptr, 16) : 0;  // 索引
            role.roleJudgeData = parts.size() > 5 ? parts[5].trimmed().toLong(nullptr, 16) : 0;  // 数据

            // 将解析到的角色信息存入角色列表
            characters.append(role);
        }
    }

    file.close();  // 关闭文件
}

QList<RoleDisplay> ConfigReader::getCharacters() const {
    return characters;
}

// 读取General部分
QString ConfigReader::getGameName() const {
    return getValueAsString("Game/gameName");
}

QString ConfigReader::getValueAsString(const QString& key) const {
    QVariant value = settings->value(key);
    if (value.type() == QVariant::String) {
        return value.toString();
    }
    else {
        // 如果值不是字符串类型，尝试将其转换为字节数组并使用 UTF-8 解码
        return QString::fromUtf8(value.toByteArray());
    }
}

QString ConfigReader::GetLastSystem() const {
    return settings->value("Config/LastSystem").toString();
}

void ConfigReader::setLastSystem(QString lastSystem) {
    settings->setValue("Config/LastSystem", lastSystem);
}

QString ConfigReader::GetLastCharacter() const {
    return settings->value("Config/LastCharacter").toString();
}

QString ConfigReader::GetLastObjAddr() const {
    return settings->value("Config/LastObjAddr").toString();
}

void ConfigReader::setLastObjAddr(QString addresses) {
    settings->setValue("Config/LastObjAddr", addresses);
}

QString ConfigReader::GetLastRoleAddr() const {
    return settings->value("Config/LastRoleAddr").toString();
}

void ConfigReader::setLastRoleAddr(QString addresses) {
    settings->setValue("Config/LastRoleAddr", addresses);
}

QString ConfigReader::GetLastImagePackAddr() const {
    // 尝试不同的可能格式
    QString addr = settings->value("Config/LastImagePackAddr").toString();
    if (addr.isEmpty()) {
        // 也许配置项的名字有问题，尝试其他可能的格式
        addr = settings->value("Config/lastimagepackaddr").toString();
    }
    if (addr.isEmpty()) {
        // 直接从ini文件中读取
        QFile file(settings->fileName());
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            while (!in.atEnd()) {
                QString line = in.readLine();
                if (line.contains("LastImagePackAddr", Qt::CaseInsensitive)) {
                    addr = line.section('=', 1).trimmed();
                    break;
                }
            }
            file.close();
        }
    }

    qDebug() << "Raw value:" << addr;  // 调试输出原始值

    if (addr.isEmpty()) {
        return QString();
    }

    QStringList addrList = addr.split(",", Qt::SkipEmptyParts);
    for (int i = 0; i < addrList.size(); ++i) {
        addrList[i] = addrList[i].trimmed();
    }

    return addrList.join(",");
}

void ConfigReader::setLastImagePackAddr(QString addresses) {
    settings->setValue("Config/LastImagePackAddr", addresses);
    settings->sync();
}

QColor ConfigReader::GetCustomBgColor() const {
    // 获取颜色字符串
    QString colorStr = settings->value("Config/CustomBgColor").toString();

    // 如果字符串以#号开头，去掉它
    if (colorStr.startsWith('#')) {
        colorStr.remove(0, 1);
    }

    // 将十六进制字符串转换为整数，假定是RGB格式的 6 位字符 (如 "FF80FF")
    bool ok;
    uint colorInt = colorStr.toUInt(&ok, 16);  // 16进制转换

    if (!ok || colorStr.length() != 6) {
        // 如果转换失败或格式不正确，返回默认颜色（比如白色）
        return QColor(Qt::black);
    }

    // 将整数转换为 QColor 对象
    int red = (colorInt >> 16) & 0xFF;
    int green = (colorInt >> 8) & 0xFF;
    int blue = colorInt & 0xFF;

    return QColor(red, green, blue);
}

void ConfigReader::SetCustomBgColor(QColor color) {
    QString hexColor = color.name(QColor::HexRgb).remove('#').toUpper();  // 转换为 FF80FF 格式
    settings->setValue("Config/CustomBgColor", hexColor);
}

QString ConfigReader::getGameType() const {
    return settings->value("Game/gameType").toString();
}

// 读取Roms部分
QString ConfigReader::getProm() const {
    return settings->value("Roms/prom").toString();
}

QString ConfigReader::getArom() const {
    return settings->value("Roms/arom").toString();
}

QString ConfigReader::getBrom() const {
    return settings->value("Roms/brom").toString();
}

QString ConfigReader::getTrom() const {
    return settings->value("Roms/trom").toString();
}

QString ConfigReader::getMrom() const {
    return settings->value("Roms/mrom").toString();
}

QString ConfigReader::getArm() const {
    return settings->value("Roms/arm").toString();
}

QString ConfigReader::getExArm() const {
    return settings->value("Roms/exarm").toString();
}

QString ConfigReader::getTextrom() const {
    return settings->value("Roms/textrom").toString();
}
