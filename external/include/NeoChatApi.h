//
// NeoChat public API for other EuroScope plugins.
//
// No link dependency: resolve the functions at runtime from the loaded NeoChat.dll, e.g.
//
//     using AddMessageFn = int (__cdecl*)(const char*, const char*, const char*, int);
//     if (HMODULE neochat = GetModuleHandleA("NeoChat.dll")) {
//         if (auto add = reinterpret_cast<AddMessageFn>(GetProcAddress(neochat, "NeoChat_AddMessage"))) {
//             add("MyPlugin", "MyPlugin", "Hello from MyPlugin", 0);
//         }
//     }
//
// Rules:
//  - Call from EuroScope's UI thread only (plugin callbacks such as OnTimer are fine).
//  - NeoChat can be unloaded at any time: resolve the functions again before each use
//    (GetModuleHandleA + GetProcAddress are cheap) instead of caching the pointers.
//  - Strings are UTF-8, copied by NeoChat before returning.
//  - Messages you send with CPlugIn::DisplayUserMessage already show in NeoChat; use this API
//    for formatted text or to register your dot-commands for autocomplete.
//

#ifndef NEOCHAT_API_H
#define NEOCHAT_API_H

#define NEOCHAT_API_VERSION 4   // 2: NeoChat_SetInputText; 3: window visibility, unread count, mark all read; 4: NeoChat_SubmitText

// Return codes
#define NEOCHAT_OK              0
#define NEOCHAT_ERR_NOT_READY  -1  // NeoChat disabled (wrong EuroScope version) or shutting down
#define NEOCHAT_ERR_ARGUMENT   -2  // invalid / empty argument

// Fragment color meaning "use NeoChat's normal text color"
#define NEOCHAT_DEFAULT_COLOR  0xFFFFFFFFu

// NeoChat_SetInputText flags
#define NEOCHAT_INPUT_FOCUS    0x1  // kept for compatibility: the input box is always focused (window shown if hidden)
#define NEOCHAT_INPUT_APPEND   0x2  // append to the current input instead of replacing it

// NeoChat_SetWindowVisible visibility
#define NEOCHAT_WINDOW_HIDE    0
#define NEOCHAT_WINDOW_SHOW    1
#define NEOCHAT_WINDOW_TOGGLE  2   // like NeoChat's toggle_chat hotkey
#define NEOCHAT_WINDOW_QUERY   3   // change nothing, just return the current state

typedef struct NeoChatFragment {
    const char*  text;       // UTF-8, required
    unsigned int color;      // COLORREF (0x00BBGGRR) or NEOCHAT_DEFAULT_COLOR
    int          bold;       // non-zero = bold
    int          sizeDelta;  // font size offset in pixels (0 = normal)
} NeoChatFragment;

#ifdef __cplusplus
extern "C" {
#endif

// NEOCHAT_API_VERSION of the loaded NeoChat
typedef int (__cdecl *NeoChat_GetApiVersion_t)(void);

// Plain message in tab `tab` (created if needed). `sender` may be NULL/"" for none.
// NeoChat highlights callsigns, frequencies, links... like any other message.
// unread != 0: tab blinks and plays a sound (unless muted).
typedef int (__cdecl *NeoChat_AddMessage_t)(const char* tab, const char* sender, const char* text, int unread);

// Message made of `count` formatted fragments (no automatic highlighting).
typedef int (__cdecl *NeoChat_AddFormattedMessage_t)(const char* tab, const char* sender,
                                                     const NeoChatFragment* fragments, int count, int unread);

// Register / unregister one of your dot-commands (".mycmd"): autocompleted and never shown as invalid.
// Multi-word commands are allowed (".mycmd sub"): completed as a whole, and ".mycmd" alone is valid.
// Arguments can be shown as placeholders: ".mycmd sub <callsign> <level>". The completion shows them, and
// the user selects each one in turn with NeoChat's next_parameter key (default Tab) to type over it.
typedef int (__cdecl *NeoChat_RegisterCommand_t)(const char* command);
typedef int (__cdecl *NeoChat_UnregisterCommand_t)(const char* command);

// (API version 2) Pre-fill NeoChat's input box with `text` (UTF-8), for the user to review and send,
// e.g. a standard message for a text pilot. `tab`: NULL/"" keeps the current tab, "@" selects the
// primary frequency tab, any other name opens/selects that tab (".msg"-style private tab). A "$1".."$9"
// placeholder in `text` is selected so the user types over it (next one with the next_parameter key).
// The input box gets keyboard focus (chat window shown if hidden). Nothing is sent: the user presses Enter. Fallback without NeoChat: write into EuroScope's own
// command line (or skip).
typedef int (__cdecl *NeoChat_SetInputText_t)(const char* text, const char* tab, unsigned int flags);

// (API version 3) Show, hide or toggle NeoChat's chat window (NEOCHAT_WINDOW_*), e.g. from a plugin's
// own toolbar. Returns the resulting visibility, 1 shown / 0 hidden, or a negative NEOCHAT_ERR_*.
typedef int (__cdecl *NeoChat_SetWindowVisible_t)(int visibility);

// (API version 3) Number of unread messages over all tabs, muted tabs excluded (they never notify).
// >= 0, or a negative NEOCHAT_ERR_*. Cheap: fine to poll once a second for an unread indicator.
typedef int (__cdecl *NeoChat_GetUnreadCount_t)(void);

// (API version 3) Marks every message of every tab read (tabs stop blinking).
typedef int (__cdecl *NeoChat_MarkAllRead_t)(void);

// (API version 4) Sends a dot-command line (UTF-8) through EuroScope, as if typed and sent by the user, e.g.
// ".msg AFR123 HELLO". Unlike NeoChat_SetInputText there is nothing to review: use it only for what the user
// just asked to send. NeoChat's input box, active tab and keyboard focus are left untouched.
// `text` must be a single line starting with '.', else NEOCHAT_ERR_ARGUMENT.
// NEOCHAT_OK means queued: the line is sent right after the current plugin callback returns, in call order.
typedef int (__cdecl *NeoChat_SubmitText_t)(const char* text);

#ifdef __cplusplus
}
#endif

#endif // NEOCHAT_API_H
