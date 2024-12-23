// DialogManager.h
#ifndef DIALOGMANAGER_H
#define DIALOGMANAGER_H

#include <QDialog>
#include <QString>
#include <QWidget>

class DialogManager {
public:
    template<typename DialogType>
    static void showDialog(DialogType*& dialog, const QString& title, QWidget* parent = nullptr)
    {
        if (!dialog) {
            dialog = new DialogType(parent);
            dialog->setWindowTitle(title);
            dialog->setAttribute(Qt::WA_DeleteOnClose);
            QObject::connect(dialog, &QDialog::finished, parent, [&dialog]() {
                dialog = nullptr;
            });
        }

        if (dialog->isMinimized()) {
            dialog->showNormal();
        }
        dialog->raise();
        dialog->activateWindow();
        dialog->show();
    }
};

#endif // DIALOGMANAGER_H
