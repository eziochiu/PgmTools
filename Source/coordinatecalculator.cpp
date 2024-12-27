#include "coordinatecalculator.h"
#include "ui_coordinatecalculator.h"
#include "pgmtool.h"
#include "FileCache.h"
#include "imagewidget.h"
#include <QEvent>
#include <QFileDialog>

CoordinateCalculator::CoordinateCalculator(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CoordinateCalculator)
    , m_mainWindow(qobject_cast<PGMTool*>(parent))
{
    setWindowFlags(Qt::Window | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint | Qt::WindowCloseButtonHint);
    ui->setupUi(this);
    ui->fatherView->setBorderVisible(true);

    ui->showCenterCheck->setChecked(true);

    ui->k_imageView->setCrossLineVisible(true);
    ui->k_imageView->setShowCenter(true);
    ui->k_imageView->setNeedOffset(true);
    //k_imageView安装事件触发器
    ui->k_imageView->setFocusPolicy(Qt::StrongFocus);
    ui->k_imageView->installEventFilter(this);
    ui->k_imageView->setFocusPolicy(Qt::StrongFocus);
    ui->k_imageView->setAttribute(Qt::WA_Hover);

    OnUpdateView(true);

    QVector<QColor> colors = { QColor(255, 0, 0) };
    ui->CenterColorWidget->setColorButtonCount(1, 1, colors);

    connect(ui->CenterColorWidget, &ColorPickerCtrl::colorSelected, this, &CoordinateCalculator::centerColorWidgetSelected);
}

void CoordinateCalculator::centerColorWidgetSelected(const QColor& color, int index)
{
    ui->CenterColorWidget->updateButtonColor(color, index);
    ui->k_imageView->setCenterColor(color);
}

CoordinateCalculator::~CoordinateCalculator()
{
    delete ui;
}

void CoordinateCalculator::OnUpdateView(bool flush)
{
    if (flush) {
        m_coordinateInfos = m_mainWindow->imageCoordinate;
    }
    m_coordinateInfosCopy = m_mainWindow->imageCoordinate;
    updateView(true);
}

void CoordinateCalculator::updateView(bool flush) {
    if (!flush) return;

    RoleDisplay role = m_mainWindow->getCurrentRoleDisplay();
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    INT32 Base_Index = 0, Arom_Index = 0;

    // 获取索引
    if (m_mainWindow->isObjLooking) {
        std::visit([&](const auto& obj) {
            using ObjType = std::decay_t<decltype(obj)>;
            if constexpr (std::is_same_v<ObjType, PGM1_OBJ>) {
                Base_Index = obj.Base_Index;
            }
            else if constexpr (std::is_same_v<ObjType, PGM2_OBJ>) {
                Base_Index = obj.pBromIndex;
                Arom_Index = obj.pAromIndex;
            }
        }, m_mainWindow->objs);
    } else {
        std::visit([&](const auto& role) {
            using RoleType = std::decay_t<decltype(role)>;
            if constexpr (std::is_same_v<RoleType, KOV1_Role_Struc> || std::is_same_v<RoleType, KOV2_Role_Struc>) {
                Base_Index = role.Base_Index;
            }
            else if constexpr (std::is_same_v<RoleType, PGM2Role> || std::is_same_v<RoleType, KOV2nl_Role_Struc>) {
                Base_Index = role.pBrom;
                Arom_Index = role.pArom;
            }
        }, m_mainWindow->character);
    }

    // 获取图片信息
    m_palArray = m_mainWindow->PalHexArray;
    imageInfo = std::visit([&](const auto& image) -> BMPImageInfo {
        using ImageType = std::decay_t<decltype(image)>;
        if constexpr (std::is_same_v<ImageType, Kov1_ImgList> || std::is_same_v<ImageType, Kov2_ImgList>) {
            return Cache::FileCache::GetInstance().GetImage(image.BromPtr,image.width,image.height,game,KOVSWAPNOADDR(Base_Index),game.gameType);
        }
        else if constexpr (std::is_same_v<ImageType, PGM2_Image_List>) {
            return Cache::FileCache::GetInstance().GetPGM2Image(game, image,Base_Index,Arom_Index,m_palArray);
        }
        return BMPImageInfo{};
    }, m_mainWindow->getCurrentImageList());

    DrawOneImage(imageInfo, m_palArray, ui->k_imageView);
    INT32 current = m_mainWindow->getCurrentSel();
    updateInfo(current);
    showCurrentAddress(current);
}

