#include <string>
#include <unordered_map>
#include <vector>
#include <cstdio>
#include <mutex>
#include "Tools/StructType.h"
#include "CommonHeader.h"
#include <QFile>
#include <QDebug>
#include <QProgressBar>
#include <QDataStream>
#include <QObject>
#include <QMutex>
#include <QMutexLocker>
#include <QDateTime>
#include <QString>
#include <cstring>
#include <array>
#include <cstdint>  // 为 uint8_t

namespace Cache {

class FileCache {
private:
    struct GameHandles {
        std::vector<uint8_t> bromHandle;
        std::vector<uint8_t> aromHandle;
        std::vector<uint8_t> promHandle;
        bool initialized;

        GameHandles() : initialized(false) {}
    };

    GameHandles gameHandles;

    FileCache() {}

public:
    FileCache(const FileCache&) = delete;
    FileCache& operator=(const FileCache&) = delete;

    static FileCache& GetInstance() {
        static FileCache instance;
        return instance;
    }

    // 优化SetGameHandles，使用move语义
    void SetGameHandles(std::vector<uint8_t>&& brom, std::vector<uint8_t>&& arom, std::vector<uint8_t>&& prom) {
        gameHandles.bromHandle = std::move(brom);
        gameHandles.aromHandle = std::move(arom);
        gameHandles.promHandle = std::move(prom);
        gameHandles.initialized = true;
    }

    // 优化获取句柄方法，返回const引用避免复制
    const std::vector<uint8_t>& GetBromHandle() const {
        return gameHandles.bromHandle;
    }

    const std::vector<uint8_t>& GetAromHandle() const {
        return gameHandles.aromHandle;
    }

    const std::vector<uint8_t>& GetPromHandle() const {
        return gameHandles.promHandle;
    }

    void ClearGameHandles() {
        std::vector<uint8_t>().swap(gameHandles.bromHandle);  // 强制释放内存
        std::vector<uint8_t>().swap(gameHandles.aromHandle);  // 强制释放内存
        std::vector<uint8_t>().swap(gameHandles.promHandle);  // 强制释放内存
        gameHandles.initialized = false;
    }

    std::vector<uint8_t> ReadFile(const QString& filePath) {
        std::vector<uint8_t> data;
        QFile file(filePath);

        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << "Failed to open file:" << filePath << "Error:" << file.errorString();
            return data;
        }

        // Get file size
        const qint64 fileSize = file.size();
        if (fileSize <= 0) {
            return data;
        }

        // Configure chunk size for reading (32MB)
        constexpr qint64 CHUNK_SIZE = 32 * 1024 * 1024;

        try {
            // Pre-allocate the vector to full file size
            data.resize(fileSize);
            qint64 totalRead = 0;

            // Read file in chunks
            while (totalRead < fileSize) {
                qint64 remaining = fileSize - totalRead;
                qint64 toRead = std::min<qint64>(remaining, CHUNK_SIZE);

                qint64 bytesRead = file.read(reinterpret_cast<char*>(data.data() + totalRead), toRead);

                if (bytesRead <= 0) {
                    if (file.error() != QFileDevice::NoError) {
                        qDebug() << "Error reading file:" << file.errorString();
                        data.clear();
                        break;
                    }
                    // End of file reached prematurely
                    data.resize(totalRead);
                    break;
                }

                totalRead += bytesRead;
            }
        } catch (const std::bad_alloc& e) {
            qDebug() << "Memory allocation failed:" << e.what();
            data.clear();
        }

        file.close();
        return data;
    }

    QRgb defaultBackgroundColor;

