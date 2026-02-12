#include <windows.h>
#include <iostream>
#include <thread>
#include <chrono>

#include "memory.h"
#include "features.h"
#include "menu.h"

// Глобальные указатели
Features* g_features = nullptr;
Menu* g_menu = nullptr;

// Хук клавиатуры
HHOOK g_keyboardHook = NULL;

LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && wParam == WM_KEYDOWN) {
        KBDLLHOOKSTRUCT* kbd = (KBDLLHOOKSTRUCT*)lParam;
        if (kbd->vkCode == VK_INSERT) {  // INSERT клавиша
            if (g_menu) {
                g_menu->Toggle();
            }
        }
    }
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

int main() {
    // Создаем консоль для отладки
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
    
    SetConsoleTitle(L"CS2 Cheat Debug");
    std::cout << "Запуск чита CS2..." << std::endl;
    
    // 1. Получаем процесс CS2
    DWORD pid = VARS::GetProcess(L"cs2.exe");
    if (!pid) {
        std::cout << "ОШИБКА: CS2 не запущена!" << std::endl;
        system("pause");
        return 1;
    }
    std::cout << "CS2 PID: " << pid << std::endl;
    
    // 2. Открываем процесс
    VARS::processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (!VARS::processHandle) {
        std::cout << "ОШИБКА: Не удалось открыть процесс!" << std::endl;
        system("pause");
        return 1;
    }
    std::cout << "Процесс открыт" << std::endl;
    
    // 3. Получаем базовый адрес client.dll
    VARS::baseAddress = VARS::GetModuleBaseAddress(pid, L"client.dll");
    if (!VARS::baseAddress) {
        std::cout << "ОШИБКА: Не удалось получить client.dll!" << std::endl;
        system("pause");
        return 1;
    }
    std::cout << "client.dll: 0x" << std::hex << VARS::baseAddress << std::dec << std::endl;
    
    // 4. Инициализируем фичи
    Features features(VARS::processHandle, VARS::baseAddress);
    g_features = &features;
    
    // 5. Создаем меню
    Menu menu(&features);
    g_menu = &menu;
    menu.Create();
    
    // 6. Устанавливаем глобальный хук клавиатуры
    g_keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandle(NULL), 0);
    
    std::cout << "\n=== ЧИТ ЗАПУЩЕН ===" << std::endl;
    std::cout << "INSERT - показать/скрыть меню" << std::endl;
    std::cout << "Закрой консоль для выхода\n" << std::endl;
    
    // 7. Главный цикл
    while (true) {
        // Обработка сообщений меню
        menu.ProcessMessages();
        
        // Применяем настройки, если меню видимо
        if (menu.IsVisible()) {
            menu.UpdateFeatures();
        }
        
        // Не нагружаем процессор
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    // Cleanup
    UnhookWindowsHookEx(g_keyboardHook);
    CloseHandle(VARS::processHandle);
    fclose(f);
    FreeConsole();
    
    return 0;
}