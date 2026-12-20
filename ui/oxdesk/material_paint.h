#pragma once

#include <QtCore/QRect>
#include <QtGui/QColor>

class QPainter;

namespace Ui {

QRectF MaterialMenuItemRect(const QRect &rect, int padding);
void PaintMaterialMenuBackground(QPainter &p, const QRect &rect,
    int padding, const QColor &background, const QColor &selected,
    double progress);
void PaintMaterialSettingsBackground(QPainter &p, const QRect &rect,
    double inset, int radius, const QColor &background, bool over,
    bool expressive);

}