    BMPImageInfo GetImage(int32_t bromPtr, int32_t width, int32_t height, const GameDisplay& currentGame, uint32_t uiAdrBase, GameType gameType)
    {
        uint32_t uiAdrPicFront = 0;
        uint32_t uiw = 0, uih = 0;
        uint32_t uiwh = 0;
        uint32_t uiAdrPicReal = 0;
        bool b1=0,b2=0;


        std::vector<uint8_t> brom = FileCache::GetInstance().GetBromHandle();
        std::vector<uint8_t> arom = FileCache::GetInstance().GetAromHandle();
        std::vector<uint8_t> prom = FileCache::GetInstance().GetPromHandle();

        uiAdrPicFront = KOVSWAPNOADDR(bromPtr) & 0xFFFFFF;
        uiAdrPicReal = (uiAdrPicFront + uiAdrBase);

        uiAdrPicReal&=0x7fffff;
        if (((KOVSWAPNOADDR(bromPtr) >> 24) & 0x80 ||
             (KOVSWAPNOADDR(bromPtr) >> 16) & 0x80) &&
            uiAdrPicReal < 0x0800000)
        {
            //uiAdrPicReal += 0x0800000;
            b1=1;
        }

        uiwh = width << 8 | height << 0;
        if(uiwh&0x8000)
        {
            b2=1;
        }
        uiw = (uiwh & 0x7e00) >> 9;
        uiw *= 16;
        uih = uiwh & 0x1ff;
        //qDebug("b1=%u,b2=%u",b1,b2);


        if(KOV1==gameType||KOV2==gameType)
        {
            if(1==b1&&0==b2)
            {
                uiAdrPicReal+=0x800000*1;
            }
            else if(0==b1&&1==b2)
            {
                uiAdrPicReal+=0x800000*2;
            }
            else if(1==b1&&1==b2)
            {
                uiAdrPicReal+=0x800000*3;
            }
        }
        // 地址修正
        if (((uiAdrPicReal >> 16) & 0xff) == 0x7F) {
            if ((brom[((uiAdrPicReal & 0xffff) << 3) + 0x1000000] == 0xEF) && (brom[((uiAdrPicReal & 0xffff) << 3) + 0x1000001] == 0xBE) && (brom[((uiAdrPicReal & 0xffff) << 3) + 0x1000002] == 0xAD) && (brom[((uiAdrPicReal & 0xffff) << 3) + 0x1000003] == 0xDE))
            {
                int oboff = uiAdrPicReal;
                uiAdrPicReal = (brom[((oboff & 0xffff) << 3) + 0x1000004] << 0) | (brom[((oboff & 0xffff) << 3) + 0x1000005] << 8) | (brom[((oboff & 0xffff) << 3) + 0x1000006] << 16) | (brom[((oboff & 0xffff) << 3) + 0x1000007] << 24);
            }
        }

        uiAdrPicReal *= 2;

        uint32_t wide = uiw, boffset = uiAdrPicReal, high = uih;
        uint32_t aoffset = 0;
        uint16_t msk;
        uint32_t gfx3data = 0;
        uint32_t gfx3datapos = 0;

        if ((boffset >> 1) > brom.size()) {
            return BMPImageInfo();
        }

        wide /= 16;
        aoffset = (brom[boffset + 3] << 24) | (brom[boffset + 2] << 16) | (brom[boffset + 1] << 8) | brom[boffset];
        aoffset >>= 1;
        boffset += 4;

        if (aoffset > arom.size()) {
            return BMPImageInfo();
        }

        // 在函数开始时就创建QImage
        QImage image(uiw, uih, QImage::Format_Indexed8);
        uchar* bits = image.bits();
        const int bytesPerLine = image.bytesPerLine();

        // 在解码过程中直接写入QImage
        for (uint32_t ycnt = 0; ycnt < high; ycnt++) {
            uchar* line = bits + ycnt * bytesPerLine;
            for (uint32_t xcnt = 0; xcnt < wide; xcnt++) {
                msk = ((brom[boffset + 1] << 8) | brom[boffset]);
                for (uint32_t x = 0; x < 16; x++) {
                    if (!(msk & 0x0001)) {
                        if (gfx3datapos == 0) {
                            gfx3data = arom[aoffset] | (arom[aoffset + 1] << 8);
                            aoffset += 2;
                        }
                        line[xcnt * 16 + x] = gfx3data & 0x1f;
                        if (gfx3datapos == 2)
                            gfx3datapos = 0;
                        else {
                            gfx3datapos++;
                            gfx3data >>= 5;
                        }
                    } else {
                        line[xcnt * 16 + x] = 0xFF;
                    }
                    msk >>= 1;
                }
                boffset += 2;
            }
        }

        // 处理图像翻转
        uint8_t direct = ((KOVSWAPNOADDR(bromPtr) >> 24) & 0xFF);
        switch (direct) {
        case 0x20:
            image = image.mirrored(true, false);  // 水平翻转
            break;
        case 0x40:
            image = image.mirrored(false, true);  // 垂直翻转
            break;
        case 0x60:
            image = image.mirrored(true, true);   // 同时水平和垂直翻转
            break;
        }

        // 返回结果
        BMPImageInfo picarrinfo;
        picarrinfo.hg_ImageInfo = image;
        picarrinfo.nLen_ImageInfo = uiw * uih;
        picarrinfo.width = uiw;
        picarrinfo.height = uih;
        picarrinfo.direct = direct;

        return picarrinfo;
    }

    // 优化的调色板查找函数
    inline uint8_t findPaletteIndex(const uint8_t rgb[3], const std::array<std::array<uint8_t, 3>, 64>& pal_new)
    {
        for (uint8_t i = 0; i < 64; i++)
        {
            if (pal_new[i][0] == rgb[0] && pal_new[i][1] == rgb[1] && pal_new[i][2] == rgb[2])
                return i;
        }
        return 0x0;
    }

    BMPImageInfo GetPGM2Image(const GameDisplay& currentGame, const PGM2_Image_List& imageInfo, uint32_t bm_base, uint32_t cg_base, const std::vector<uint16_t>& pal) {
        const auto& bromHandle = FileCache::GetInstance().GetBromHandle();
        const auto& aromHandle = FileCache::GetInstance().GetAromHandle();
        const auto& promHandle = FileCache::GetInstance().GetPromHandle();

        std::array<std::array<uint8_t, 3>, 64> pal_new;
        QVector<QColor> rgbPal = PalHexToQColor(pal);
        for (int i = 0; i < 64; i++) {
            const QColor& rgb = rgbPal[i];
            pal_new[i] = {
                static_cast<uint8_t>(rgb.red() & 0xff),
                static_cast<uint8_t>(rgb.blue() & 0xff),
                static_cast<uint8_t>(rgb.green() & 0xff)
            };
        }

        const uint32_t width = (currentGame.gameType == PGM2 || currentGame.gameType == PGM2_TYPE2)
                                   ? ((imageInfo.pic_wh << 0x16) >> 0x1a) << 5
                                   : ((imageInfo.pic_wh << 0x17) >> 0x1a) << 5;
        const uint32_t height = (currentGame.gameType == PGM2 || currentGame.gameType == PGM2_TYPE2)
                                    ? (imageInfo.pic_wh << 0xd) >> 0x17
                                    : (imageInfo.pic_wh << 0xe) >> 0x17;

        const uint8_t* bm_data = reinterpret_cast<const uint8_t*>(
            bromHandle.data() + (imageInfo.bm_start + bm_base) * 2);

        const uint32_t cg_adj = ((cg_base + imageInfo.cg_start) & 0x1) ? 1 : 0;
        const uint32_t adjusted_cg_start = imageInfo.cg_start - (cg_adj ? 1 : 0);
        const uint32_t paletteDataLength = (((imageInfo.cg_end - imageInfo.cg_start) + 1) / 2) * 2;

        // 存储调色板索引的数组
        std::vector<uint8_t> paletteIndices(paletteDataLength);
        {
            const uint16_t* cgData = reinterpret_cast<const uint16_t*>(
                aromHandle.data() + (adjusted_cg_start + cg_base));

            for (uint32_t j = 0; j < paletteDataLength / 2; j++) {
                uint16_t colorData = cgData[j];
                // 保持原始的位运算逻辑
                colorData = (((colorData >> 0) & 7) << 0) | (((colorData >> 8) & 7) << 3) | (((colorData >> 3) & 7) << 8) | (((colorData >> 11) & 7) << 11);
                paletteIndices[2 * j + 0] = colorData % 0x100;
                paletteIndices[2 * j + 1] = colorData / 0x100;
            }
        }

        QImage image(width, height, QImage::Format_Indexed8);
        uint8_t* buffer = image.bits();

        QVector<QRgb> colorTable(64);
        for (int i = 0; i < 64; ++i) {
            colorTable[i] = qRgb(pal_new[i][0], pal_new[i][1], pal_new[i][2]);
        }
        image.setColorTable(colorTable);

        const uint32_t total_pixels = width * height;
        uint32_t colorIndex = cg_adj;
        std::array<uint8_t, 3> rgb;

        for (uint32_t pos = 0; pos < total_pixels; ++pos) {
            if ((bm_data[pos / 8] & (1 << (pos % 8))) != 0 && colorIndex < paletteDataLength) {
                const int palIndex = paletteIndices[colorIndex++];
                rgb[0] = pal_new[palIndex][0];
                rgb[1] = pal_new[palIndex][1];
                rgb[2] = pal_new[palIndex][2];
                buffer[pos] = findPaletteIndex(rgb.data(), pal_new);
            } else {
                buffer[pos] = 0x00;
            }
        }

        const uint32_t flag = imageInfo.pic_wh & 3;
        if (flag) {
            const bool flipH = flag & 1;
            const bool flipV = flag & 2;
            if (flipH || flipV) {
                image = image.mirrored(flipH, flipV);
            }
        }

        return BMPImageInfo{
            std::move(image),
            total_pixels,
            width,
            height,
            flag
        };
    }

