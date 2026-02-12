#pragma once
#include "memory.h"
#include "offsets.h"

struct GlowSettings {
    bool enabled = false;
    float r = 1.0f, g = 0.0f, b = 0.0f;  // красный по умолчанию
};

struct BoxEspSettings {
    bool enabled = false;
    bool showHealth = true;
    float color[3] = {1.0f, 0.0f, 0.0f}; // красный
};

struct WHConfig {
    bool glow = false;
    bool boxEsp = false;
    GlowSettings glowSettings;
    BoxEspSettings boxSettings;
};

struct FOVConfig {
    bool enabled = false;
    float value = 90.0f; // дефолтный FOV игры
};

struct ViewModelConfig {
    bool enabled = false;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float fov = 68.0f; // дефолт
};

class Features {
private:
    HANDLE pHandle;
    DWORD clientBase;
    
public:
    Features(HANDLE handle, DWORD base);
    
    // Wallhack
    void RunWallhack(WHConfig& config);
    void GlowPlayers(GlowSettings& settings);
    void DrawESP(BoxEspSettings& settings, DWORD viewMatrixAddr);
    
    // FOV
    void SetFOV(FOVConfig& config);
    
    // Viewmodel
    void SetViewModel(ViewModelConfig& config);
    
    // WorldToScreen
    bool WorldToScreen(float* vm, float x, float y, float z, float& sx, float& sy);
};