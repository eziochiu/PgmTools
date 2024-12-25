#ifndef DRAGDROPLINEEDIT_H
#define DRAGDROPLINEEDIT_H

#include <QLineEdit>
#include <QStringList>

class DragDropLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit DragDropLineEdit(QWidget *parent = nullptr);

    // 设置接受的文件后缀
    void setAcceptedSuffixes(const QStringList &suffixes);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

signals:
    void fileDropped(const QString &path);

private:
    bool isAcceptableFile(const QString &filePath);
    QStringList m_acceptedSuffixes;
};

#endif // DRAGDROPLINEEDIT_H
