// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "ui/abstract_button.h"

#include "ui/ui_utility.h"
#include "ui/integration.h"
#include "ui/widgets/checkbox.h"

#include <QtGui/QtEvents>
#include <QtGui/QPainter>
#include <QtWidgets/QApplication>

#include <algorithm>

#include <rpl/filter.h>
#include <rpl/mappers.h>

namespace Ui {
namespace {

class MaterialStateLayer final : public QWidget {
public:
	explicit MaterialStateLayer(QWidget *parent) : QWidget(parent) {
		setAttribute(Qt::WA_TransparentForMouseEvents);
		setAttribute(Qt::WA_NoSystemBackground);
		setAttribute(Qt::WA_TranslucentBackground);
		setFocusPolicy(Qt::NoFocus);
	}

	void setState(bool active, bool pressed, bool focused) {
		const auto target = active ? ((pressed || focused) ? 0.12 : 0.08) : 0.;
		if (_target == target) {
			return;
		}
		const auto from = _animation.value(_target);
		_target = target;
		if (MaterialMotion() && !anim::Disabled()) {
			_animation.start([=] { update(); }, from, target,
				crl::time(140), anim::easeOutCubic);
			_animation.setFinishedCallback([=] {
				if (!_target) {
					hide();
				}
			});
		} else {
			_animation.stop();
		}
		update();
	}

	[[nodiscard]] bool shouldShow() const {
		return _target > 0. || _animation.animating();
	}

protected:
	void paintEvent(QPaintEvent*) override {
		const auto opacity = MaterialMotion() ? _animation.value(_target) : _target;
		if (opacity <= 0.) {
			return;
		}
		auto p = QPainter(this);
		p.setOpacity(opacity / 0.12);
		PaintMaterialStateLayer(
			p,
			rect(),
			true,
			true,
			(width() == height())
				? height() / 2
				: std::min(height() / 2, style::ConvertScale(8)),
			true);
	}

private:
	Animations::Simple _animation;
	float64 _target = 0.;
};

} // namespace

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
	auto color = QApplication::palette().color(QPalette::WindowText);
	color.setAlphaF((down || focused) ? 0.12 : 0.08);
	p.save();
	p.setRenderHint(QPainter::Antialiasing);
	p.setPen(Qt::NoPen);
	p.setBrush(color);
	radius = std::clamp(radius, 0, rect.height() / 2);
	p.drawRoundedRect(rect, radius, radius);
	p.restore();
}

AbstractButton::AbstractButton(QWidget *parent) : RpWidget(parent) {
	setMouseTracking(true);

	using namespace rpl::mappers;
	shownValue()
		| rpl::filter(_1 == false)
		| rpl::on_next([this] { clearState(); }, lifetime());
}

void AbstractButton::resizeEvent(QResizeEvent *e) {
	RpWidget::resizeEvent(e);
	if (_materialStateLayer) {
		_materialStateLayer->setGeometry(rect());
	}
}

void AbstractButton::updateMaterialStateLayer() {
	if (usesCustomMaterialStateLayer()) {
		return;
	}
	const auto active = !isDisabled() && (isOver() || isDown() || hasFocus());
	if (!active && !_materialStateLayer) {
		return;
	}
	if (!_materialStateLayer) {
		_materialStateLayer = new MaterialStateLayer(this);
		_materialStateLayer->setGeometry(rect());
	}
	const auto layer = static_cast<MaterialStateLayer*>(_materialStateLayer);
	layer->setState(
		active,
		isDown(),
		hasFocus());
	if (layer->shouldShow()) {
		_materialStateLayer->raise();
		_materialStateLayer->show();
	} else {
		_materialStateLayer->hide();
	}
}

void AbstractButton::focusInEvent(QFocusEvent *e) {
	RpWidget::focusInEvent(e);
	updateMaterialStateLayer();
	update();
}

void AbstractButton::focusOutEvent(QFocusEvent *e) {
	RpWidget::focusOutEvent(e);
	updateMaterialStateLayer();
	update();
}

void AbstractButton::leaveEventHook(QEvent *e) {
	if (_state & StateFlag::Down) {
		return;
	}

	setOver(false, StateChangeSource::ByHover);
	return RpWidget::leaveEventHook(e);
}

void AbstractButton::enterEventHook(QEnterEvent *e) {
	checkIfOver(mapFromGlobal(QCursor::pos()));
	return RpWidget::enterEventHook(e);
}

void AbstractButton::setAcceptBoth(bool acceptBoth, bool triggerOnPress) {
	_acceptBoth = acceptBoth;
	_triggerOnPress = triggerOnPress;
}

void AbstractButton::checkIfOver(QPoint localPos) {
	auto over = rect().marginsRemoved(getMargins()).contains(localPos);
	setOver(over, StateChangeSource::ByHover);
}

void AbstractButton::mousePressEvent(QMouseEvent *e) {
	checkIfOver(e->pos());
	if (_state & StateFlag::Over) {
		const auto set = setDown(
			true,
			StateChangeSource::ByPress,
			e->modifiers(),
			e->button());
		if (set) {
			e->accept();
		}
	}
}

