#pragma once

#include <QtCore/QRect>
#include <QtGui/QColor>
#include <QtGui/QPen>

class QPainter;

namespace Ui {

QRectF MaterialMenuItemRect(const QRect &rect, int padding);
void PaintMaterialMenuBackground(QPainter &p, const QRect &rect,
    int padding, const QColor &selected,
    double progress);
struct MaterialSettingsBackground {
    QRect rect;
    double inset;
    int radius;
    QColor background;
    bool over;
    bool expressive;
};
void PaintMaterialSettingsBackground(
    QPainter &p, const MaterialSettingsBackground &args);

void PaintMaterialRadialTrack(QPainter &p, const QRectF &rect, const QPen &pen);
struct MaterialSidebarBackground {
    QRect clip;
    QRect rect;
    QColor background;
    QColor selection;
    bool active;
};
void PaintMaterialSidebarBackground(
    QPainter &p, const MaterialSidebarBackground &args);
void PaintMaterialTitleBackground(QPainter &p, const QRect &rect, bool active);

}