    struct JoinRom_Structure joinImageToRoms(GameDisplay game, INT32 type, QString& suffix, QString& promAddress, QString& bromAddress, QString& aromAddress, QString& baseAddress, INT32 imageCount, QString& imagePath, INT progress, QString exteraIndexPath, QProgressBar* k_processbar = nullptr)
        {
            QString sPicInfo;
            UINT nAddB = 0, nAddA = 0;


            int pLengh = 0, bLengh = 0, aLengh = 0;
            FILE* fpp = fopen(game.promPath.toLocal8Bit().constData(), "rb");
            if (0 == fpp)
            {
                qWarning("无法打开PROM文件!");
                return {};
            }
            fseek(fpp, 0, 2);
            pLengh = ftell(fpp);

            QByteArray promArray(pLengh, 0);
            if (promArray.size() == 0)
            {
                qWarning("无法打开PROM文件!");
                return {};
            }

            rewind(fpp);
            fread(promArray.data(), 1, pLengh, fpp);
            fclose(fpp);

            FILE* fpb = fopen(game.bromPath.toLocal8Bit().constData(), "rb");
            if (0 == fpb)
            {
                qWarning("无法打开BROM文件!");
                return {};
            }
            fseek(fpb, 0, 2);
            bLengh = ftell(fpb);
            QByteArray bromArray(bLengh, 0);
            if (bromArray.size() == NULL)
            {
                qWarning("无法打开BROM文件!");
                return {};
            }

            rewind(fpb);
            fread(bromArray.data(), 1, bLengh, fpb);
            fclose(fpb);

            FILE* fpa = fopen(game.aromPath.toLocal8Bit().constData(), "rb");
            if (0 == fpa)
            {
                qWarning("无法打开AROM文件!");
                return {};
            }
            fseek(fpa, 0, 2);
            aLengh = ftell(fpa);
            QByteArray aromArray(aLengh, 0);
            if (aromArray.size() == NULL)
            {
                qWarning("无法打开AROM文件!");
                return {};
            }
            rewind(fpa);
            fread(aromArray.data(), 1, aLengh, fpa);
            fclose(fpa);

            UINT uiAdrWantedB0 = 0;
            UINT uiAdrWantedB8 = 0;
            QString mm2 = "";
            if (type == 3)//额外的索引加图
            {
                FILE* fp_b = fopen(exteraIndexPath.toLocal8Bit().constData(), "rb");
                rewind(fp_b);
                fseek(fp_b, 0, 0);
                UINT8* pucB = new UINT8[0x500000];
                fread(pucB, 1, 0x500000, fp_b);
                fclose(fp_b);

                bool bFlag = 1;
                for (int iii = 0; iii < 0x500000; iii += 8)
                {
                    UINT uiNum = imageCount * 8;
                    bFlag = 1;
                    for (int jjj = 0; jjj < uiNum; jjj++)
                    {
                        if (((iii + jjj) < 0x500000))
                        {
                            if ((0 != pucB[iii + jjj]))
                            {
                                bFlag = 0;
                                break;
                            }
                        }
                    }
                    if (1 == bFlag) {
                        uiAdrWantedB0 = iii;
                        uiAdrWantedB8 = uiAdrWantedB0 / 8;
                        break;
                    }
                }
            }
            UCHAR ucPalette[768];
            UINT16 usPalette[32];

            FILE* fp = fopen(imagePath.toLocal8Bit().constData(), "rb");
            if (NULL == fp)
            {
                return {};
            }
            fseek(fp, 0, 2);
            int nLen = ftell(fp);
            QByteArray hg(nLen, 0);
            UCHAR* puc = (UCHAR*)hg.data();
            if (0 == puc)
            {
                Utils::showMessageBox("错误", "无法申请读取图片文件的内存0");
                return {};
            }
            rewind(fp);
            fread(puc, 1, nLen, fp);
            fclose(fp);

            UINT nnLen = 0x400; UCHAR uc[0x100][3];

