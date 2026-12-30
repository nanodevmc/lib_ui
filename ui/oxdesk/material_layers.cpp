#include "ui/layers/layer_widget.h"
#include "ui/widgets/popup_menu.h"
#include "styles/style_layers.h"

#include <QtGui/QtEvents>
#include <QtGui/QPainterPath>
#include <QtGui/QRegion>
#include <QtWidgets/QApplication>

#include <algorithm>

namespace Ui {
namespace {

bool RoundedLayerPanels = false;
int RoundedLayerPercent = 100;

} // namespace

bool RoundedLayers() {
	return RoundedLayerPanels;
}

void RefreshRoundedLayers();

int RoundedLayerRadius() {
	return (2 * st::boxRadius * RoundedLayerPercent) / 100;
}

void SetRoundedLayerRadius(int percent) {
	percent = std::clamp(percent, 0, 100);
	if (RoundedLayerPercent != percent) {
		RoundedLayerPercent = percent;
		RefreshRoundedLayers();
	}
}

void SetRoundedLayers(bool enabled) {
	if (RoundedLayerPanels != enabled) {
		RoundedLayerPanels = enabled;
		RefreshRoundedLayers();
	}
}

void RefreshRoundedLayers() {
	for (const auto widget : QApplication::allWidgets()) {
		if (const auto popup = dynamic_cast<PopupMenu*>(widget)) {
			popup->updateMenuMask();
			// The show animation keeps a rendered snapshot with its own corner
			// mask. Rebuild it too, otherwise a settings change can leave the
			// popup rectangular until the animation finishes.
			popup->refreshAnimationCache();
		}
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
	if (!RoundedLayers() || !parent || isWindow() || rect().isEmpty()
		|| (geometry() == parent->rect())) {
		if (_roundedMask) {
			clearMask();
			_roundedMask = false;
		}
		return;
	}
	const auto radius = std::min(
		RoundedLayerRadius(),
		std::min(width(), height()) / 2);
	auto path = QPainterPath();
	path.addRoundedRect(QRectF(rect()), radius, radius);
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
