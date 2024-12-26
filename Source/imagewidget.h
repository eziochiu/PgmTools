#ifndef IMAGEWIDGET_H
#define IMAGEWIDGET_H

#include <QWidget>
#include <QPixmap>

class ImageWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ImageWidget(QWidget *parent = nullptr);
    QPoint m_offset;
    void setImage(const QPixmap& pixmap);
    void setBorderVisible(bool visible);
    void setCrossLineVisible(bool visible);
    void setBorderColor(const QColor& color);
    void setCrossLineColor(const QColor& color);
    void setBorderWidth(double width);
    void setCrossLineWidth(double width);
    void setOffset(const QPoint& offset) {
        m_offset = offset;
        update();
    }
    void setOffset(int x, int y) {
        m_offset = QPoint(x, y);
        update();
    }

    void setShowCenter(bool show) {
        m_showCenter = show;
        update();
    }

    void setCenterColor(const QColor& color) {
        m_centerColor = color;
        update();
    }

    void setShowCrossLine(bool show) {
        m_showCrossLine = show;
        update();
    }

    void setNeedOffset(bool need) {
        m_needOffset = need;
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override;
    void changeEvent(QEvent *event) override;
    QColor getThemeColor() const;

private:
    QPixmap m_pixmap;
    bool m_showCenter = false;
    QColor m_centerColor = Qt::red;
    bool m_needOffset{false};
    bool m_showBorder{false};
    bool m_showCrossLine{false};
    QColor m_customBorderColor{Qt::black};
    QColor m_customCrossLineColor{Qt::black};
    bool m_useCustomBorderColor{false};
    bool m_useCustomCrossLineColor{false};
    double m_borderWidth{1};
    double m_crossLineWidth{1};
};

#endif // IMAGEWIDGET_H