            int mk = 0;
            for (mk = 0; mk < 0x100; mk++)
            {
                int yy = 0;
                for (yy = 0; yy < 3; yy++)
                {
                    uc[mk][yy] = puc[4 * mk + (2 - yy) + 0x36];
                }
            }

            for (int i = 0; i < 0x100; i++)
            {
                int j = 0; for (j = 0; j < 3; j++)
                {
                    ucPalette[3 * i + j] = uc[i][j];
                }
            }
            //色盘数据解码
            for (UINT i = 0; i < 32; i++)
            {
                UINT16 u, u1, u2, u3;
                UINT8 uc1, uc2, uc3;

                uc1 = ucPalette[3 * i + 0];
                uc2 = ucPalette[3 * i + 1];
                uc3 = ucPalette[3 * i + 2];
                u1 = (UINT16)uc1 >> 3; u1 &= 0x1f;
                u2 = (UINT16)uc2 >> 3; u2 &= 0x1f;
                u3 = (UINT16)uc3 >> 3; u3 &= 0x1f;
                u = (u1 << 10) + (u2 << 5) + u3;
                if (0 != u)
                {
                    u |= 0x8000;
                }
                usPalette[i] = u;
            }

            UINT count = 0;
            for (count = 0; count < imageCount; count++)
            {
                QString subPath2 = imagePath.left(imagePath.lastIndexOf('/')),subPath;
                if (!suffix.isEmpty()) {
                    subPath = QString("%1/%2%3%4.bmp").arg(subPath2).arg(count, 3, 10, QChar('0')).arg(suffix);
                } else {
                    subPath = QString("%1/%2.bmp").arg(subPath2).arg(count, 3, 10, QChar('0')); // 计数，宽度为3，填充字符为'0'
                }
                //qDebug()<<subPath;
                FILE* fp = fopen(subPath.toLocal8Bit().constData(), "rb");
                if (NULL == fp)
                {
                    QString b;
                    b = QString("文件%1不存在!\r\n是否继续?").arg(subPath);
                    QMessageBox::StandardButton nResponse = Utils::showQuestionMessageBox("警告", b);

                    if (nResponse == QMessageBox::Ok) {
                        continue;
                    } else {
                        // 用户点击了“取消”按钮或关闭了消息框
                        return {};
                    }
                }
                fseek(fp, 0, 2);
                int nLen = ftell(fp);

                QByteArray hg6(nLen, 0);
                UCHAR* puc = (UCHAR*)hg6.data();
                if (0 == puc)
                {
                    Utils::showMessageBox("错误", "无法申请读取当前BMP图片的内存 ");
                    continue;
                }
                rewind(fp);
                fread(puc, 1, nLen, fp);
                fclose(fp);

                UINT imageWidth = *(UINT*)(puc + 0x12);
                UINT imageHeight = *(UINT*)(puc + 0x16);

                imageWidth = *((UINT*)(&puc[0x12]));
                imageWidth = imageWidth / 8;
                imageHeight = *((UINT*)(&puc[0x16]));
                QByteArray tempHandle((imageWidth << 3) * imageHeight, 0);
                UCHAR* pucPicData = (UCHAR*)tempHandle.data();
                memcpy(pucPicData, puc + (UINT)(*((UINT*)(&puc[10]))), (imageWidth << 3) * imageHeight);
                if (0 == pucPicData)
                {
                    Utils::showMessageBox("错误", "无法申请读取当前BMP图片的内存 ");
                    continue;
                }


                UINT uiAW = StringToUintx(aromAddress);
                UINT uiBW = StringToUintx(bromAddress);
                UINT32 uiAddrCurrentWriteB=((UINT32)uiBW + nAddB);
                //qDebug()<<uiAddrCurrentWriteB;

                QString pInfo,pInfoOld;
                pInfo = QString("%1%2").arg(imageHeight & 0xff,2,16,QChar('0')).arg(imageWidth & 0xff,2,16,QChar('0'));
                if (imageHeight >= 0x100)
                {
                    pInfo = QString("%1").arg(StringToUintx("0x" + pInfo) + 1,4,16,QChar('0'));
                }

                if(type==2)
                {
                    if(uiAddrCurrentWriteB>=0x2000000&&uiAddrCurrentWriteB<0x4000000)
                    {
                        //宽高
                        pInfo=QString("%1").arg(StringToUintx("0x" + pInfo)|0x0080 ,4,16,QChar('0'));
                    }
                }
                pInfoOld=pInfo;
                if (game.gameType == KOV1)
                {
                    QString finnalInfo = pInfo + "00000000";
                    int length = finnalInfo.length() / 2;
                    std::vector<UINT8> tempBuffer(length);
                    for (int nk = 0; nk < length; nk++)
                    {
                        tempBuffer[nk] = (UINT8)StringToUintx("0x" + finnalInfo.mid(2 * nk, 2));
                    }
                    memcpy(promArray.data() + StringToUintx(promAddress) + 10 * count + 4, tempBuffer.data(), finnalInfo.length() / 2);
                }
                else
                {
                    QString finnalInfo = pInfo + "0000";
                    int length = finnalInfo.length() / 2;
                    std::vector<UINT8> tempBuffer(length);
                    for (int nk = 0; nk < finnalInfo.length() / 2; nk++)
                    {
                        tempBuffer[nk] = (UINT8)StringToUintx("0x" + finnalInfo.mid(2 * nk, 2));
                    }
                    memcpy(promArray.data() + StringToUintx(promAddress) + 8 * count + 4, tempBuffer.data(), finnalInfo.length() / 2);
                }

                QByteArray colorHandle((imageWidth << 3) * imageHeight, 0);
                UCHAR* pucColor = (UCHAR*)colorHandle.data();
                if (0 == pucColor)
                {
                    continue;
                }

                UINT uiNum = 0, uiSubNum = 0, uCurrentH = imageHeight, uiDecode = 0;
                UINT uiAddr = reinterpret_cast<uintptr_t>(puc);
                memcpy(pucPicData, puc + (UINT)(*(UINT*)(puc + 10)), (imageWidth << 3) * imageHeight);
                UINT uiMyCount1 = 0;
                UINT mmk = 0;
                for (UINT i = 1; i <= imageHeight; i++)
                {
                    for (UINT j = 0; j < (imageWidth << 3); j++)
                    {
                        pucColor[(imageHeight - i) * (imageWidth << 3) + j] = pucPicData[mmk++];
                    }
                }
                UINT32 afile = 0, bfile = 0;
                ConvertSpriteToMask(pucColor, (BYTE *)bromArray.data() + uiBW + nAddB + 4, (imageWidth << 3), imageHeight, bfile);
                ConvertSpriteToBuffer(pucColor, (unsigned short*)(aromArray.data() + uiAW + nAddA), (imageWidth << 3), imageHeight, afile);

                QString aAddress;
                UINT32 value = (uiAW + nAddA) * 2; // 确保整数类型足够大以避免溢出
                aAddress = QString("%1").arg(value, 8, 16, QChar('0')).toUpper(); // 格式化为8位十六进制，并转换为大写
                aAddress = aAddress.right(2) + aAddress.mid(4, 2) + aAddress.mid(2, 2) + aAddress.left(2);
                std::vector<UINT8> tempBuffer(aAddress.length() / 2);
                for (int nk = 0; nk < aAddress.length() / 2; nk++)
                {
                    tempBuffer[nk] = (UINT8)StringToUintx("0x" + aAddress.mid(2 * nk, 2));
                }
                memcpy(bromArray.data() + uiBW + nAddB, tempBuffer.data(), aAddress.length() / 2);

                nAddA += afile;

                QString bAddress;
                UINT32 uitemp = 0;
                UINT32 bvalue = 2 * (uiAW + nAddA + 2 * uitemp - 2) + 1; // 确保整数类型足够大以避免溢出
                bAddress = QString("%1").arg(bvalue, 8, 16, QChar('0')).toUpper(); // 格式化为8位十六进制，并转换为大写

                bAddress = bAddress.mid(2, 2) + bAddress.left(2) + bAddress.right(2) + bAddress.mid(4, 2);
                std::vector<UINT8> tempBBuffer(bAddress.length() / 2);
                for (int nk = 0; nk < bAddress.length() / 2; nk++)
                {
                    tempBBuffer[nk] = (UINT8)StringToUintx("0x" + bAddress.mid(2 * nk, 2));
                }
                //末尾
                memcpy(bromArray.data() + uiBW + nAddB + 4 + imageHeight * imageWidth, tempBBuffer.data(), bAddress.length() / 2);

                QString sAddr2_PicBase = "0x" + baseAddress;
                UINT uid0 = uiBW / 2;
                UINT uid = uiBW + nAddB; uid /= 2;
                if (type != 1 && type != 2)
                {
                    uid -= StringToUintx("0x" + baseAddress);//lOffset
                }
                //qDebug("%d\n", uid);
                UINT16 us1, us2;
                us1 = ((uid / 0x10000) & 0xff); us2 = uid % 0x10000;
                //us1=((us1&0xff)<<8)|((us1/0x100)&0xff);
                //us2=((us2&0xff)<<8)|((us2/0x100)&0xff);
                QString mm, mmtemp, mm2temp, mm2temp2, mm2temp3;
                mm = QString("%1%2").arg(us1, 4, 16, QChar('0')).arg(us2, 4, 16, QChar('0'));
                //qDebug("%s\n", mm.toLocal8Bit().constData());


                if (type == 2)
                {
                    QString prioString;
                    UINT prio = StringToUintx("0x" + mm.mid(2, 2));
                    if ((prio & 0x80) != 0) {
                        prio ^= 0x80;
                        prioString = QString("%1").arg(prio, 2, 16, QChar('0'));
                    }
                    else
                    {
                        prioString = mm.mid(2, 2);
                    }



                    ////qdebug("mm0==%s\n", mm.toLocal8Bit().constData());
                    if( uiAddrCurrentWriteB<0x1000000 )
                    {
                        mm = prioString + "00" + mm.right(2) + mm.mid(4, 2)+pInfoOld;
                        //qdebug("mm1==%s\n", mm.toLocal8Bit().constData());
                    }
                    else if( uiAddrCurrentWriteB>=0x1000000&&uiAddrCurrentWriteB<0x2000000 )
                    {
                        mm = prioString + "80" + mm.right(2) + mm.mid(4, 2)+pInfoOld;
                        //qdebug("mm2==%s\n", mm.toLocal8Bit().constData());
                    }
                    else if( uiAddrCurrentWriteB>=0x2000000&&uiAddrCurrentWriteB<0x3000000 )
                    {
                        mm = prioString + "00" + mm.right(2) + mm.mid(4, 2)+pInfoOld;
                        //qdebug("mm3==%s\n", mm.toLocal8Bit().constData());
                    }
                    else if( uiAddrCurrentWriteB>=0x3000000&&uiAddrCurrentWriteB<0x4000000 )
                    {
                        mm = prioString + "80" + mm.right(2) + mm.mid(4, 2)+pInfoOld;
                        //qdebug("mm4==%s\n", mm.toLocal8Bit().constData());
                    }
                    //mm=mm.mid(2,2)+mm.mid(0,2)+mm.mid(6,2)+mm.mid(4,2)+mm.mid(8);
                    //qdebug("mm5==%s\n", mm.toLocal8Bit().constData());
                }
                else if (type == 3)
                {

                    mm2temp = QString("%1").arg(uid, 8, 16, QChar('0'));
                    mm2temp3 = mm2temp.mid(2 * 3, 2) + mm2temp.mid(2 * 2, 2) + mm2temp.mid(2 * 1, 2) + mm2temp.mid(2 * 0, 2);
                    mm2temp2 = "bfdeaeed" + mm2temp3;
                    mm2 += mm2temp2;
                    if (count == 0) //只查找第一张图片的索引
                    {
                        FILE* fp_b = fopen(game.bromPath.toLocal8Bit().constData(), "rb");
                        rewind(fp_b);
                        fseek(fp_b, 0x2000000, 0);
                        UCHAR* pucB = new UCHAR[0x500000];
                        fread(pucB, 1, 0x500000, fp_b);
                        fclose(fp_b);

                        QString firstIndex;
                        for (int iii = 0; iii < 0x500000; iii += 8)
                        {
                            firstIndex = QString("%1%2%3%4%5%6%7%8")
                            .arg(pucB[iii + 0], 2, 16, QChar('0'))
                            .arg(pucB[iii + 1], 2, 16, QChar('0'))
                            .arg(pucB[iii + 2], 2, 16, QChar('0'))
                            .arg(pucB[iii + 3], 2, 16, QChar('0'))
                            .arg(pucB[iii + 4], 2, 16, QChar('0'))
                            .arg(pucB[iii + 5], 2, 16, QChar('0'))
                            .arg(pucB[iii + 6], 2, 16, QChar('0'))
                            .arg(pucB[iii + 7], 2, 16, QChar('0'));
                            if (firstIndex.toUpper() == mm2.toUpper())
                            {
                                uiAdrWantedB0 = iii;
                                uiAdrWantedB8 = uiAdrWantedB0 / 8;
                                break;
                            }
                        }
                    }
                    mmtemp = QString("%1").arg(uiAdrWantedB8++, 4, 16, QChar('0'));
                    mm = "007f" + mmtemp;
                    QString ssold = mm;
                    mm = QString("%1").arg((StringToUintx("0x" + ssold) - StringToUintx(baseAddress)), 8, 16, QChar('0'));
                    mm = mm.mid(2 * 1, 2) + "00" + mm.mid(2 * 3, 2) + mm.mid(2 * 2, 2);

                }
                else
                {
                    mm = mm.mid(2, 2) + "00" + mm.right(2) + mm.mid(4, 2);
                }
                pInfo = mm;
                INT32 size = (game.gameType == KOV1) ? 10 : 8;
                int length = pInfo.length() / 2;
                std::vector<UINT8> tempPBuffer(length);
                for (int nk = 0; nk < pInfo.length() / 2; nk++)
                {
                    tempPBuffer[nk] = (UINT8)StringToUintx("0x" + pInfo.mid(2 * nk, 2));
                }
                memcpy(promArray.data() + StringToUintx(promAddress) + size * count, tempPBuffer.data(), pInfo.length() / 2);

                nAddB += imageHeight * imageWidth  + 8;
                progress = static_cast<int>((count + 1) * 100.0 / imageCount);
                if (k_processbar) {
                    k_processbar->setValue(progress);
                }
            }
            if (type == 3)
            {
                UINT32 writeAddress = uiAdrWantedB0;
                QString countInfo = mm2;
                int length = countInfo.length() / 2;
                std::vector<UINT8> tempBuffer(length);

                for (int nk = 0; nk < length; nk++)
                {
                    tempBuffer[nk] = (UINT8)StringToUintx("0x" + countInfo.mid(2 * nk, 2));
                }


                // 确保目标数组有足够空间
                if (0x2000000 + writeAddress + length <= (UINT32)bLengh)
                {
                    memcpy(bromArray.data() + 0x2000000 + writeAddress, tempBuffer.data(), length);
                }
                else
                {
                    Utils::showMessageBox("错误", "目标数组空间不足，无法完成复制操作！ ");
                    return {};
                }

            }

