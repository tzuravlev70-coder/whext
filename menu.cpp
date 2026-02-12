#include "menu.h"
#include <commctrl.h>

#pragma comment(lib, "comctl32.lib")

Menu::Menu(Features* feat) : features(feat) {
    // Инициализация конфигов
    wh.glow = true;
    wh.glowSettings.r = 1.0f; wh.glowSettings.g = 0.0f; wh.glowSettings.b = 0.0f;
    
    fov.enabled = true;
    fov.value = 90.0f;
    
    vm.enabled = true;
    vm.x = 0.0f;
    vm.y = 0.0f;
    vm.z = 0.0f;
    vm.fov = 68.0f;
    
    isVisible = true;
    glowColor = RGB(255, 0, 0);
}

LRESULT CALLBACK Menu::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    Menu* pMenu = (Menu*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    
    switch (msg) {
        case WM_CREATE: {
            CREATESTRUCT* cs = (CREATESTRUCT*)lParam;
            pMenu = (Menu*)cs->lpCreateParams;
            SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)pMenu);
            break;
        }
        
        case WM_COMMAND: {
            if (HIWORD(wParam) == BN_CLICKED) {
                if ((HWND)lParam == pMenu->hCheckBoxGlow) {
                    pMenu->wh.glow = SendMessage(pMenu->hCheckBoxGlow, BM_GETCHECK, 0, 0) == BST_CHECKED;
                }
                else if ((HWND)lParam == pMenu->hCheckBoxFOV) {
                    pMenu->fov.enabled = SendMessage(pMenu->hCheckBoxFOV, BM_GETCHECK, 0, 0) == BST_CHECKED;
                }
                else if ((HWND)lParam == pMenu->hCheckBoxVM) {
                    pMenu->vm.enabled = SendMessage(pMenu->hCheckBoxVM, BM_GETCHECK, 0, 0) == BST_CHECKED;
                }
                else if ((HWND)lParam == pMenu->hButtonColorGlow) {
                    CHOOSECOLOR cc = { sizeof(CHOOSECOLOR) };
                    cc.hwndOwner = hwnd;
                    static COLORREF custColors[16] = { 0 };
                    cc.lpCustColors = custColors;
                    cc.rgbResult = pMenu->glowColor;
                    cc.Flags = CC_RGBINIT | CC_FULLOPEN;
                    
                    if (ChooseColor(&cc)) {
                        pMenu->glowColor = cc.rgbResult;
                        pMenu->wh.glowSettings.r = GetRValue(cc.rgbResult) / 255.0f;
                        pMenu->wh.glowSettings.g = GetGValue(cc.rgbResult) / 255.0f;
                        pMenu->wh.glowSettings.b = GetBValue(cc.rgbResult) / 255.0f;
                    }
                }
            }
            break;
        }
        
        case WM_HSCROLL: {
            if (!pMenu) break;
            
            // FOV слайдер
            if ((HWND)lParam == pMenu->hSliderFOV) {
                int pos = SendMessage(pMenu->hSliderFOV, TBM_GETPOS, 0, 0);
                pMenu->fov.value = (float)pos;
                
                // Обновляем текст
                wchar_t text[64];
                swprintf(text, 64, L"Угол обзора: %d", pos);
                SetWindowText(pMenu->hStaticFOV, text);
            }
            // Viewmodel X
            else if ((HWND)lParam == pMenu->hSliderVMX) {
                int pos = SendMessage(pMenu->hSliderVMX, TBM_GETPOS, 0, 0);
                pMenu->vm.x = (float)pos / 10.0f;
                
                wchar_t text[64];
                swprintf(text, 64, L"X позиция: %.1f", pMenu->vm.x);
                SetWindowText(pMenu->hStaticVMX, text);
            }
            // Viewmodel Y
            else if ((HWND)lParam == pMenu->hSliderVMY) {
                int pos = SendMessage(pMenu->hSliderVMY, TBM_GETPOS, 0, 0);
                pMenu->vm.y = (float)pos / 10.0f;
                
                wchar_t text[64];
                swprintf(text, 64, L"Y позиция: %.1f", pMenu->vm.y);
                SetWindowText(pMenu->hStaticVMY, text);
            }
            // Viewmodel Z
            else if ((HWND)lParam == pMenu->hSliderVMZ) {
                int pos = SendMessage(pMenu->hSliderVMZ, TBM_GETPOS, 0, 0);
                pMenu->vm.z = (float)pos / 10.0f;
                
                wchar_t text[64];
                swprintf(text, 64, L"Z позиция: %.1f", pMenu->vm.z);
                SetWindowText(pMenu->hStaticVMZ, text);
            }
            // Viewmodel FOV
            else if ((HWND)lParam == pMenu->hSliderVMFOV) {
                int pos = SendMessage(pMenu->hSliderVMFOV, TBM_GETPOS, 0, 0);
                pMenu->vm.fov = (float)pos;
                
                wchar_t text[64];
                swprintf(text, 64, L"FOV рук: %d", pos);
                SetWindowText(pMenu->hStaticVMFOV, text);
            }
            break;
        }
        
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

