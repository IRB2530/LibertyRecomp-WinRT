// ============================================================================
// xinput_win32_hid.cpp
// Backend HID para Windows 8.1 RT (ARM32, MSVC, Windows 8.1 SDK).
// Implementa namespace hid (hid.h) sobre XInput + teclado Win32, sin SDL3.
//
// Nota: los globales (g_inputDevice, g_prohibitedButtons, ...) y las funciones
// SetProhibitedInputs / IsInputAllowed / IsInputDeviceController ya se definen
// en hid.cpp (rama !REX_PLATFORM_CONSOLE). Este archivo NO las redefine para
// evitar simbolos duplicados. Si excluyes hid.cpp del target WinRT, compila
// este archivo con LIBERTY_HID_DEFINE_COMMON para que las defina aqui.
// ============================================================================

#if defined(LIBERTY_RECOMP_WINRT)

#include "stdafx.h"   // PCH del proyecto: tipos XAMINPUT_*, <cstdint>, etc.

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <xinput.h>

#include <cstdint>
#include <cstring>

#include "hid.h"

#pragma comment(lib, "xinput.lib")

#if defined(LIBERTY_HID_DEFINE_COMMON)
#include <ui/game_window.h>
#include <user/config.h>

hid::EInputDevice hid::g_inputDevice;
hid::EInputDevice hid::g_inputDeviceController;
hid::EInputDeviceExplicit hid::g_inputDeviceExplicit;

uint16_t hid::g_prohibitedButtons;
bool hid::g_isLeftStickProhibited;
bool hid::g_isRightStickProhibited;

void hid::SetProhibitedInputs(uint16_t wButtons, bool leftStick, bool rightStick)
{
    hid::g_prohibitedButtons = wButtons;
    hid::g_isLeftStickProhibited = leftStick;
    hid::g_isRightStickProhibited = rightStick;
}

bool hid::IsInputAllowed()
{
    return GameWindow::s_isFocused || Config::AllowBackgroundInput;
}

bool hid::IsInputDeviceController()
{
    return hid::g_inputDevice != hid::EInputDevice::Keyboard &&
        hid::g_inputDevice != hid::EInputDevice::Mouse;
}
#endif // LIBERTY_HID_DEFINE_COMMON

// ----------------------------------------------------------------------------
// Utilidades internas
// ----------------------------------------------------------------------------
namespace
{
    constexpr DWORD kMaxUsers = XUSER_MAX_COUNT;          // 4
    constexpr ULONGLONG kReconnectIntervalMs = 1000;      // re-sondeo de slots vacios

    // XInputGetState sobre un slot desconectado es costoso; se cachea el
    // resultado y solo se vuelve a sondear cada kReconnectIntervalMs.
    struct PadSlot
    {
        bool connected = false;
        bool probed = false;
        ULONGLONG lastProbe = 0;
    };

    PadSlot g_slots[kMaxUsers];

    bool QueryPad(DWORD index, XINPUT_STATE& out)
    {
        PadSlot& slot = g_slots[index];
        const ULONGLONG now = GetTickCount64();

        if (!slot.connected && slot.probed && (now - slot.lastProbe) < kReconnectIntervalMs)
            return false;

        ZeroMemory(&out, sizeof(out));
        const DWORD result = XInputGetState(index, &out);

        slot.probed = true;
        slot.lastProbe = now;
        slot.connected = (result == ERROR_SUCCESS);
        return slot.connected;
    }

    inline bool KeyDown(int vk)
    {
        return (GetAsyncKeyState(vk) & 0x8000) != 0;
    }

    inline SHORT AxisFromKeys(bool positive, bool negative, bool diagonal)
    {
        const int dir = (positive ? 1 : 0) - (negative ? 1 : 0);
        if (dir == 0)
            return 0;

        float v = 32767.0f * static_cast<float>(dir);
        if (diagonal)
            v *= 0.70710678f; // normaliza diagonales
        return static_cast<SHORT>(v);
    }

