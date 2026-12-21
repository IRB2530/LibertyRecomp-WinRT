#pragma once
#include <cstdint>
typedef uint32_t SDL_EventType;
enum {
    SDL_EVENT_QUIT = 0x100,
    SDL_EVENT_KEY_DOWN = 0x300,
    SDL_EVENT_KEY_UP = 0x301,
    SDL_EVENT_MOUSE_MOTION = 0x400,
    SDL_EVENT_MOUSE_BUTTON_DOWN = 0x401,
    SDL_EVENT_MOUSE_BUTTON_UP = 0x402,
    SDL_EVENT_MOUSE_WHEEL = 0x403,
    SDL_EVENT_GAMEPAD_AXIS_MOTION = 0x650,
    SDL_EVENT_GAMEPAD_BUTTON_DOWN = 0x651,
    SDL_EVENT_GAMEPAD_BUTTON_UP = 0x652
};
enum {
    SDL_GAMEPAD_AXIS_LEFTX = 0, SDL_GAMEPAD_AXIS_LEFTY = 1,
    SDL_GAMEPAD_AXIS_RIGHTX = 2, SDL_GAMEPAD_AXIS_RIGHTY = 3,
    SDL_GAMEPAD_AXIS_LEFT_TRIGGER = 4, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER = 5
};
enum {
    SDL_GAMEPAD_BUTTON_SOUTH = 0, SDL_GAMEPAD_BUTTON_EAST = 1,
    SDL_GAMEPAD_BUTTON_WEST = 2, SDL_GAMEPAD_BUTTON_NORTH = 3,
    SDL_GAMEPAD_BUTTON_BACK = 4, SDL_GAMEPAD_BUTTON_GUIDE = 5, SDL_GAMEPAD_BUTTON_START = 6,
    SDL_GAMEPAD_BUTTON_LEFT_STICK = 7, SDL_GAMEPAD_BUTTON_RIGHT_STICK = 8,
    SDL_GAMEPAD_BUTTON_LEFT_SHOULDER = 9, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER = 10,
    SDL_GAMEPAD_BUTTON_DPAD_UP = 11, SDL_GAMEPAD_BUTTON_DPAD_DOWN = 12,
    SDL_GAMEPAD_BUTTON_DPAD_LEFT = 13, SDL_GAMEPAD_BUTTON_DPAD_RIGHT = 14
};
struct SDL_CommonEvent { uint32_t type; uint32_t reserved; uint64_t timestamp; };
struct SDL_KeyboardEvent { uint32_t type; uint32_t reserved; uint64_t timestamp; uint32_t windowID; uint32_t which; uint32_t scancode; uint32_t key; uint16_t mod; uint16_t raw; bool down; bool repeat; };
struct SDL_GamepadAxisEvent { uint32_t type; uint32_t reserved; uint64_t timestamp; uint32_t which; uint8_t axis; uint8_t padding1; uint8_t padding2; uint8_t padding3; int16_t value; uint16_t padding4; };
struct SDL_GamepadButtonEvent { uint32_t type; uint32_t reserved; uint64_t timestamp; uint32_t which; uint8_t button; bool down; uint8_t padding1; uint8_t padding2; };
union SDL_Event {
    uint32_t type;
    SDL_CommonEvent common;
    SDL_KeyboardEvent key;
    SDL_GamepadAxisEvent gaxis;
    SDL_GamepadButtonEvent gbutton;
    uint8_t padding[128];
};
typedef struct SDL_Window SDL_Window;
typedef struct SDL_Gamepad SDL_Gamepad;
inline uint64_t SDL_GetTicks() { return 0; }
