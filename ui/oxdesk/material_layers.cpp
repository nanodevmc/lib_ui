#include "ui/layers/layer_widget.h"
#include "styles/style_layers.h"

#include <QtGui/QtEvents>
#include <QtGui/QPainterPath>
#include <QtGui/QRegion>
#include <QtWidgets/QApplication>

#include <algorithm>

namespace Ui {
namespace {

bool RoundedLayerPanels = false;

} // namespace

bool RoundedLayers() {
	return RoundedLayerPanels;
}

void SetRoundedLayers(bool enabled) {
	if (RoundedLayerPanels == enabled) {
		return;
	}
	RoundedLayerPanels = enabled;
	for (const auto widget : QApplication::allWidgets()) {
		if (const auto layer = dynamic_cast<LayerWidget*>(widget)) {
			if (const auto parent = layer->parentWidget()) {
				parent->update(layer->geometry());
			}
			layer->updateRoundedMask();
			layer->update();
			for (const auto child : layer->findChildren<QWidget*>()) {
				child->update();
			}
		}
	}
}


void LayerWidget::updateRoundedMask() {
	const auto parent = parentWidget();
	const auto top = parent && (y() > 0);
	const auto bottom = parent && (y() + height() < parent->height());
	if (!RoundedLayers() || !parent || isWindow() || rect().isEmpty()
		|| (geometry() == parent->rect())) {
		if (_roundedMask) {
			clearMask();
			_roundedMask = false;
		}
		return;
	}
	const auto radius = std::min(
		2 * st::boxRadius,
		std::min(width(), height()) / 2);
	auto path = QPainterPath();
	path.addRoundedRect(QRectF(rect()), radius, radius);
	if (!top) {
		path.addRect(QRectF(0, 0, width(), radius));
	}
	if (!bottom) {
		path.addRect(QRectF(0, height() - radius, width(), radius));
	}
	path.setFillRule(Qt::WindingFill);
	setMask(QRegion(path.toFillPolygon().toPolygon()));
	_roundedMask = true;
}

bool LayerWidget::eventHook(QEvent *event) {
	if (event->type() == QEvent::Resize
		|| event->type() == QEvent::Move
		|| event->type() == QEvent::Show) {
		updateRoundedMask();
	}
	return RpWidget::eventHook(event);
}

}
