// Simple Win32 GUI calculator
#include <windows.h>
#include <string>
#include <sstream>
#include "src/calculator.h"

static constexpr int ID_DISPLAY = 1001;
static constexpr int ID_BTN_START = 2000; // buttons will be assigned ids incrementally

static std::string expr; // current expression shown in display
static double memory_val = 0.0;

void set_display_text(HWND hDlg, const std::string &s) {
    SetWindowTextA(GetDlgItem(hDlg, ID_DISPLAY), s.c_str());
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_DISPLAY) return 0;
        if (id >= ID_BTN_START && id < ID_BTN_START + 100) {
            int idx = id - ID_BTN_START;
            // id mapping below is defined in WinMain when creating buttons
            // we use WM_USER + idx to carry the char code in lParam
            char ch = (char)SendMessageA(GetDlgItem(hWnd, id), WM_GETTEXTLENGTH, 0, 0);
            // Not used — we'll map by control text instead
            char text[32]; GetWindowTextA(GetDlgItem(hWnd, id), text, (int)sizeof(text));
            std::string t(text);
            if (t == "=") {
                double val = 0.0;
                if (Calculator::evaluate(expr, val)) {
                    std::ostringstream ss; ss<< val;
                    expr = ss.str();
                    set_display_text(hWnd, expr);
                } else {
                    set_display_text(hWnd, "ERROR");
                    expr.clear();
                }
            } else if (t == "C") {
                expr.clear(); set_display_text(hWnd, "");
            } else if (t == "←") {
                if (!expr.empty()) expr.pop_back(); set_display_text(hWnd, expr);
            } else if (t == "M+") { double v=0.0; if (Calculator::evaluate(expr, v)) memory_val += v; }
            else if (t == "M-") { double v=0.0; if (Calculator::evaluate(expr, v)) memory_val -= v; }
            else if (t == "MR") { std::ostringstream ss; ss<<memory_val; expr = ss.str(); set_display_text(hWnd, expr);} 
            else if (t == "MC") { memory_val = 0.0; }
            else { expr += t; set_display_text(hWnd, expr); }
            return 0;
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const char CLASS_NAME[]  = "CobaCalcClass";

    WNDCLASS wc = { };
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hWnd = CreateWindowEx(
        0,                              // Optional window styles.
        CLASS_NAME,                     // Window class
        "C++ GUI Calculator",          // Window text
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,            // Window style (fixed size)
        CW_USEDEFAULT, CW_USEDEFAULT, 320, 420,
        NULL,       // Parent window
        NULL,       // Menu
        hInstance,  // Instance handle
        NULL        // Additional application data
    );

    if (hWnd == NULL) return 0;

    // create a display (readonly edit control)
    HWND hDisplay = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
        WS_CHILD | WS_VISIBLE | ES_RIGHT | ES_READONLY,
        10, 10, 300, 50, hWnd, (HMENU)ID_DISPLAY, hInstance, NULL);

    // font
    HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    SendMessage(hDisplay, WM_SETFONT, (WPARAM)hFont, TRUE);

    // buttons layout rows
    const char* labels[] = {
        "MC","MR","M+","M-",
        "C","(",")","←",
        "7","8","9","/",
        "4","5","6","*",
        "1","2","3","-",
        "0",".","=","+"
    };

    int x = 10, y = 70, w = 70, h = 50, gap = 8;
    int id = ID_BTN_START;
    for (int r=0;r<6;r++){
        x = 10;
        for (int c=0;c<4;c++){
            int idx = r*4 + c;
            HWND hb = CreateWindowA("BUTTON", labels[idx],
                WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                x, y, w, h, hWnd, (HMENU)(id), hInstance, NULL);
            SendMessageA(hb, WM_SETFONT, (WPARAM)hFont, TRUE);
            id++;
            x += w + gap;
        }
        y += h + gap;
    }

    ShowWindow(hWnd, nCmdShow);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