            QString sPicNumHex;
            sPicNumHex = QString("%1").arg(imageCount, 4, 16, QChar('0'));
            sPicNumHex = sPicNumHex.right(2) + sPicNumHex.left(2);

            INT32 size = (game.gameType == KOV1) ? 10 : 8;
            QString Stemp = sPicNumHex;
            std::vector<UINT8> tempBuffer1(Stemp.length() / 2);
            for (int nk = 0; nk < Stemp.length() / 2; nk++)
            {
                tempBuffer1[nk] = (UINT8)StringToUintx("0x" + Stemp.mid(2 * nk, 2));
            }
            memcpy(promArray.data() + StringToUintx(promAddress) + size * imageCount + 8, tempBuffer1.data(), Stemp.length() / 2);

            //8888888888888888888888
            QString s104;
            s104 = QString("%1").arg(StringToUintx(promAddress), 6, 16, QChar('0')).toUpper();
            s104 = ConvertQString_DzToZz2(s104);
            Stemp = s104;
            std::vector<UINT8> tempBuffer2(Stemp.length() / 2);
            for (int nk = 0; nk < Stemp.length() / 2; nk++)
            {
                tempBuffer2[nk] = (UINT8)StringToUintx("0x" + Stemp.mid(2 * nk, 2));
            }
            memcpy(promArray.data() + StringToUintx(promAddress) + size * imageCount + 4, tempBuffer2.data(), Stemp.length() / 2);