    // Emula un mando con el teclado:
    // WASD -> stick izq., flechas -> stick der., Espacio=A, Shift=B, R=X, E=Y,
    // Enter=Start, Escape=Back, Q=LB, Tab=RB.
    void BuildKeyboardState(XINPUT_STATE& out)
    {
        static DWORD s_packet = 0;
        static XINPUT_GAMEPAD s_last = {};

        ZeroMemory(&out, sizeof(out));
        XINPUT_GAMEPAD& pad = out.Gamepad;

        const bool w = KeyDown('W'), a = KeyDown('A'), s = KeyDown('S'), d = KeyDown('D');
        const bool up = KeyDown(VK_UP), down = KeyDown(VK_DOWN);
        const bool left = KeyDown(VK_LEFT), right = KeyDown(VK_RIGHT);

        const bool lDiag = (w || s) && (a || d);
        const bool rDiag = (up || down) && (left || right);

        pad.sThumbLX = AxisFromKeys(d, a, lDiag);
        pad.sThumbLY = AxisFromKeys(w, s, lDiag);
        pad.sThumbRX = AxisFromKeys(right, left, rDiag);
        pad.sThumbRY = AxisFromKeys(up, down, rDiag);

        WORD buttons = 0;
        if (KeyDown(VK_SPACE))   buttons |= XINPUT_GAMEPAD_A;
        if (KeyDown(VK_SHIFT))   buttons |= XINPUT_GAMEPAD_B;
        if (KeyDown('R'))        buttons |= XINPUT_GAMEPAD_X;
        if (KeyDown('E'))        buttons |= XINPUT_GAMEPAD_Y;
        if (KeyDown(VK_RETURN))  buttons |= XINPUT_GAMEPAD_START;
        if (KeyDown(VK_ESCAPE))  buttons |= XINPUT_GAMEPAD_BACK;
        if (KeyDown('Q'))        buttons |= XINPUT_GAMEPAD_LEFT_SHOULDER;
        if (KeyDown(VK_TAB))     buttons |= XINPUT_GAMEPAD_RIGHT_SHOULDER;
        pad.wButtons = buttons;

        if (std::memcmp(&pad, &s_last, sizeof(XINPUT_GAMEPAD)) != 0)
        {
            ++s_packet;
            s_last = pad;
        }
        out.dwPacketNumber = s_packet;
    }

    // Estado neutro de los stubs
    hid::MotionState g_motionState = {};
    hid::TouchpadState g_touchpadState = {};
}

// ----------------------------------------------------------------------------
// Inicializacion
// ----------------------------------------------------------------------------
void hid::Init()
{
    for (DWORD i = 0; i < kMaxUsers; ++i)
        g_slots[i] = PadSlot();

    g_inputDevice = EInputDevice::Xbox;
    g_inputDeviceController = EInputDevice::Xbox;

    // XInput 1.4 no distingue modelos: XboxSeriesX si hay mando en el slot 0,
    // Xbox360 si no hay ninguno conectado al iniciar.
    XINPUT_STATE probe;
    ZeroMemory(&probe, sizeof(probe));
    const bool connected = (XInputGetState(0, &probe) == ERROR_SUCCESS);

    g_slots[0].connected = connected;
    g_slots[0].probed = true;
    g_slots[0].lastProbe = GetTickCount64();

    g_inputDeviceExplicit = connected ? EInputDeviceExplicit::XboxSeriesX
                                      : EInputDeviceExplicit::Xbox360;
}

