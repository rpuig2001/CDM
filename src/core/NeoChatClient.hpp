// Optional NeoChat integration (https://github.com/AlexisBalzano/NeoChat).
// Everything is resolved at runtime from the loaded NeoChat.dll: CDM never depends on it, and every
// function returns false when NeoChat is absent, too old or inactive so that the caller can fall back.
// Call from EuroScope's UI thread only.
#pragma once

#include <windows.h>

#include <string>

#include "NeoChatApi.h"

namespace neochat {

// NeoChat can be unloaded at any time: resolve on every use, never cache the result.
template <typename Fn>
Fn resolve(const char* name, int minApiVersion) {
    const HMODULE module = GetModuleHandleA("NeoChat.dll");
    if (!module) return nullptr;
    const auto version = reinterpret_cast<NeoChat_GetApiVersion_t>(GetProcAddress(module, "NeoChat_GetApiVersion"));
    if (!version || version() < minApiVersion) return nullptr;
    return reinterpret_cast<Fn>(GetProcAddress(module, name));
}

// Every ".cdm" command, with its arguments as <placeholders> that NeoChat selects in turn.
inline constexpr const char* kCommands[] = {
    ".cdm help",
    ".cdm refresh",
    ".cdm refreshtime <seconds>",
    ".cdm master <airport>",
    ".cdm slave <airport>",
    ".cdm resetmaster <airport>",
    ".cdm recover <airport>",
    ".cdm startupdelay <airport>/<runway> <time>",
    ".cdm departuredelay <airport>/<runway> <time>",
    ".cdm runwaypressure <minutes>",
    ".cdm runwaypressure <airport>/<runway> <minutes>",
    ".cdm runwaypressure <airport>/<runway> default",
    ".cdm rate",
    ".cdm nvo",
    ".cdm lvo",
    ".cdm ctot",
    ".cdm realmode",
    ".cdm event",
    ".cdm server",
    ".cdm remarks",
    ".cdm rmkctot",
    ".cdm panel",
    ".cdm atfcm",
    ".cdm save",
    ".cdm data",
    ".cdm status",
    ".cdm debug",
};

// Idempotent and cheap: call periodically so that it survives NeoChat being loaded late or reloaded.
inline void registerCommands() {
    const auto add = resolve<NeoChat_RegisterCommand_t>("NeoChat_RegisterCommand", 1);
    if (!add) return;
    for (const char* command : kCommands) {
        if (add(command) == NEOCHAT_ERR_NOT_READY) return;
    }
}

inline void unregisterCommands() {
    const auto remove = resolve<NeoChat_UnregisterCommand_t>("NeoChat_UnregisterCommand", 1);
    if (!remove) return;
    for (const char* command : kCommands) {
        if (remove(command) == NEOCHAT_ERR_NOT_READY) return;
    }
}

// Sends a dot-command line (UTF-8), e.g. ".msg AFR123 HELLO".
// Returns true once NeoChat holds the text: do not send it another way then.
inline bool submitLine(const std::string& line) {
    const auto submit = resolve<NeoChat_SubmitText_t>("NeoChat_SubmitText", 4);
    if (submit && submit(line.c_str()) == NEOCHAT_OK) return true;

    // Older NeoChat (API version 2 or 3): go through its input box
    const auto setInput = resolve<NeoChat_SetInputText_t>("NeoChat_SetInputText", 2);
    if (!setInput || setInput(line.c_str(), nullptr, NEOCHAT_INPUT_FOCUS) != NEOCHAT_OK) return false;

    // The API only pre-fills, the user's Enter sends. NeoChat's window now has the keyboard focus, so press
    // Enter there, and only there: if the focus went elsewhere, the line stays ready for the user to send.
    // Posted rather than sent, so that EuroScope is not re-entered from within a plugin callback.
    const HWND input = GetFocus();
    if (input && reinterpret_cast<HMODULE>(GetClassLongPtrA(input, GCLP_HMODULE)) == GetModuleHandleA("NeoChat.dll")) {
        PostMessageA(input, WM_KEYDOWN, VK_RETURN, 0x001C0001);
        PostMessageA(input, WM_KEYUP, VK_RETURN, static_cast<LPARAM>(0xC01C0001));
    }
    return true;
}

}  // namespace neochat
