// Nombre: Alexis Jeshua
// Ticket: 3
// Actividad: Integracion de base de datos CSV con GUI y testing

#include <windows.h>
#include <tchar.h>
#include <commctrl.h>
#include <ctime>
#include "conexion.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    static HFONT hTitulo;
    static HFONT hBoton;
    static HWND lblTitulo;
    static HWND lblInfo;

    switch (msg) {
    case WM_CREATE:
    {
        hTitulo = CreateFont(
            28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_ONLY_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, TEXT("Segoe UI")
        );

        hBoton = CreateFont(
            18, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE,
            ANSI_CHARSET, OUT_TT_ONLY_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, TEXT("Segoe UI")
        );

        lblTitulo = CreateWindow(
            TEXT("STATIC"),
            TEXT("Sistema de Conteo de Personas"),
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            35, 20, 350, 35,
            hwnd, NULL, NULL, NULL
        );

        lblInfo = CreateWindow(
            TEXT("STATIC"),
            TEXT("Presiona el boton para guardar una deteccion en archivos CSV"),
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 65, 380, 25,
            hwnd, NULL, NULL, NULL
        );

        HWND btn1 = CreateWindow(
            TEXT("Button"), TEXT("Guardar deteccion"),
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            120, 110, 180, 45,
            hwnd, (HMENU)1, NULL, NULL
        );

        HWND btn2 = CreateWindow(
            TEXT("Button"), TEXT("Salir"),
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            120, 170, 180, 45,
            hwnd, (HMENU)2, NULL, NULL
        );

        SendMessage(lblTitulo, WM_SETFONT, (WPARAM)hTitulo, TRUE);
        SendMessage(lblInfo, WM_SETFONT, (WPARAM)hBoton, TRUE);
        SendMessage(btn1, WM_SETFONT, (WPARAM)hBoton, TRUE);
        SendMessage(btn2, WM_SETFONT, (WPARAM)hBoton, TRUE);
        break;
    }

    case WM_COMMAND:
        switch (LOWORD(wp)) {

        case 1:
        {
            time_t t = time(0);
            tm local;
            localtime_s(&local, &t);

            char fecha[11];
            char hora[9];

            strftime(fecha, sizeof(fecha), "%Y-%m-%d", &local);
            strftime(hora, sizeof(hora), "%H:%M:%S", &local);

            int idDeteccion = obtenerSiguienteIdDeteccion();
            int idRegistro = obtenerSiguienteIdRegistro();

            guardarDeteccion(idDeteccion, fecha, hora, 5);
            guardarRegistro(idRegistro, idDeteccion, "Deteccion realizada desde la interfaz grafica");

            leerDetecciones();
            obtenerRegistrosPorDeteccion(idDeteccion);

            SetWindowText(
                lblInfo,
                TEXT("Deteccion guardada correctamente en detecciones.csv y registro.csv")
            );

            MessageBox(
                hwnd,
                TEXT("Los datos se guardaron correctamente en los archivos CSV."),
                TEXT("Proceso completado"),
                MB_OK | MB_ICONINFORMATION
            );
            break;
        }

        case 2:
        {
            if (MessageBox(
                hwnd,
                TEXT("Seguro que quieres salir?"),
                TEXT("Confirmar salida"),
                MB_YESNO | MB_ICONQUESTION
            ) == IDYES) {
                PostQuitMessage(0);
            }
            break;
        }
        }
        break;

    case WM_DESTROY:
        DeleteObject(hTitulo);
        DeleteObject(hBoton);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wp, lp);
    }

    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
    WNDCLASS wc = { 0 };
    wc.hbrBackground = CreateSolidBrush(RGB(240, 248, 255));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = TEXT("MiClaseUniversal");
    wc.lpfnWndProc = WindowProcedure;

    if (!RegisterClass(&wc)) return -1;

    CreateWindow(
        TEXT("MiClaseUniversal"),
        TEXT("Proyecto - Conteo de Personas"),
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_VISIBLE,
        100, 100, 430, 290,
        NULL, NULL, hInst, NULL
    );

    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