void CoordinateCalculator::updateImagePostion() {

    int current = m_mainWindow->getCurrentSel();
    if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
        ui->k_imageView->setOffset(UINT16_TO_INT16(coordinateInfo->x), UINT16_TO_INT16(coordinateInfo->y));
    }
    updateInfo(current);
}

void CoordinateCalculator::updateInfo(int current) {
    ui->k_IDLine->setText(QString("%1").arg(current, 3, 10, QChar('0')));

    auto updateCoordinateText = [](const auto& coords, int index, QLineEdit* lineEdit) {
        std::visit([lineEdit](const auto& coord) {
            using CoordType = std::decay_t<decltype(coord)>;
            if constexpr (std::is_same_v<CoordType, KOV1CoordinateInfo>) {
                QString coor = QString("%1,%2").arg(coord.x, 4, 16, QChar('0')).arg(coord.y, 4, 16, QChar('0'));
                lineEdit->setText(coor);
            }
        }, coords[index]);
    };

    if (!m_coordinateInfos.empty()) {
        updateCoordinateText(m_coordinateInfos, current, ui->k_CurrenttLine);
    }

    if (!m_coordinateInfosCopy.empty()) {
        updateCoordinateText(m_coordinateInfosCopy, current, ui->k_DefaultLine);
    }
}

void CoordinateCalculator::showCurrentAddress(int current) {
    UINT32 baseAddr = 0;

    if (m_mainWindow->isObjLooking) {
        std::visit([&](const auto& obj) {
            using ObjType = std::decay_t<decltype(obj)>;
            if constexpr (std::is_same_v<ObjType, PGM1_OBJ>) {
                baseAddr = obj.Origin_Array == 0 ? 0 : KOVSWAP(obj.Origin_Array);
            }
            else if constexpr (std::is_same_v<ObjType, PGM2_OBJ>) {
                baseAddr = obj.Origin_Array == 0 ? 0 : PGM2ADDRESS(obj.Origin_Array);
            }
        }, m_mainWindow->objs);
    } else {
        std::visit([&](const auto& role) {
            using RoleType = std::decay_t<decltype(role)>;
            if constexpr (std::is_same_v<RoleType, KOV1_Role_Struc>) {
                baseAddr = KOVSWAP(role.Origin_Array);
            }
            else if constexpr (std::is_same_v<RoleType, KOV2_Role_Struc>) {
                RoleDisplay roleDisplay = m_mainWindow->getCurrentRoleDisplay();
                baseAddr = roleDisplay.roleOrgin;
            }
            else if constexpr (std::is_same_v<RoleType, PGM2Role>) {
                baseAddr = PGM2ADDRESS(role.pImageAxisTbl);
            }
            else if constexpr (std::is_same_v<RoleType, KOV2nl_Role_Struc>) {
                baseAddr = PGM2ADDRESS(role.Origin_Array);
            }
        }, m_mainWindow->character);
    }

    UINT32 finalAddr = baseAddr + current * (baseAddr == 0 ? 0 : 4);
    ui->k_AddressLine->setText(QString("%1").arg(finalAddr, 0, 16).toUpper());
}

bool CoordinateCalculator::pointInRect(const QPoint& point, const QRect& rect)
{
    return rect.contains(point);
}

bool CoordinateCalculator::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->k_imageView) {
        switch (event->type()) {
        case QEvent::MouseButtonPress: {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_isDragging = true;
                m_lastMousePos = mouseEvent->pos();
                int current = m_mainWindow->getCurrentSel();
                if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
                    m_lastXFix = coordinateInfo->x;
                    m_lastYFix = coordinateInfo->y;
                }
            }
            break;
        }
        case QEvent::MouseMove: {
            if (m_isDragging) {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                int current = m_mainWindow->getCurrentSel();
                if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
                    coordinateInfo->x = m_lastXFix + (m_lastMousePos.x() - mouseEvent->pos().x());
                    coordinateInfo->y = m_lastYFix + (m_lastMousePos.y() - mouseEvent->pos().y());
                    updateImagePostion();
                }
            }
            break;
        }
        case QEvent::MouseButtonRelease: {
            if (event->type() == QEvent::MouseButtonRelease) {
                m_isDragging = false;
            }
            break;
        }
        default:
            break;
        }
    }
    return QDialog::eventFilter(watched, event);
}