void Menu::Create() {
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = L"CS2CheatMenu";
    wc.hbrBackground = CreateSolidBrush(RGB(45, 45, 45));
    
    RegisterClass(&wc);
    
    hwnd = CreateWindowEx(
        0, L"CS2CheatMenu", L"CS2 External Cheat 2026",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        100, 100, 500, 550,
        NULL, NULL, wc.hInstance, this
    );
    
    // ========== WALLHACK GROUP ==========
    CreateWindow(L"BUTTON", L"WALLHACK",
        WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
        10, 10, 465, 120, hwnd, NULL, wc.hInstance, NULL);
    
    // Чекбокс Glow
    hCheckBoxGlow = CreateWindow(L"BUTTON", L"Glow (свечение сквозь стены)",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        20, 35, 200, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hCheckBoxGlow, BM_SETCHECK, BST_CHECKED, 0);
    
    // Кнопка выбора цвета
    CreateWindow(L"STATIC", L"Цвет свечения:",
        WS_VISIBLE | WS_CHILD,
        20, 70, 100, 20, hwnd, NULL, wc.hInstance, NULL);
    
    hButtonColorGlow = CreateWindow(L"BUTTON", L"Выбрать цвет",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        130, 65, 120, 25, hwnd, NULL, wc.hInstance, NULL);
    
    // ========== FOV GROUP ==========
    CreateWindow(L"BUTTON", L"FOV (Угол обзора)",
        WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
        10, 140, 465, 90, hwnd, NULL, wc.hInstance, NULL);
    
    // Чекбокс FOV
    hCheckBoxFOV = CreateWindow(L"BUTTON", L"Включить",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        20, 165, 100, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hCheckBoxFOV, BM_SETCHECK, BST_CHECKED, 0);
    
    // Текст FOV
    hStaticFOV = CreateWindow(L"STATIC", L"Угол обзора: 90",
        WS_VISIBLE | WS_CHILD,
        130, 170, 120, 20, hwnd, NULL, wc.hInstance, NULL);
    
    // Слайдер FOV
    hSliderFOV = CreateWindow(TRACKBAR_CLASS, L"",
        WS_VISIBLE | WS_CHILD | TBS_HORZ | TBS_AUTOTICKS,
        250, 170, 200, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hSliderFOV, TBM_SETRANGE, TRUE, MAKELONG(10, 150));
    SendMessage(hSliderFOV, TBM_SETPOS, TRUE, 90);
    SendMessage(hSliderFOV, TBM_SETTICFREQ, 10, 0);
    
    // ========== VIEWMODEL GROUP ==========
    CreateWindow(L"BUTTON", L"VIEWMODEL (Позиция рук)",
        WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
        10, 240, 465, 200, hwnd, NULL, wc.hInstance, NULL);
    
    // Чекбокс Viewmodel
    hCheckBoxVM = CreateWindow(L"BUTTON", L"Включить",
        WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
        20, 265, 100, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hCheckBoxVM, BM_SETCHECK, BST_CHECKED, 0);
    
    // X позиция
    hStaticVMX = CreateWindow(L"STATIC", L"X позиция: 0.0",
        WS_VISIBLE | WS_CHILD,
        20, 300, 100, 20, hwnd, NULL, wc.hInstance, NULL);
    hSliderVMX = CreateWindow(TRACKBAR_CLASS, L"",
        WS_VISIBLE | WS_CHILD | TBS_HORZ,
        130, 300, 200, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hSliderVMX, TBM_SETRANGE, TRUE, MAKELONG(-50, 50));
    SendMessage(hSliderVMX, TBM_SETPOS, TRUE, 0);
    
    // Y позиция
    hStaticVMY = CreateWindow(L"STATIC", L"Y позиция: 0.0",
        WS_VISIBLE | WS_CHILD,
        20, 330, 100, 20, hwnd, NULL, wc.hInstance, NULL);
    hSliderVMY = CreateWindow(TRACKBAR_CLASS, L"",
        WS_VISIBLE | WS_CHILD | TBS_HORZ,
        130, 330, 200, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hSliderVMY, TBM_SETRANGE, TRUE, MAKELONG(-50, 50));
    SendMessage(hSliderVMY, TBM_SETPOS, TRUE, 0);
    
    // Z позиция
    hStaticVMZ = CreateWindow(L"STATIC", L"Z позиция: 0.0",
        WS_VISIBLE | WS_CHILD,
        20, 360, 100, 20, hwnd, NULL, wc.hInstance, NULL);
    hSliderVMZ = CreateWindow(TRACKBAR_CLASS, L"",
        WS_VISIBLE | WS_CHILD | TBS_HORZ,
        130, 360, 200, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hSliderVMZ, TBM_SETRANGE, TRUE, MAKELONG(-50, 50));
    SendMessage(hSliderVMZ, TBM_SETPOS, TRUE, 0);
    
    // FOV рук
    hStaticVMFOV = CreateWindow(L"STATIC", L"FOV рук: 68",
        WS_VISIBLE | WS_CHILD,
        20, 390, 100, 20, hwnd, NULL, wc.hInstance, NULL);
    hSliderVMFOV = CreateWindow(TRACKBAR_CLASS, L"",
        WS_VISIBLE | WS_CHILD | TBS_HORZ,
        130, 390, 200, 25, hwnd, NULL, wc.hInstance, NULL);
    SendMessage(hSliderVMFOV, TBM_SETRANGE, TRUE, MAKELONG(50, 120));
    SendMessage(hSliderVMFOV, TBM_SETPOS, TRUE, 68);
    
    // ========== СТАТУС ==========
    CreateWindow(L"STATIC", L"STATUS: INSERT - показать/скрыть",
        WS_VISIBLE | WS_CHILD,
        10, 470, 400, 20, hwnd, NULL, wc.hInstance, NULL);
    
    ShowWindow(hwnd, SW_SHOW);
}

void Menu::Toggle() {
    isVisible = !isVisible;
    ShowWindow(hwnd, isVisible ? SW_SHOW : SW_HIDE);
}

void Menu::UpdateFeatures() {
    features->SetFOV(fov);
    features->SetViewModel(vm);
    features->RunWallhack(wh);
}

void Menu::ProcessMessages() {
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}