// ----------------------------------------------------------------------------
// Estado del mando
// ----------------------------------------------------------------------------
uint32_t hid::GetState(uint32_t dwUserIndex, XAMINPUT_STATE* pState)
{
    if (!pState)
        return ERROR_BAD_ARGUMENTS;

    if (!IsInputAllowed())
        return ERROR_DEVICE_NOT_CONNECTED;

    if (dwUserIndex >= kMaxUsers)
        return ERROR_DEVICE_NOT_CONNECTED;

    XINPUT_STATE xs;
    ZeroMemory(&xs, sizeof(xs));

    if (QueryPad(dwUserIndex, xs))
    {
        if (dwUserIndex == 0)
        {
            g_inputDevice = EInputDevice::Xbox;
            g_inputDeviceController = EInputDevice::Xbox;
        }
    }
    else
    {
        // Sin mando: solo el indice 0 se controla con teclado.
        if (dwUserIndex != 0)
            return ERROR_DEVICE_NOT_CONNECTED;

        BuildKeyboardState(xs);
        g_inputDevice = EInputDevice::Keyboard;
    }

    pState->dwPacketNumber = xs.dwPacketNumber;

    WORD buttons = xs.Gamepad.wButtons;
    buttons &= static_cast<WORD>(~g_prohibitedButtons);

    pState->Gamepad.wButtons = buttons;
    pState->Gamepad.bLeftTrigger = xs.Gamepad.bLeftTrigger;
    pState->Gamepad.bRightTrigger = xs.Gamepad.bRightTrigger;

    if (g_isLeftStickProhibited)
    {
        pState->Gamepad.sThumbLX = 0;
        pState->Gamepad.sThumbLY = 0;
    }
    else
    {
        pState->Gamepad.sThumbLX = xs.Gamepad.sThumbLX;
        pState->Gamepad.sThumbLY = xs.Gamepad.sThumbLY;
    }

    if (g_isRightStickProhibited)
    {
        pState->Gamepad.sThumbRX = 0;
        pState->Gamepad.sThumbRY = 0;
    }
    else
    {
        pState->Gamepad.sThumbRX = xs.Gamepad.sThumbRX;
        pState->Gamepad.sThumbRY = xs.Gamepad.sThumbRY;
    }

    return ERROR_SUCCESS;
}

// ----------------------------------------------------------------------------
// Vibracion
// ----------------------------------------------------------------------------
uint32_t hid::SetState(uint32_t dwUserIndex, XAMINPUT_VIBRATION* pVibration)
{
    if (!pVibration)
        return ERROR_BAD_ARGUMENTS;

    if (dwUserIndex >= kMaxUsers)
        return ERROR_DEVICE_NOT_CONNECTED;

    // Evita llamar a un slot que se sabe vacio (coste de XInput 9.1/1.4).
    const PadSlot& slot = g_slots[dwUserIndex];
    if (!slot.connected && slot.probed &&
        (GetTickCount64() - slot.lastProbe) < kReconnectIntervalMs)
        return ERROR_DEVICE_NOT_CONNECTED;

    XINPUT_VIBRATION vib;
    vib.wLeftMotorSpeed = pVibration->wLeftMotorSpeed;
    vib.wRightMotorSpeed = pVibration->wRightMotorSpeed;

    return XInputSetState(dwUserIndex, &vib);
}

