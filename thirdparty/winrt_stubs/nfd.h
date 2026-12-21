#pragma once
typedef char nfdchar_t;
typedef enum { NFD_ERROR, NFD_OKAY, NFD_CANCEL } nfdresult_t;
typedef struct { const nfdchar_t* name; const nfdchar_t* spec; } nfdfilteritem_t;
inline nfdresult_t NFD_Init() { return NFD_OKAY; }
inline void NFD_Quit() {}
inline nfdresult_t NFD_OpenDialog(nfdchar_t** outPath, const nfdfilteritem_t*, int, const nfdchar_t*) { if (outPath) *outPath = nullptr; return NFD_CANCEL; }
inline nfdresult_t NFD_PickFolder(nfdchar_t** outPath, const nfdchar_t*) { if (outPath) *outPath = nullptr; return NFD_CANCEL; }
inline void NFD_FreePath(nfdchar_t*) {}
inline const char* NFD_GetError() { return "NFD disabled on WinRT"; }
