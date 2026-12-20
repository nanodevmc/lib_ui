#include "ui/abstract_button.h"
#include "ui/oxdesk/material_paint.h"
#include "ui/painter.h"
#include "ui/oxdesk/material.h"
#include "styles/palette.h"

#include <QtGui/QPainter>

#include <algorithm>

namespace Ui {

void PaintMaterialStateLayer(
		QPainter &p,
		const QRect &rect,
		bool over,
		bool down,
		int radius,
		bool focused) {
	if (!MaterialDesign() || (!over && !down && !focused) || rect.isEmpty()) {
		return;
	}
	auto color = st::windowFg->c;
	color.setAlphaF((down || focused) ? 0.08 : 0.05);
	p.save();
	p.setRenderHint(QPainter::Antialiasing);
	p.setPen(Qt::NoPen);
	p.setBrush(color);
	radius = std::clamp(radius, 0, rect.height() / 2);
	p.drawRoundedRect(rect, radius, radius);
	p.restore();
}


QRectF MaterialMenuItemRect(const QRect &rect, int padding) {
    return QRectF(rect).adjusted(padding / 2., padding / 4.,
        -padding / 2., -padding / 4.);
}

void PaintMaterialMenuBackground(QPainter &p, const QRect &rect,
        int padding, const QColor &background, const QColor &selected,
        double progress) {
    p.fillRect(rect, background);
    if (progress <= 0.) {
        return;
    }
    const auto item = MaterialMenuItemRect(rect, padding);
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setOpacity(p.opacity() * progress);
    p.setPen(Qt::NoPen);
    p.setBrush(selected);
    p.drawRoundedRect(item, item.height() / 2., item.height() / 2.);
    p.restore();
}

void PaintMaterialSettingsBackground(QPainter &p, const QRect &rect,
        double inset, int radius, const QColor &background, bool over,
        bool expressive) {
    if (!expressive && !over) {
        return;
    }
    const auto card = QRectF(rect).adjusted(inset, 0., -inset, 0.);
    const auto r = std::min(card.height() / 2., double(radius));
    p.save();
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    if (expressive) {
        p.setBrush(background);
        p.drawRoundedRect(card, r, r);
    }
    if (over) {
        auto state = st::windowFg->c;
        state.setAlphaF(0.10);
        p.setBrush(state);
        p.drawRoundedRect(card, r, r);
    }
    p.restore();
}

void PaintMaterialRadialTrack(QPainter &p, const QRectF &rect, const QPen &pen) {
    auto track = pen;
    auto color = track.color();
    color.setAlphaF(color.alphaF() * 0.18);
    track.setColor(color);
    p.setPen(track);
    p.drawEllipse(rect);
    p.setPen(pen);
}

void PaintMaterialSidebarBackground(QPainter &p, const QRect &clip,
        const QRect &rect, const QColor &background, const QColor &selection,
        bool active) {
    p.fillRect(clip, background);
    if (!active) {
        return;
    }
    const auto hq = PainterHighQualityEnabler(p);
    const auto pill = QRectF(rect).adjusted(6., 3., -6., -3.);
    auto color = selection;
    color.setAlpha(32);
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    p.drawRoundedRect(pill, 14., 14.);
}

void PaintMaterialTitleBackground(QPainter &p, const QRect &rect, bool active) {
    p.fillRect(rect, st::windowBg);
    auto tone = st::windowBgActive->c;
    tone.setAlpha(active ? 10 : 4);
    p.fillRect(rect, tone);
}

}