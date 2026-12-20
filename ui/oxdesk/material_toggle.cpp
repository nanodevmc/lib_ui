#include "ui/widgets/checkbox.h"
#include "ui/painter.h"
#include "ui/style/style_core_direction.h"
#include "ui/style/style_core_scale.h"

#include <algorithm>
#include <cmath>

namespace Ui {

void ToggleView::paintMaterial(QPainter &p, int left, int top, int outerWidth) {
	left += _st->border;
	top += _st->border;

	PainterHighQualityEnabler hq(p);
	const auto motion = currentAnimationValue();
	const auto toggled = std::clamp(motion, 0., 1.);
	const auto diameter = _st->diameter - style::ConvertScale(2);
	const auto shift = -style::ConvertScale(2);
	top += (_st->diameter - diameter) / 2;
	auto fullWidth = diameter + _st->width;
	auto innerDiameter = diameter - 2 * shift;
	auto innerRadius = float64(innerDiameter) / 2.;
	auto toggleLeft = left + anim::interpolate(0, fullWidth - diameter, toggled);
	auto bgRect = style::rtlrect(left + shift, top + shift, fullWidth - 2 * shift, innerDiameter, outerWidth);
	auto fgRect = style::rtlrect(toggleLeft, top, diameter, diameter, outerWidth);
	auto fgBrush = anim::brush(_st->untoggledFg, _st->toggledFg, toggled);

	p.setPen(Qt::NoPen);
	p.setBrush(fgBrush);
	p.drawRoundedRect(bgRect, innerRadius, innerRadius);

	auto fgRectF = QRectF(fgRect);
	{
		const auto padding = (1. - toggled)
			* style::ConvertScaleExact(4.);
		const auto stretch = std::abs(motion - toggled)
			* style::ConvertScaleExact(8.);
		fgRectF = fgRectF.marginsRemoved(QMarginsF(
			(padding - stretch) / 2.,
			padding / 2.,
			(padding - stretch) / 2.,
			padding / 2.));
	}
	auto pen = anim::pen(_st->untoggledFg, _st->toggledFg, toggled);
	pen.setWidth(_st->border);
	p.setPen(pen);
	p.setBrush(anim::brush(_st->untoggledBg, _st->toggledBg, toggled));
	p.drawEllipse(fgRectF);

	if (_locked || _st->xsize > 0) {
		const auto full = float64(_st->diameter);
		const auto scale = fgRectF.width() / full;
		p.save();
		p.setPen(Qt::NoPen);
		p.setBrush(fgBrush);
		p.translate(fgRectF.center());
		p.scale(scale, scale);
		p.translate(-full / 2., -full / 2.);
		if (_locked) {
			const auto color = anim::color(_st->untoggledFg, _st->toggledFg, toggled);
			_st->lockIcon.paint(p, 0, 0, _st->diameter, color);
		} else {
			paintXV(p, 0, 0, _st->diameter, toggled, fgBrush);
		}
		p.restore();
	}
}


}
