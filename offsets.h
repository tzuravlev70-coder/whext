#pragma once
#include <windows.h>

namespace Offsets {
    // ========== client.dll ==========
    const DWORD EntityList       = 0x24A7B28;
    const DWORD LocalPlayerPawn  = 0x2062850;
    const DWORD ViewMatrix       = 0x2308860;
    const DWORD GlowManager      = 0x2303600;  // Адрес менеджера свечения
    
    // ========== C_CSPlayerPawn ==========
    const DWORD m_iHealth        = 0x324;
    const DWORD m_iTeamNum       = 0x3C3;
    const DWORD m_vecOrigin      = 0x548;
    const DWORD m_bIsScoped      = 0x22A0;
    const DWORD m_bIsAlive       = 0x334;
    const DWORD m_pCameraServices = 0x1130;    // Твой рабочий
    
    // ========== ViewModel ==========
    const DWORD m_flViewmodelOffsetX = 0x2418;
    const DWORD m_flViewmodelOffsetY = 0x241C;
    const DWORD m_flViewmodelOffsetZ = 0x2420;
    const DWORD m_flViewmodelFOV    = 0x2424;
    
    // ========== Glow (CS2) ==========
    const DWORD GlowObjectSize   = 0x38;       // Размер одной структуры Glow
    const DWORD GlowColorR       = 0x4;        // Смещение красного (float)
    const DWORD GlowColorG       = 0x8;        // Смещение зеленого
    const DWORD GlowColorB       = 0xC;        // Смещение синего
    const DWORD GlowColorA       = 0x10;       // Прозрачность
    const DWORD GlowRenderWhenOccluded = 0x24; // true = светится сквозь стены
    const DWORD GlowRenderWhenUnoccluded = 0x28; // false = не светится когда видно
}