            UINT uiAddrWrited;
            uiAddrWrited = StringToUintx(promAddress) + imageCount * size + 10;

            QString  s105, s106;
            s105 = QString("%1").arg(uiAddrWrited, 6, 16, QChar('0')).toUpper();
            s106 = ConvertQString_DzToZz2(s105);
            memcpy(promArray.data() + uiAddrWrited, (UINT16*)usPalette, 2 * 32);

            Stemp = s106;

            std::vector<UINT8> tempBuffer3(Stemp.length() / 2);
            for (int nk = 0; nk < Stemp.length() / 2; nk++)
            {
                tempBuffer3[nk] = (UINT8)StringToUintx("0x" + Stemp.mid(2 * nk, 2));
            }
            memcpy(promArray.data() + StringToUintx(promAddress) + size * imageCount, tempBuffer3.data(), Stemp.length() / 2);

            //8888888888888888888888888

            sPicInfo =QString("%1").arg(StringToUintx(promAddress) + imageCount * size, 6, 16, QChar('0')).toUpper();
            //Utils::showMessageBox("成功", "图片信息地址为: "+sPicInfo);


            FILE* writeP = fopen(game.promPath.toLocal8Bit().constData(), "wb");
            if (NULL == writeP)
            {
                Utils::showMessageBox("错误", "无法写入PROM文件! ");
                return {};
            }
            rewind(writeP);
            fwrite(promArray, 1, pLengh, writeP);
            fclose(writeP);