void AbstractButton::mouseMoveEvent(QMouseEvent *e) {
	if (rect().marginsRemoved(getMargins()).contains(e->pos())) {
		setOver(true, StateChangeSource::ByHover);
	} else {
		setOver(false, StateChangeSource::ByHover);
	}
}

void AbstractButton::mouseReleaseEvent(QMouseEvent *e) {
	const auto set = setDown(
		false,
		StateChangeSource::ByPress,
		e->modifiers(),
		e->button());
	if (set) {
		e->accept();
	}
}

bool AbstractButton::isSubmitEvent(not_null<QKeyEvent*> e) const {
	return !e->isAutoRepeat()
		&& (e->key() == Qt::Key_Space
			|| e->key() == Qt::Key_Return
			|| e->key() == Qt::Key_Enter);
}

void AbstractButton::keyPressEvent(QKeyEvent *e) {
	if (isSubmitEvent(e)) {
		setDown(
			true,
			StateChangeSource::ByPress,
			e->modifiers(),
			Qt::LeftButton);
		e->accept();
	} else {
		RpWidget::keyPressEvent(e);
	}
}

void AbstractButton::keyReleaseEvent(QKeyEvent *e) {
	if (isSubmitEvent(e)) {
		e->accept();
		if (isDown()) {
			const auto wasOver = isOver();
			const auto weak = base::make_weak(this);
			setDown(
				false,
				StateChangeSource::ByPress,
				e->modifiers(),
				Qt::LeftButton);

			if (!wasOver && weak) {
				clicked(e->modifiers(), Qt::LeftButton);
			}
		}
	} else {
		RpWidget::keyReleaseEvent(e);
	}
}

void AbstractButton::clicked(
		Qt::KeyboardModifiers modifiers,
		Qt::MouseButton button) {
	_modifiers = modifiers;
	const auto weak = base::make_weak(this);
	if (button == Qt::LeftButton) {
		if (const auto callback = _clickedCallback) {
			callback();
		}
	}
	if (weak) {
		_clicks.fire_copy(button);
	}
}

void AbstractButton::setPointerCursor(bool enablePointerCursor) {
	if (_enablePointerCursor != enablePointerCursor) {
		_enablePointerCursor = enablePointerCursor;
		updateCursor();
	}
}

void AbstractButton::setOver(bool over, StateChangeSource source) {
	if (over == isOver()) {
		return;
	}
	const auto was = _state;
	if (over) {
		_state |= StateFlag::Over;
		Integration::Instance().registerLeaveSubscription(this);
	} else {
		_state &= ~State(StateFlag::Over);
		Integration::Instance().unregisterLeaveSubscription(this);
	}
	onStateChanged(was, source);
	updateMaterialStateLayer();
	updateCursor();
	update();
}

bool AbstractButton::setDown(
		bool down,
		StateChangeSource source,
		Qt::KeyboardModifiers modifiers,
		Qt::MouseButton button) {
	if (down
		&& !(_state & StateFlag::Down)
		&& (_acceptBoth || button == Qt::LeftButton)) {
		auto was = _state;
		_state |= StateFlag::Down;

		const auto weak = base::make_weak(this);
		onStateChanged(was, source);
		if (weak) {
			updateMaterialStateLayer();
			accessibilityStateChanged({ .pressed = true });
		}
		if (_triggerOnPress && button != Qt::LeftButton) {
			_state &= ~State(StateFlag::Down);
			clicked(modifiers, button);
			if (weak) {
				updateMaterialStateLayer();
			}
		}
		return true;
	} else if (!down && (_state & StateFlag::Down)) {
		const auto was = _state;
		_state &= ~State(StateFlag::Down);

		const auto weak = base::make_weak(this);
		onStateChanged(was, source);
		if (weak) {
			updateMaterialStateLayer();
			accessibilityStateChanged({ .pressed = true });
			if (was & StateFlag::Over) {
				clicked(modifiers, button);
			} else {
				setOver(false, source);
			}
		}
		return true;
	}
	return false;
}

void AbstractButton::updateCursor() {
	const auto pointerCursor = _enablePointerCursor && isOver();
	if (_pointerCursor != pointerCursor) {
		_pointerCursor = pointerCursor;
		setCursor(_pointerCursor ? style::cur_pointer : style::cur_default);
	}
}

void AbstractButton::setDisabled(bool disabled) {
	auto was = _state;
	if (disabled && !(_state & StateFlag::Disabled)) {
		_state |= StateFlag::Disabled;
		updateMaterialStateLayer();
		onStateChanged(was, StateChangeSource::ByUser);
	} else if (!disabled && (_state & StateFlag::Disabled)) {
		_state &= ~State(StateFlag::Disabled);
		updateMaterialStateLayer();
		onStateChanged(was, StateChangeSource::ByUser);
	}
}

void AbstractButton::clearState() {
	auto was = _state;
	_state = StateFlag::None;
	updateMaterialStateLayer();
	onStateChanged(was, StateChangeSource::ByUser);
}

AccessibilityState AbstractButton::accessibilityState() const {
	return { .pressed = isDown() };
}

void AbstractButton::accessibilityDoAction(const QString &name) {
	if (name == QAccessibleActionInterface::pressAction()) {
		if (!isDisabled()) {
			clicked(Qt::NoModifier, Qt::LeftButton);
		}
	}
}

} // namespace Ui
