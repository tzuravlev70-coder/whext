#include "features.h"
#include <vector>
#include <cmath>

Features::Features(HANDLE handle, DWORD base) {
    pHandle = handle;
    clientBase = base;
}

// ========== FOV ==========
void Features::SetFOV(FOVConfig& config) {
    if (!config.enabled) return;
    
    DWORD localPawn = VARS::memRead<DWORD>(clientBase + Offsets::LocalPlayerPawn);
    if (!localPawn) return;
    
    DWORD cameraServices = VARS::memRead<DWORD>(localPawn + Offsets::m_pCameraServices);
    if (!cameraServices) return;
    
    // CS2: 0x210 = дескоп FOV, 0x214 = скоуп FOV
    VARS::memWrite<float>(cameraServices + 0x210, config.value);
    VARS::memWrite<float>(cameraServices + 0x214, config.value); // фикс для AWP
}

// ========== VIEWMODEL ==========
void Features::SetViewModel(ViewModelConfig& config) {
    if (!config.enabled) return;
    
    DWORD localPawn = VARS::memRead<DWORD>(clientBase + Offsets::LocalPlayerPawn);
    if (!localPawn) return;
    
    VARS::memWrite<float>(localPawn + Offsets::m_flViewmodelOffsetX, config.x);
    VARS::memWrite<float>(localPawn + Offsets::m_flViewmodelOffsetY, config.y);
    VARS::memWrite<float>(localPawn + Offsets::m_flViewmodelOffsetZ, config.z);
    VARS::memWrite<float>(localPawn + Offsets::m_flViewmodelFOV, config.fov);
}

// ========== GLOW (РАБОЧИЙ КОД ДЛЯ CS2) ==========
void Features::GlowPlayers(GlowSettings& settings) {
    if (!settings.enabled) return;
    
    // 1. Получаем GlowManager
    DWORD glowManager = VARS::memRead<DWORD>(clientBase + Offsets::GlowManager);
    if (!glowManager) return;
    
    // 2. Получаем себя и свою команду
    DWORD localPawn = VARS::memRead<DWORD>(clientBase + Offsets::LocalPlayerPawn);
    if (!localPawn) return;
    int localTeam = VARS::memRead<int>(localPawn + Offsets::m_iTeamNum);
    
    // 3. Получаем EntityList
    DWORD entityList = clientBase + Offsets::EntityList;
    
    // 4. Проходим по всем игрокам
    for (int i = 1; i < 64; i++) {
        DWORD listEntry = VARS::memRead<DWORD>(entityList + 0x10 * i);
        if (!listEntry) continue;
        
        DWORD pawn = VARS::memRead<DWORD>(listEntry + 0x80 * i);
        if (!pawn || pawn == localPawn) continue;
        
        // 5. Проверяем команду
        int team = VARS::memRead<int>(pawn + Offsets::m_iTeamNum);
        if (team == localTeam) continue;
        
        // 6. Проверяем здоровье
        int health = VARS::memRead<int>(pawn + Offsets::m_iHealth);
        if (health <= 0 || health > 100) continue;
        
        // 7. Получаем индекс свечения
        DWORD glowIndex = VARS::memRead<DWORD>(pawn + 0xAB8); // m_iGlowIndex
        if (!glowIndex) continue;
        
        // 8. Вычисляем адрес структуры Glow
        DWORD glowObject = glowManager + (glowIndex * Offsets::GlowObjectSize);
        
        // 9. Устанавливаем цвет
        VARS::memWrite<float>(glowObject + Offsets::GlowColorR, settings.r);
        VARS::memWrite<float>(glowObject + Offsets::GlowColorG, settings.g);
        VARS::memWrite<float>(glowObject + Offsets::GlowColorB, settings.b);
        VARS::memWrite<float>(glowObject + Offsets::GlowColorA, 1.0f); // полная непрозрачность
        
        // 10. Включаем свечение сквозь стены
        VARS::memWrite<bool>(glowObject + Offsets::GlowRenderWhenOccluded, true);
        VARS::memWrite<bool>(glowObject + Offsets::GlowRenderWhenUnoccluded, false);
    }
}

// ========== WORLDTOSCREEN ==========
bool Features::WorldToScreen(float* vm, float x, float y, float z, float& sx, float& sy) {
    // Получаем разрешение экрана
    static int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    static int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    
    float w = vm[12] * x + vm[13] * y + vm[14] * z + vm[15];
    if (w < 0.01f) return false;
    
    float inv_w = 1.0f / w;
    sx = (screenWidth / 2) * (1 + (vm[0] * x + vm[1] * y + vm[2] * z + vm[3]) * inv_w);
    sy = (screenHeight / 2) * (1 - (vm[4] * x + vm[1] * y + vm[6] * z + vm[7]) * inv_w);
    
    return true;
}

void Features::RunWallhack(WHConfig& config) {
    if (config.glow) {
        GlowPlayers(config.glowSettings);
    }
}