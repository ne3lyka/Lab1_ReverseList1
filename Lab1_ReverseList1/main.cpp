#include <windows.h>
#include <list>

std::list<int> nums;
HWND editBox;
HWND label;

void Update() {
    char buf[500] = "List: ";
    if (nums.empty()) {
        strcat_s(buf, "empty");
    }
    else {
        for (int v : nums) {
            char t[50];
            sprintf_s(t, "%d ", v);
            strcat_s(buf, t);
        }
    }
    SetWindowTextA(label, buf);
}

void Add() {
    char buf[100];
    GetWindowTextA(editBox, buf, 100);
    if (buf[0] != 0) {
        nums.push_back(atoi(buf));
        Update();
        SetWindowTextA(editBox, "");
    }
    SetFocus(editBox);
}

void Reverse() {
    nums.reverse();
    Update();
}

void Clear() {
    nums.clear();
    Update();
    SetWindowTextA(editBox, "");
}

LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE:
        CreateWindowA("STATIC", "Num:", WS_VISIBLE | WS_CHILD, 10, 10, 40, 25, h, 0, 0, 0);
        editBox = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER, 60, 10, 80, 25, h, 0, 0, 0);
        CreateWindowA("BUTTON", "Add", WS_VISIBLE | WS_CHILD, 10, 50, 60, 30, h, (HMENU)1, 0, 0);
        CreateWindowA("BUTTON", "Rev", WS_VISIBLE | WS_CHILD, 80, 50, 60, 30, h, (HMENU)2, 0, 0);
        CreateWindowA("BUTTON", "Clr", WS_VISIBLE | WS_CHILD, 150, 50, 60, 30, h, (HMENU)3, 0, 0);
        label = CreateWindowA("STATIC", "List: empty", WS_VISIBLE | WS_CHILD, 10, 100, 300, 100, h, 0, 0, 0);
        SetFocus(editBox);
        break;
    case WM_COMMAND:
        if (LOWORD(w) == 1) Add();
        if (LOWORD(w) == 2) Reverse();
        if (LOWORD(w) == 3) Clear();
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcA(h, m, w, l);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE h, HINSTANCE, LPSTR, int s) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = h;
    wc.lpszClassName = "WClass";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    // Убрали проблемную строку wc.hCursor
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("WClass", "Reverse List", WS_OVERLAPPEDWINDOW, 200, 200, 350, 250, 0, 0, h, 0);
    ShowWindow(hwnd, s);

    MSG msg;
    while (GetMessageA(&msg, 0, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return msg.wParam;
}