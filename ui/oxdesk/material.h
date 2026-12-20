#pragma once

namespace Ui {

void SetMaterialSwitches(bool enabled);
[[nodiscard]] bool MaterialSwitches();
void SetMaterialDesign(bool enabled);
[[nodiscard]] bool MaterialDesign();
void SetMaterialMotion(bool enabled);
[[nodiscard]] bool MaterialMotion();
void SetMaterialExpressiveCards(bool enabled);
[[nodiscard]] bool MaterialExpressiveCards();
void SetMaterialSurfaces(bool settings, bool chats, bool profiles, bool menus);
[[nodiscard]] bool MaterialSettings();
[[nodiscard]] bool MaterialChatList();
[[nodiscard]] bool MaterialProfiles();
[[nodiscard]] bool MaterialMenus();

}
