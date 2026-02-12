#pragma once
#include <windows.h>
#include "features.h"

class Menu {
private:
    bool isVisible;
    HWND hwnd;
    
    // Конфиги
    WHConfig wh;
    FOVConfig fov;
    ViewModelConfig vm;
    
    Features* features;
    
public:
    // WinAPI контролы
    HWND hCheckBoxGlow, hCheckBoxFOV, hCheckBoxVM;
    HWND hButtonColorGlow;
    HWND hSliderFOV, hSliderVMX, hSliderVMY, hSliderVMZ, hSliderVMFOV;
    HWND hStaticFOV, hStaticVMX, hStaticVMY, hStaticVMZ, hStaticVMFOV;
    
    // Цвета
    COLORREF glowColor;
    
    Menu(Features* feat);
    void Create();
    void Toggle();
    bool IsVisible() { return isVisible; }
    void UpdateFeatures();
    void ProcessMessages();
    
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};