void CoordinateCalculator::keyPressEvent(QKeyEvent *event)
{
    int current = m_mainWindow->getCurrentSel();

    if (event->key() == Qt::Key_W || event->key() == Qt::Key_S) {
        if (m_mainWindow) {
            switch (event->key()) {
            case Qt::Key_W:
                m_mainWindow->handleKeyUp();
                break;
            case Qt::Key_S:
                m_mainWindow->handleKeyDown();
                break;
            }
            updateView(true);
            return;
        }
    }

    if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
        switch (event->key()) {
        case Qt::Key_Left:
            coordinateInfo->x += 1;
            break;
        case Qt::Key_Right:
            coordinateInfo->x -= 1;
            break;
        case Qt::Key_Up:
            coordinateInfo->y += 1;
            break;
        case Qt::Key_Down:
            coordinateInfo->y -= 1;
            break;
        default:
            QDialog::keyPressEvent(event);
            return;
        }
        updateImagePostion();
    }
}

void CoordinateCalculator::closeEvent(QCloseEvent *event)
{
    if (QMessageBox::question(this, "确认", "未保存的数据将会丢失,确定要关闭窗口吗？", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        event->accept();
        QDialog::closeEvent(event);
    } else {
        event->ignore();
    }
}

void CoordinateCalculator::DrawOneImage(BMPImageInfo& imageInfo, const std::vector<uint16_t>& palArray, ImageWidget* widget) {
    if (!widget) return;

    // 设置调色板
    QVector<QRgb> colorTable = RGB555ToQRgb(palArray);
    GameDisplay game = m_mainWindow->getCurrentGameDisplay();
    INT colorIndex = 0;
    if (game.gameType == GameType::KOV1 || game.gameType == GameType::KOV2)
        colorIndex = colorTable.size()-1;

    colorTable[colorIndex] = ui->showBackground->checkState() ? qRgba(0, 0, 0, 0) : Cache::FileCache::GetInstance().defaultBackgroundColor;

    int current = m_mainWindow->getCurrentSel();
    if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
        widget->setOffset(UINT16_TO_INT16(coordinateInfo->x), UINT16_TO_INT16(coordinateInfo->y));
    }

    // 设置原始图像的调色板
    QImage image = imageInfo.hg_ImageInfo;
    image.setColorTable(colorTable);

    // 计算目标尺寸
    int targetWidth = imageInfo.width;
    int targetHeight = imageInfo.height;

    qDebug() << "Original size:" << imageInfo.width << "x" << imageInfo.height;
    qDebug() << "Target size:" << targetWidth << "x" << targetHeight;

    // 创建最终的pixmap
    QPixmap finalPixmap = QPixmap::fromImage(image);

    // 更新控件
    widget->setImage(finalPixmap);
}

void CoordinateCalculator::on_recoverBtn_pressed()
{
    INT32 current = m_mainWindow->getCurrentSel();
    if (auto* coordinateInfo = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfos[current])) {
        if (auto* coordinateInfo2 = std::get_if<KOV1CoordinateInfo>(&m_coordinateInfosCopy[current])) {
            coordinateInfo->x = coordinateInfo2->x;
            coordinateInfo->y = coordinateInfo2->y;
            updateImagePostion();
        }
    }
}

void CoordinateCalculator::on_recoverAllBtn_pressed()
{
    m_coordinateInfos = m_coordinateInfosCopy;
    updateImagePostion();
}

void CoordinateCalculator::on_outputBtn_pressed()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("保存文件"), QDir::currentPath() + "/坐标.rom", tr("ROM文件 (*.rom);;所有文件 (*)"));

    if (!filePath.isEmpty()) {
        if (!filePath.endsWith(".rom", Qt::CaseInsensitive)) {
            filePath += ".rom";
        }
        QFileInfo checkFile(filePath);
        if (checkFile.exists()) {
            QMessageBox::StandardButton reply;
            reply = Utils::showQuestionMessageBox(tr("确认覆盖"), tr("文件已存在，是否要覆盖？"), QMessageBox::Yes|QMessageBox::No, this);
            if (reply == QMessageBox::No) {
                return;
            }
        }

        serializeKovCoordinates(m_coordinateInfos, filePath);
    }
}


void CoordinateCalculator::on_showCenterCheck_stateChanged(int state)
{
    ui->k_imageView->setShowCenter(state);
}


void CoordinateCalculator::on_showBackground_stateChanged(int show)
{
    ui->k_imageView->setBorderVisible(show);
    DrawOneImage(imageInfo, m_palArray, ui->k_imageView);
}

