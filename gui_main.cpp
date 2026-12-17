#define UNICODE
#define _UNICODE
#include <windows.h>
#include <string>
#include <vector>
#include <sstream>

struct Tolov {
    std::wstring nomi;
    long long summa;
    bool tolangan;
};

static std::vector<Tolov> g_tolovlar;
static HWND hEditNomi, hEditSumma, hEditRaqam, hListBox, hLblHisobot, hLblHolat;

enum ControlIds {
    ID_BTN_QOSH = 101,
    ID_BTN_BELGILASH = 102,
    ID_BTN_HISOBOT = 103
};

void holatYoz(const std::wstring& matn) {
    SetWindowTextW(hLblHolat, matn.c_str());
}

void hisobotniYangila() {
    long long tolangan = 0;
    long long qarz = 0;
    for (const auto& t : g_tolovlar) {
        if (t.tolangan) tolangan += t.summa;
        else qarz += t.summa;
    }
    std::wstringstream ss;
    ss << L"To'langan: " << tolangan << L" so'm   |   Qarz (kutilmoqda): " << qarz << L" so'm";
    SetWindowTextW(hLblHisobot, ss.str().c_str());
}

void royxatniYangila() {
    SendMessageW(hListBox, LB_RESETCONTENT, 0, 0);
    if (g_tolovlar.empty()) {
        SendMessageW(hListBox, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"To'lovlar yo'q"));
        hisobotniYangila();
        return;
    }
    for (size_t i = 0; i < g_tolovlar.size(); ++i) {
        std::wstringstream ss;
        ss << (i + 1) << L". " << g_tolovlar[i].nomi << L" - " << g_tolovlar[i].summa << L" so'm "
           << (g_tolovlar[i].tolangan ? L"[TO'LANGAN]" : L"[KUTILMOQDA]");
        SendMessageW(hListBox, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(ss.str().c_str()));
    }
    hisobotniYangila();
}

std::wstring oynaMatniniOl(HWND hWnd) {
    int len = GetWindowTextLengthW(hWnd);
    std::wstring buf(len + 1, L'\0');
    GetWindowTextW(hWnd, &buf[0], len + 1);
    buf.resize(len);
    size_t a = buf.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = buf.find_last_not_of(L" \t\r\n");
    return buf.substr(a, b - a + 1);
}

bool butunSonOqish(const std::wstring& s, long long& natija) {
    if (s.empty()) return false;
    try {
        size_t idx = 0;
        natija = std::stoll(s, &idx, 10);
        return idx == s.size();
    } catch (...) {
        return false;
    }
}

void tolovQosh() {
    std::wstring nomi = oynaMatniniOl(hEditNomi);
    std::wstring summaStr = oynaMatniniOl(hEditSumma);
    long long summa = 0;

    if (nomi.empty()) {
        holatYoz(L"Xato: To'lov nomini kiriting!");
        return;
    }
    if (!butunSonOqish(summaStr, summa) || summa <= 0) {
        holatYoz(L"Xato: Son kiriting!");
        return;
    }

    g_tolovlar.push_back({nomi, summa, false});
    SetWindowTextW(hEditNomi, L"");
    SetWindowTextW(hEditSumma, L"");
    royxatniYangila();

    std::wstringstream ss;
    ss << L"To'lov qo'shildi (raqami: " << g_tolovlar.size() << L").";
    holatYoz(ss.str());
}

void tolovBelgilash() {
    std::wstring raqamStr = oynaMatniniOl(hEditRaqam);
    long long raqam = 0;

    if (!butunSonOqish(raqamStr, raqam)) {
        holatYoz(L"Xato: Son kiriting!");
        return;
    }
    if (raqam < 1 || raqam > static_cast<long long>(g_tolovlar.size())) {
        holatYoz(L"Xato: Bunday to'lov raqami yo'q!");
        return;
    }

    size_t idx = static_cast<size_t>(raqam - 1);
    if (g_tolovlar[idx].tolangan) {
        holatYoz(L"Xato: Bu to'lov allaqachon to'langan!");
        return;
    }

    g_tolovlar[idx].tolangan = true;
    SetWindowTextW(hEditRaqam, L"");
    royxatniYangila();
    holatYoz(L"To'langan deb belgilandi.");
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            CreateWindowW(L"STATIC", L"Nomi:", WS_CHILD | WS_VISIBLE, 20, 20, 60, 24, hwnd, nullptr, nullptr, nullptr);
            hEditNomi = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                                      85, 18, 180, 26, hwnd, nullptr, nullptr, nullptr);

            CreateWindowW(L"STATIC", L"Summa:", WS_CHILD | WS_VISIBLE, 280, 20, 65, 24, hwnd, nullptr, nullptr, nullptr);
            hEditSumma = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                                       350, 18, 130, 26, hwnd, nullptr, nullptr, nullptr);

            CreateWindowW(L"BUTTON", L"1. Qo'shish", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                          495, 18, 125, 28, hwnd, reinterpret_cast<HMENU>(ID_BTN_QOSH), nullptr, nullptr);

            hListBox = CreateWindowW(L"LISTBOX", L"",
                                     WS_CHILD | WS_VISIBLE | WS_BORDER | LBS_NOTIFY | WS_VSCROLL,
                                     20, 60, 600, 210, hwnd, nullptr, nullptr, nullptr);

            CreateWindowW(L"STATIC", L"Raqam (1..):", WS_CHILD | WS_VISIBLE, 20, 285, 95, 24, hwnd, nullptr, nullptr, nullptr);
            hEditRaqam = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
                                       120, 283, 80, 26, hwnd, nullptr, nullptr, nullptr);

            CreateWindowW(L"BUTTON", L"3. To'landi deb belgilash", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                          215, 283, 210, 28, hwnd, reinterpret_cast<HMENU>(ID_BTN_BELGILASH), nullptr, nullptr);

            CreateWindowW(L"BUTTON", L"4. Hisobot", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                          440, 283, 180, 28, hwnd, reinterpret_cast<HMENU>(ID_BTN_HISOBOT), nullptr, nullptr);

            hLblHisobot = CreateWindowW(L"STATIC", L"To'langan: 0 so'm   |   Qarz (kutilmoqda): 0 so'm",
                                       WS_CHILD | WS_VISIBLE, 20, 325, 600, 24, hwnd, nullptr, nullptr, nullptr);

            hLblHolat = CreateWindowW(L"STATIC", L"Tayyor.", WS_CHILD | WS_VISIBLE,
                                     20, 355, 600, 24, hwnd, nullptr, nullptr, nullptr);

            royxatniYangila();
            break;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == ID_BTN_QOSH) {
                tolovQosh();
            } else if (id == ID_BTN_BELGILASH) {
                tolovBelgilash();
            } else if (id == ID_BTN_HISOBOT) {
                hisobotniYangila();
                holatYoz(L"Hisobot yangilandi.");
            }
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"TolovlarKuzatuviGUI";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"To'lovlar kuzatuvi",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 655, 430,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
