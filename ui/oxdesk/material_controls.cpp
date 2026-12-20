#include "ui/widgets/buttons.h"
#include "ui/style/style_core_direction.h"
#include "ui/widgets/menu/menu_action.h"
#include "ui/widgets/pill_tabs.h"

#include <QtGui/QKeyEvent>

#include <algorithm>

namespace Ui {

void IconButton::setIconPainter(
		Fn<bool(QPainter &, QRect, QColor)> painter) {
	_iconPainter = std::move(painter);
	update();
}

bool PillTabs::eventFilter(QObject *watched, QEvent *event) {
	if (event->type() != QEvent::KeyPress || _buttons.empty()) {
		return RpWidget::eventFilter(watched, event);
	}
	const auto key = static_cast<QKeyEvent*>(event)->key();
	if (key != Qt::Key_Left && key != Qt::Key_Right
		&& key != Qt::Key_Home && key != Qt::Key_End) {
		return RpWidget::eventFilter(watched, event);
	}
	const auto i = std::find(_buttons.begin(), _buttons.end(), watched);
	if (i == _buttons.end()) {
		return RpWidget::eventFilter(watched, event);
	}
	const auto index = int(i - _buttons.begin());
	const auto step = ((key == Qt::Key_Right) != style::RightToLeft()) ? 1 : -1;
	const auto next = (key == Qt::Key_Home) ? 0
		: (key == Qt::Key_End) ? int(_buttons.size()) - 1
		: std::clamp(index + step, 0, int(_buttons.size()) - 1);
	setActiveIndex(next);
	_buttons[next]->setFocus(Qt::TabFocusReason);
	return true;
}

}

namespace Ui::Menu {

void Action::setIconPainter(
		Fn<bool(QPainter &, QRect, QColor)> painter,
		rpl::producer<> changes) {
	_iconPainterLifetime.destroy();
	_iconPainter = std::move(painter);
	if (changes) {
		std::move(changes) | rpl::on_next([=] {
			update();
		}, _iconPainterLifetime);
	}
	update();
}

}
