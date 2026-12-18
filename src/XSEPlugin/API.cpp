// Host API (port, 1 Dec 2026). Risa's All In One Menu 7.2.2 ships an edited ccld_ModFunctionMenu.dll ("Mod Function
// Menu API Build", source not published) that exports these five functions, and RisaAllInOneMenu.dll looks them up by
// name with GetProcAddress. Re-created here from what those exports do in that DLL (each is a 1-3 instruction thunk):
//   OpenMenu / CloseMenu  -> ImGui::Menu::Open() / Close()
//   IsMenuOpen            -> ImGui::Menu::IsOpen()
//   SetHotkeyEnabled      -> atomic store of the open-hotkey switch
//   SetCloseHotkeyEnabled -> atomic store of the close-hotkey switch
#include <XSEPlugin/Function.h>
#include <XSEPlugin/ImGui/Menu.h>
#include <XSEPlugin/InputManager.h>

MFMAPI void ModFunctionMenu_OpenMenu() { ImGui::Menu::GetSingleton()->Open(); }

MFMAPI void ModFunctionMenu_CloseMenu() { ImGui::Menu::GetSingleton()->Close(); }

MFMAPI bool ModFunctionMenu_IsMenuOpen() { return ImGui::Menu::GetSingleton()->IsOpen(); }

MFMAPI void ModFunctionMenu_SetHotkeyEnabled(bool a_enabled) { InputManager::openHotkeyEnabled.store(a_enabled); }

MFMAPI void ModFunctionMenu_SetCloseHotkeyEnabled(bool a_enabled) { InputManager::closeHotkeyEnabled.store(a_enabled); }
