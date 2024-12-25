#include "DragDropLineEdit.h"
#include <QDragEnterEvent>
#include <QMimeData>
#include <QFileInfo>
#include <QUrl>

DragDropLineEdit::DragDropLineEdit(QWidget *parent)
    : QLineEdit(parent)
{
    setAcceptDrops(true);
    setPlaceholderText("拖拽文件到这里...");
}

void DragDropLineEdit::setAcceptedSuffixes(const QStringList &suffixes)
{
    m_acceptedSuffixes = suffixes;
}

void DragDropLineEdit::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        const QList<QUrl> urls = event->mimeData()->urls();
        for (const QUrl &url : urls) {
            QString filePath = url.toLocalFile();
            if (isAcceptableFile(filePath)) {
                event->acceptProposedAction();
                return;
            }
        }
    }
    event->ignore();
}

void DragDropLineEdit::dropEvent(QDropEvent *event)
{
    const QMimeData* mimeData = event->mimeData();
    if (mimeData->hasUrls()) {
        QList<QUrl> urlList = mimeData->urls();
        if (!urlList.isEmpty()) {
            QString filePath = urlList.first().toLocalFile();
            if (isAcceptableFile(filePath)) {
                setText(filePath);
                emit fileDropped(filePath);
            }
        }
    }
}

bool DragDropLineEdit::isAcceptableFile(const QString &filePath)
{
    if (m_acceptedSuffixes.isEmpty()) {
        return true;
    }
    QFileInfo fileInfo(filePath);
    QString suffix = fileInfo.suffix().toLower();
    return m_acceptedSuffixes.contains(suffix, Qt::CaseInsensitive);
}