            FILE* writeB = fopen(game.bromPath.toLocal8Bit().constData(), "wb");
            if (NULL == writeB)
            {
                Utils::showMessageBox("错误", "无法写入BROM文件!");
                return {};
            }
            rewind(writeB);
            fwrite(bromArray, 1, bLengh, writeB);
            fclose(writeB);

            FILE* writeA = fopen(game.aromPath.toLocal8Bit().constData(), "wb");
            if (NULL == writeA)
            {
                Utils::showMessageBox("错误", "无法写入AROM文件!");
                return {};
            }
            rewind(writeA);
            fwrite(aromArray, 1, aLengh, writeA);
            fclose(writeA);
            return { nAddA ,nAddB, sPicInfo };
        }

    struct JoinRom_Structure joinImageToPGM2Roms(GameDisplay game, QString& suffix, QString& m_sSpaceProm, QString& m_sSpaceBrom, QString& m_sSpaceArom, QString& m_sBaseBrom, QString& m_sBaseArom, INT32 imageCount, QString& imagePath, INT progress, QProgressBar* k_processbar = nullptr) {
        UINT nAddB = 0, nAddA = 0;
        //qdebug()<<"p:"<<m_sSpaceProm<<"b:"<<m_sSpaceBrom<<"a:"<<m_sSpaceArom;
        // 检查空白地址是否为奇数
        if (StringToUintab(m_sSpaceProm) & 1)
        {
            Utils::showMessageBox("错误", "PROM空白地址不能为奇数 ");
            return {};
        }
        if (StringToUintab(m_sSpaceBrom) & 1)
        {
            Utils::showMessageBox("错误", "BROM空白地址不能为奇数 ");
            return{};
        }
        if (StringToUintab(m_sSpaceArom) & 1)
        {
            Utils::showMessageBox("错误", "AROM空白地址不能为奇数 ");
            return{};
        }

        QString bmpDirectory = imagePath.left(imagePath.lastIndexOf('/'));

        // 打开并读取PROM文件
        FILE* fpProm = fopen(game.promPath.toLocal8Bit().constData(), "rb");
        if (fpProm == NULL)
        {
            Utils::showMessageBox("错误", "无法打开PROM!");
            return{};
        }
        fseek(fpProm, 0, SEEK_END);
        int promSize = ftell(fpProm);
        rewind(fpProm);
        QByteArray hgProm(promSize, 0);
        UINT8* promData = (UINT8*)hgProm.data();
        fread(promData, 1, promSize, fpProm);
        fclose(fpProm);

        // 打开并读取BROM文件
        FILE* fpBrom = fopen(game.bromPath.toLocal8Bit().constData(), "rb");
        if (fpBrom == NULL)
        {
            Utils::showMessageBox("错误", "无法打开BROM!");
            return{};
        }
        fseek(fpBrom, 0, SEEK_END);
        int bromSize = ftell(fpBrom);
        rewind(fpBrom);

        QByteArray hgBrom(bromSize, 0);
        UINT8* bromData = (UINT8*)hgBrom.data();
        fread(bromData, 1, bromSize, fpBrom);
        fclose(fpBrom);

        // 打开并读取AROM文件
        FILE* fpArom = fopen(game.aromPath.toLocal8Bit().constData(), "rb");
        if (fpArom == NULL)
        {
            Utils::showMessageBox("错误", "无法打开AROM!");
            return{};
        }
        fseek(fpArom, 0, SEEK_END);
        int aromSize = ftell(fpArom);
        rewind(fpArom);

        QByteArray hgArom(aromSize, 0);
        UINT8* aromData = (UINT8*)hgArom.data();
        fread(aromData, 1, aromSize, fpArom);
        fclose(fpArom);