// ----------------------------------------------------------------------------
// Capacidades
// ----------------------------------------------------------------------------
uint32_t hid::GetCapabilities(uint32_t dwUserIndex, XAMINPUT_CAPABILITIES* pCaps)
{
    if (!pCaps)
        return ERROR_BAD_ARGUMENTS;

    if (dwUserIndex >= kMaxUsers)
        return ERROR_DEVICE_NOT_CONNECTED;

    XINPUT_CAPABILITIES caps;
    ZeroMemory(&caps, sizeof(caps));

    const DWORD result = XInputGetCapabilities(dwUserIndex, XINPUT_FLAG_GAMEPAD, &caps);

    if (result != ERROR_SUCCESS)
    {
        // Sin mando: el teclado emulado en el indice 0 se anuncia como gamepad.
        if (dwUserIndex != 0)
            return result;

        ZeroMemory(&caps, sizeof(caps));
        caps.Type = XINPUT_DEVTYPE_GAMEPAD;
        caps.SubType = XINPUT_DEVSUBTYPE_GAMEPAD;
        caps.Flags = 0;
        caps.Gamepad.wButtons = 0xF3FF;
        caps.Gamepad.bLeftTrigger = 0xFF;
        caps.Gamepad.bRightTrigger = 0xFF;
        caps.Gamepad.sThumbLX = static_cast<SHORT>(0x7FFF);
        caps.Gamepad.sThumbLY = static_cast<SHORT>(0x7FFF);
        caps.Gamepad.sThumbRX = static_cast<SHORT>(0x7FFF);
        caps.Gamepad.sThumbRY = static_cast<SHORT>(0x7FFF);
    }

    std::memset(pCaps, 0, sizeof(*pCaps));
    pCaps->Type = caps.Type;
    pCaps->SubType = caps.SubType;
    pCaps->Flags = caps.Flags;

    pCaps->Gamepad.wButtons = caps.Gamepad.wButtons;
    pCaps->Gamepad.bLeftTrigger = caps.Gamepad.bLeftTrigger;
    pCaps->Gamepad.bRightTrigger = caps.Gamepad.bRightTrigger;
    pCaps->Gamepad.sThumbLX = caps.Gamepad.sThumbLX;
    pCaps->Gamepad.sThumbLY = caps.Gamepad.sThumbLY;
    pCaps->Gamepad.sThumbRX = caps.Gamepad.sThumbRX;
    pCaps->Gamepad.sThumbRY = caps.Gamepad.sThumbRY;

    pCaps->Vibration.wLeftMotorSpeed = caps.Vibration.wLeftMotorSpeed;
    pCaps->Vibration.wRightMotorSpeed = caps.Vibration.wRightMotorSpeed;

    return ERROR_SUCCESS;
}

// ----------------------------------------------------------------------------
// Stubs: rueda de raton
// ----------------------------------------------------------------------------
int32_t hid::GetMouseWheelDelta()
{
    return 0;
}

void hid::ResetMouseWheelDelta()
{
}

// ----------------------------------------------------------------------------
// Stubs: cola de teclas (XamInputGetKeystrokeEx)
// ----------------------------------------------------------------------------
void hid::EnqueueKeystroke(const KeystrokeEvent& /*event*/)
{
}

bool hid::DequeueKeystroke(uint8_t /*userIndex*/, KeystrokeEvent& /*outEvent*/)
{
    return false;
}

void hid::ClearKeystrokeQueue(uint8_t /*userIndex*/)
{
}

// ----------------------------------------------------------------------------
// Stubs: sensores de movimiento
// ----------------------------------------------------------------------------
bool hid::HasMotionSensor()
{
    return false;
}

void hid::SetMotionSensorEnabled(bool /*enabled*/)
{
}

bool hid::IsMotionSensorEnabled()
{
    return false;
}

const hid::MotionState& hid::GetMotionState()
{
    return g_motionState;
}

void hid::UpdateMotionState()
{
}

void hid::ResetMotionOrientation()
{
}

// ----------------------------------------------------------------------------
// Stubs: barra de luz
// ----------------------------------------------------------------------------
bool hid::HasLightBar()
{
    return false;
}

void hid::SetLightBarColor(uint8_t /*r*/, uint8_t /*g*/, uint8_t /*b*/)
{
}

// ----------------------------------------------------------------------------
// Stubs: touchpad
// ----------------------------------------------------------------------------
bool hid::HasTouchpad()
{
    return false;
}

const hid::TouchpadState& hid::GetTouchpadState()
{
    return g_touchpadState;
}

void hid::UpdateTouchpadState()
{
}

// ----------------------------------------------------------------------------
// Stubs: gatillos adaptativos
// ----------------------------------------------------------------------------
bool hid::HasAdaptiveTriggers()
{
    return false;
}

#endif // LIBERTY_RECOMP_WINRT
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
