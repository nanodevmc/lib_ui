#include "ui/oxdesk/material.h"

#include <QtWidgets/QApplication>

namespace Ui {
namespace {

bool MaterialSwitchesEnabled = false;
bool MaterialDesignEnabled = true;
bool MaterialMotionEnabled = true;
bool MaterialExpressiveCardsEnabled = false;
bool MaterialSettingsEnabled = true;
bool MaterialChatListEnabled = true;
bool MaterialProfilesEnabled = true;
bool MaterialMenusEnabled = true;

} // namespace

void SetMaterialSwitches(bool enabled) {
	if (MaterialSwitchesEnabled == enabled) {
		return;
	}
	MaterialSwitchesEnabled = enabled;
	for (const auto widget : QApplication::allWidgets()) {
		if (widget->isVisible()) {
			widget->update();
		}
	}
}

bool MaterialSwitches() {
	return MaterialDesignEnabled && MaterialSwitchesEnabled;
}

void SetMaterialDesign(bool enabled) {
	if (MaterialDesignEnabled == enabled) {
		return;
	}
	MaterialDesignEnabled = enabled;
	for (const auto widget : QApplication::allWidgets()) {
		if (widget->isVisible()) {
			widget->update();
		}
	}
}

bool MaterialDesign() {
	return MaterialDesignEnabled;
}

void SetMaterialMotion(bool enabled) {
	if (MaterialMotionEnabled == enabled) {
		return;
	}
	MaterialMotionEnabled = enabled;
	for (const auto widget : QApplication::allWidgets()) {
		if (widget->isVisible()) {
			widget->update();
		}
	}
}

bool MaterialMotion() {
	return MaterialDesignEnabled && MaterialMotionEnabled;
}

void SetMaterialExpressiveCards(bool enabled) {
	if (MaterialExpressiveCardsEnabled == enabled) {
		return;
	}
	MaterialExpressiveCardsEnabled = enabled;
	for (const auto widget : QApplication::allWidgets()) {
		if (widget->isVisible()) {
			widget->update();
		}
	}
}

bool MaterialExpressiveCards() {
	return MaterialExpressiveCardsEnabled;
}

void SetMaterialSurfaces(bool settings, bool chats, bool profiles, bool menus) {
	if (MaterialSettingsEnabled == settings
		&& MaterialChatListEnabled == chats
		&& MaterialProfilesEnabled == profiles
		&& MaterialMenusEnabled == menus) {
		return;
	}
	MaterialSettingsEnabled = settings;
	MaterialChatListEnabled = chats;
	MaterialProfilesEnabled = profiles;
	MaterialMenusEnabled = menus;
	for (const auto widget : QApplication::allWidgets()) {
		if (widget->isVisible()) {
			widget->update();
		}
	}
}

bool MaterialSettings() {
	return MaterialSettingsEnabled;
}

bool MaterialChatList() {
	return MaterialChatListEnabled;
}

bool MaterialProfiles() {
	return MaterialProfilesEnabled;
}

bool MaterialMenus() {
	return MaterialMenusEnabled;
}

}