        UINT32 bromOffset = 0, aromOffset = 0, promOffset = 0;
        for (int i = 0; i < imageCount; i++)
        {
            QString subPath = imagePath.left(imagePath.lastIndexOf('/'));
            if (suffix.length()) {
                subPath = QString("%1/%2%3.bmp").arg(subPath).arg(i, 3, 10, QChar('0')).arg(suffix);
            }
            else {
                subPath = QString("%1/%2.bmp").arg(subPath).arg(i, 3, 10, QChar('0')); // 计数，宽度为3，填充字符为'0'
            }
            FILE* fp = fopen(subPath.toLocal8Bit().constData(), "rb");
            if (NULL == fp)
            {
                QString b;
                b = QString("文件%1不存在!\r\n是否继续?").arg(subPath);
                QMessageBox::StandardButton nResponse = Utils::showQuestionMessageBox("警告", b);

                if (nResponse == QMessageBox::Ok) {
                    continue;
                }
                else {
                    // 用户点击了“取消”按钮或关闭了消息框
                    return {};
                }
            }
            fseek(fp, 0, 2);
            int nLen = ftell(fp);
            QByteArray hgBmpCurrent(nLen, 0);
            UCHAR* bmpData = (UCHAR*)hgBmpCurrent.data();
            if (0 == bmpData)
            {
                Utils::showMessageBox("错误", "无法申请读取当前BMP图片的内存 ");
                continue;
            }
            rewind(fp);
            fread(bmpData, 1, nLen, fp);
            fclose(fp);

            UINT32 bmpWidth = *(UINT32*)(bmpData + 0x12);
            UINT32 bmpHeight = *(UINT32*)(bmpData + 0x16);
            UINT32 validPixelCount = 0;
            UINT8* tempBuffer = new UINT8[bmpWidth * bmpHeight];
            memset(tempBuffer, 0, bmpWidth * bmpHeight);

            // 处理BMP图像数据
            for (int y = 0; y < bmpHeight; y++)
            {
                for (int x = 0; x < bmpWidth / 8; x++)
                {
                    UINT8 pixelData = 0x00;
                    for (int bit = 0; bit < 8; bit++)
                    {
                        UINT32 srcPos = (bmpHeight - 1 - y) * bmpWidth + x * 8 + bit;
                        UINT8 pixelValue = bmpData[0x436 + srcPos];
                        if (pixelValue != 0x00)//非背景色
                        {
                            pixelData |= ((1 << bit) );
                            tempBuffer[validPixelCount] = pixelValue;
                            validPixelCount++;
                        }
                    }

                    bromData[StringToUintab(m_sSpaceBrom) + y * bmpWidth / 8 + x + bromOffset] = pixelData;
                    ////qdebug()<<"bad:"<<StringToUintab(m_sSpaceBrom) + y * bmpWidth / 8 + x + bromOffset<<"data:"<<pixelData;
                }
            }

            if (validPixelCount & 1)
            {
                tempBuffer[validPixelCount] = 0;
                validPixelCount++;
            }

            UINT32 halfPixelCount = validPixelCount / 2;
            UINT16* tempBuffer16 = new UINT16[halfPixelCount];
            UINT16* tempBuffer16Transformed = new UINT16[halfPixelCount];
            for (UINT32 j = 0; j < halfPixelCount; j++)
            {
                tempBuffer16[j] = tempBuffer[2 * j + 1] << 8 | tempBuffer[2 * j];
                UINT16 temp = tempBuffer16[j];
                temp = (temp & 0x7) | (((temp >> 8) & 0x7) << 3) | (((temp >> 3) & 0x7) << 8) | (((temp >> 11) & 0x7) << 11);
                tempBuffer16Transformed[j] = temp;
            }

            memcpy(&aromData[StringToUintab(m_sSpaceArom) + aromOffset], tempBuffer16Transformed, 2 * halfPixelCount);
            ////qdebug()<<"aad:"<<StringToUintab(m_sSpaceArom) + aromOffset;

            UINT32 info[5];
            if(PGM2_TYPE1==game.gameType)//kov3
            {
                info[0] = ((bmpHeight & 0x1ff) << 9) | ((bmpWidth >> 2) & 0xfc);
            }
            else//orleg2 kov2nl
            {
                info[0] = ((bmpHeight & 0x0ff) << 10) | ((bmpWidth >> 1) & 0xfe);
            }
            info[1] = StringToUintab(m_sSpaceBrom) + bromOffset;
            info[1] /= 2;
            info[1] -= StringToUintab(m_sBaseBrom);
            info[3] = StringToUintab(m_sSpaceArom) + aromOffset;
            info[3] -= StringToUintab(m_sBaseArom);

            bromOffset += bmpWidth * bmpHeight / 8;
            info[2] = StringToUintab(m_sSpaceBrom) + bromOffset;
            info[2] /= 2;
            info[2] -= 1;
            info[2] -= StringToUintab(m_sBaseBrom);
            aromOffset += 2 * halfPixelCount;
            info[4] = StringToUintab(m_sSpaceArom) + aromOffset;
            info[4] -= StringToUintab(m_sBaseArom);

            promOffset = StringToUintab(m_sSpaceProm) + (i + 1) * 20;
            memcpy(&promData[StringToUintab(m_sSpaceProm) + i * 20], info, 20);

            delete[] tempBuffer;
            delete[] tempBuffer16;
            delete[] tempBuffer16Transformed;
            progress = static_cast<int>((i + 1) * 100.0 / imageCount);
            if (k_processbar) {
                k_processbar->setValue(progress);
            }
        }

        // 写入PROM文件
        FILE* fpPromOut = fopen(game.promPath.toLocal8Bit().constData(), "wb");
        if (fpPromOut != NULL)
        {
            rewind(fpPromOut);
            fwrite(promData, 1, promSize, fpPromOut);
            fclose(fpPromOut);
        }
        else
        {
            Utils::showMessageBox("错误", "无法写入PROM文件!");
            return{};
        }

        // 写入BROM文件
        FILE* fpBromOut = fopen(game.bromPath.toLocal8Bit().constData(), "wb");
        if (fpBromOut != NULL)
        {
            rewind(fpBromOut);
            fwrite(bromData, 1, bromSize, fpBromOut);
            fclose(fpBromOut);
        }
        else
        {
            Utils::showMessageBox("错误", "无法写入BROM文件!");
            return{};
        }

        // 写入AROM文件
        FILE* fpAromOut = fopen(game.aromPath.toLocal8Bit().constData(), "wb");
        if (fpAromOut != NULL)
        {
            rewind(fpAromOut);
            fwrite(aromData, 1, aromSize, fpAromOut);
            fclose(fpAromOut);
        }
        else
        {
            Utils::showMessageBox("错误", "无法写入AROM文件!");
            return{};
        }
        // 计算下一个地址
        UINT32 nextAromAddress = StringToUintab(m_sSpaceArom) + aromOffset;
        UINT32 nextBromAddress = StringToUintab(m_sSpaceBrom) + bromOffset;
        QString nextPromAddress;
        nextPromAddress = QString("%1").arg(promOffset, 8, 16, QChar('0'));
        return { nextAromAddress ,nextBromAddress, nextPromAddress };
    }
};

} // namespace Cache
