#include <windows.h>
// esto es para que el texto no se rompa
#include <tchar.h> 
#include <commctrl.h>

// Activamos los estilos visuales modernos
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static HFONT hFont;

    switch (msg) {
    case WM_CREATE:
    {
        // Creamos una fuente moderna (Segoe UI)
        hFont = CreateFont(18, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, ANSI_CHARSET,
            OUT_TT_ONLY_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, TEXT("Segoe UI"));

        // BOTÓN 1: Saludar
        HWND btn1 = CreateWindow(TEXT("Button"), TEXT("Saludar"),
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            125, 60, 150, 40,
            hwnd, (HMENU)1, NULL, NULL);

        // BOTÓN 2: Salir
        HWND btn2 = CreateWindow(TEXT("Button"), TEXT("Salir"),
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            125, 120, 150, 40,
            hwnd, (HMENU)2, NULL, NULL);

        // Aplicamos la fuente a los dos botones
        SendMessage(btn1, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(btn2, WM_SETFONT, (WPARAM)hFont, TRUE);
        break;
    }

    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 1:
            MessageBox(hwnd, TEXT("Haz entrado a la ventana de Gui"), TEXT("Perfecto"), MB_OK | MB_ICONINFORMATION);
            break;
        case 2:
            // Pregunta antes de cerrar
            if (MessageBox(hwnd, TEXT("¿Seguro que quieres salir?"), TEXT("Confirmar"), MB_YESNO | MB_ICONQUESTION) == IDYES) {
                PostQuitMessage(0);
            }
            break;
        }
        break;

    case WM_DESTROY:
        DeleteObject(hFont);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}

//donde empieza todo
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {

    WNDCLASS wc = { 0 };
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = TEXT("Miclaseuniversal");
    wc.lpfnWndProc = WindowProcedure;

    if (!RegisterClass(&wc)) return -1;

    // configuracion de la ventana
    CreateWindow(TEXT("Miclaseuniversal"), TEXT("Mi aplicacion Gui"),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE,
        100, 100, 420, 250,
        NULL, NULL, hInst, NULL);

    // este bucle es para que la ventana no se cierre al segundo
    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}