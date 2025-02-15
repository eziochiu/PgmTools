QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG(debug, debug|release) {
    DESTDIR = $$PWD/build/debug
} else:CONFIG(release, debug|release) {
    DESTDIR = $$PWD/build/release
} else:CONFIG(profile, debug|release|profile) {
    DESTDIR = $$PWD/build/profile
}

OBJECTS_DIR = $$DESTDIR/generated/obj
MOC_DIR = $$DESTDIR/generated/moc
RCC_DIR = $$DESTDIR/generated/rcc
UI_DIR = $$DESTDIR/generated/ui

SOURCES += \
    Source/CJudgePicture.cpp \
    Source/chexedit.cpp \
    Source/chextextedit.cpp \
    Source/colorpickerctrl.cpp \
    Source/coordinatecalculator.cpp \
    Source/ctextedit.cpp \
    Source/encrypted_decrypted_rom.cpp \
    Source/imageadd.cpp \
    Source/imagelookup.cpp \
    Source/imagewidget.cpp \
    Source/main.cpp \
    Source/pgmtool.cpp \
    Source/repleaceimage.cpp \
    Tools/configreader.cpp \
    Tools/dragdroplineedit.cpp \
    Source/judgeview.cpp

HEADERS += \
    Source/CJudgePicture.h \
    Source/encrypted_decrypted_rom.h \
    Source/imageadd.h \
    Source/repleaceimage.h \
    SourceCommonHeader.h \
    Source/FileCache.h \
    Source/CommonHeader.h \
    Source/FileCache.h \
    Source/chexedit.h \
    Source/chextextedit.h \
    Source/colorpickerctrl.h \
    Source/coordinatecalculator.h \
    Source/ctextedit.h \
    Source/custombutton.h \
    Source/imagelookup.h \
    Source/imagewidget.h \
    Source/pgmtool.h \
    Tools/DialogManager.h \
    Tools/StructType.h \
    Tools/configreader.h \
    Tools/decrypt_PROM_PGM_1.h \
    Tools/decrypt_PROM_PGM_2.h \
    Tools/dragdroplineedit.h \
    Source/judgeview.h

FORMS += \
    UI/repleaceimage.ui \
    UI/imageadd.ui \
    UI/imageadd.ui \
    UI/encrypted_decrypted_rom.ui \
    UI/coordinatecalculator.ui \
    UI/imagelookup.ui \
    UI/judgeview.ui \
    UI/pgmtool.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

# Windows 图标
win32: RC_ICONS = Image/ic_launcher.ico

# Mac 图标
macx: ICON = Image/ic_launcher.icns
