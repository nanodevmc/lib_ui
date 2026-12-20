#pragma once

#include <QtCore/QRect>
#include <QtGui/QColor>
#include <QtGui/QPen>

class QPainter;

namespace Ui {

QRectF MaterialMenuItemRect(const QRect &rect, int padding);
void PaintMaterialMenuBackground(QPainter &p, const QRect &rect,
    int padding, const QColor &background, const QColor &selected,
    double progress);
void PaintMaterialSettingsBackground(QPainter &p, const QRect &rect,
    double inset, int radius, const QColor &background, bool over,
    bool expressive);

void PaintMaterialRadialTrack(QPainter &p, const QRectF &rect, const QPen &pen);
void PaintMaterialSidebarBackground(QPainter &p, const QRect &clip,
    const QRect &rect, const QColor &background, const QColor &selection,
    bool active);
void PaintMaterialTitleBackground(QPainter &p, const QRect &rect, bool active);

}
