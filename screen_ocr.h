/* Black outline masks sampled from the supplied 1920x1080 HUD. */
static const unsigned short masks[10][19] = {
    {1016,1804,1542,3074,3171,2275,2289,2225,2225,2225,2225,2225,2289,2291,3299,3074,1542,1804,1016},
    {248,408,1800,1544,3080,3080,3464,1928,392,392,392,408,408,408,408,408,408,408,248},
    {1020,1806,1030,3075,2147,2273,2273,2531,4067,454,902,1804,1592,3198,2175,2051,2051,2051,4095},
    {3064,3596,3078,2050,2275,2275,2531,4066,774,774,1987,4067,435,2467,2275,2051,3078,3596,1016},
    {62,99,67,195,387,899,771,1571,1571,3171,3299,2275,2048,2048,4067,4067,99,99,62},
    {2046,3075,3075,3075,3327,2302,2300,2054,2051,2147,2289,4017,4017,2225,2275,3075,3078,1806,1020},
    {1020,1806,1030,3074,2147,2275,2303,2054,2050,67,227,2227,2225,2291,2275,3074,3078,1804,1016},
    {4094,2051,2051,2051,4067,4066,66,70,196,132,140,392,392,280,784,816,560,544,992},
    {2040,3596,3078,2050,2274,2467,2531,2242,2054,2054,2243,483,435,435,483,2051,2054,3596,2040},
    {1020,1804,1030,3075,2145,2289,2193,2193,2289,2145,3073,1537,4081,2289,2275,3074,1030,1804,1016},
};

#define HUD_W 216
#define HUD_H 190

/* The neutral gradient inside each digit survives dark scenery. */
static const unsigned short ink[10][19] = {
    {0,240,504,1020,924,1804,1806,1806,1806,1806,1806,1806,1806,1804,796,1020,504,240,0},
    {0,96,240,496,1008,1008,624,112,96,96,96,96,96,96,96,96,96,96,0},
    {0,240,1016,1020,1948,1820,1820,1564,28,56,120,240,448,896,1792,2044,2044,2044,0},
    {0,496,1016,2044,1820,1820,1564,28,248,248,60,28,3596,1548,1820,2044,1016,496,0},
    {0,28,60,60,124,124,252,476,476,924,796,1820,2047,2047,28,28,28,28,0},
    {0,1020,1020,1020,768,1792,1792,2040,2044,1948,1806,14,14,1806,1820,1020,1016,240,0},
    {0,240,1016,1020,1948,1820,1792,2040,2044,1948,1820,1804,1806,1804,1820,1020,1016,240,0},
    {0,2044,2044,2044,28,28,60,56,56,48,112,112,96,224,224,192,448,384,0},
    {0,496,1016,2044,1820,1564,1564,1852,2040,2040,1852,3612,3596,3596,3612,2044,2040,480,0},
    {0,240,1016,1020,1950,1806,1806,1806,1806,1950,1022,510,14,1804,796,1020,504,240,0},
};

static int ink_digit(const DWORD *pixels, int x, int y) {
    int scores[10];
    for (int d=0; d<10; ++d) scores[d]=229;
    for (int dy=-1; dy<=1; ++dy) {
        for (int dx=-2; dx<=2; ++dx) {
            unsigned rows[19]={0};
            for (int j=0; j<19; ++j) {
                for (int k=-11; k<=11; k+=2) {
                    DWORD p=pixels[(y+dy-18+2*j)*HUD_W+x+dx+k];
                    int r=GetBValue(p), g=GetGValue(p), b=GetRValue(p);
                    rows[j]=rows[j]*2+(r>62 && abs(r-b)<18 && abs(r-g)<18);
                }
            }
            for (int d=0; d<10; ++d) {
                int score=0;
                for (int j=0; j<19 && score<scores[d]; ++j) {
                    unsigned bits=rows[j]^ink[d][j];
                    while (bits) { bits &= bits-1; ++score; }
                }
                scores[d]=min(scores[d],score);
            }
        }
    }
    int best=0;
    for (int d=1; d<10; ++d) if (scores[d]<scores[best]) best=d;
    if (scores[best]>29) return -1;
    for (int d=0; d<10; ++d)
        if (d!=best && scores[d]<scores[best]+6) return -1;
    return best;
}

static int hud_digit(const DWORD *pixels, int x, int y) {
    int best = 31, result = -1;
    const int dy[] = {0,-1,1,-2,2};
    for (int v = 0; v < 5 && best > 12; ++v)
    for (int shift = -2; shift <= 2; ++shift) {
        unsigned rows[19] = {0};
        for (int j = 0; j < 19; ++j) {
            for (int k = -11; k <= 11; k += 2) {
                DWORD p = pixels[(y+dy[v]-18+2*j)*HUD_W+x+k+shift];
                int dark = GetRValue(p)<55 && GetGValue(p)<55 && GetBValue(p)<55;
                rows[j] = rows[j]*2 + dark;
            }
        }
        for (int d = 0; d < 10; ++d) {
            int score = 0;
            for (int j = 0; j < 19 && score < best; ++j) {
                unsigned bits = rows[j] ^ masks[d][j];
                while (bits) {
                    bits &= bits-1;
                    ++score;
                }
            }
            if (score < best) {
                best = score;
                result = d;
            }
        }
    }
    return result >= 0 ? result : ink_digit(pixels,x,y);
}

static bool decode_hud(const DWORD *pixels, int *level, int *frames) {
    const int centers[] = {18,44,88,114,159,185};
    int time = 0, lv = 0;
    for (int i = 0; i < 6; ++i) {
        int d = hud_digit(pixels, centers[i], 164);
        if (d < 0 || (i == 2 && d > 5)) return false;
        time = time*10+d;
    }
    for (int i = 0, place = 1; i < 4; ++i, place *= 10) {
        int d = hud_digit(pixels, 180-26*i, 24);
        if (d < 0) {
            if (!i) return false;
            break;
        }
        lv += d*place;
    }
    *level = lv;
    *frames = time/10000*3600 + time/100%100*60 + (time%100*60+50)/100;
    return true;
}

static int menuCandidate = -1;
static ULONGLONG menuSeen;

/* Sample the highlighted title and the small version number underneath. */
static int menu_choice(const DWORD *p) {
    int yellow = 0, white = 0;
    for (int y = 0; y < 40; ++y)
        for (int x = 0; x < HUD_W; ++x) {
            DWORD c = p[y*HUD_W+x];
            int r = GetBValue(c), g = GetGValue(c), b = GetRValue(c);
            yellow += r > 190 && g > 160 && r-b > 65;
            white += r > 170 && g > 170 && b > 170 && abs(r-b)<35;
        }
    int asuka = 0, master = 0, selectedAsuka = 0;
    for (int y = 94; y < 134; ++y)
        for (int x = 15; x < 195; ++x) {
            DWORD c = p[y*HUD_W+x];
            asuka += GetRValue(c)>145 && GetGValue(c)>145 && GetBValue(c)>145;
            selectedAsuka += GetGValue(c)>160 && GetBValue(c)-GetRValue(c)>65;
        }
    for (int y = 186; y < 226; ++y)
        for (int x = 0; x < HUD_W; ++x) {
            DWORD c = p[y*HUD_W+x];
            master += GetGValue(c)>160 && GetBValue(c)-GetRValue(c)>65;
        }
    if (white > 450 && selectedAsuka > 450 && master < 200) return 5;
    if (white > 450 && master > 450 && asuka > 350) return 1;
    if (white > 450 && asuka > 350 && yellow < 200 && master < 200 && selectedAsuka < 200) return 0;
    if (yellow < 450 || asuka < 350 || master > 200 || selectedAsuka > 200) return -1;
    int count = 0, left = 20, right = -1, bottom = 0, middleLeft = 0;
    for (int y = 0; y < 22; ++y)
        for (int x = 0; x < 14; ++x) {
            DWORD c = p[(52+y)*HUD_W+202+x];
            if (GetBValue(c)<105 || GetGValue(c)<45) continue;
            ++count;
            left = min(left,x);
            right = max(right,x);
            if (y >= 18 && x < 8) ++bottom;
            if (y >= 9 && y <= 13 && x < 5) ++middleLeft;
        }
    if (count < 8) return 9;
    if (count < 28) return 0;
    if (right-left <= 9) return 15;
    if (middleLeft >= 6) return 18;
    return bottom >= 9 ? 16 : 17;
}

static HWND gameWindow;
static DWORD gamePid;

static BOOL CALLBACK find_game_window(HWND hwnd, LPARAM unused) {
    DWORD owner = 0;
    RECT r;
    (void)unused;
    GetWindowThreadProcessId(hwnd, &owner);
    if (owner == gamePid && IsWindowVisible(hwnd) && GetClientRect(hwnd,&r)
        && r.right >= 640 && r.bottom >= 360) {
        gameWindow = hwnd;
        return FALSE;
    }
    return TRUE;
}

static bool capture_hud(int *level, int *frames) {
    static ULONGLONG retry;
    POINT origin = {0,0};
    RECT r;
    if (!IsWindowVisible(gameWindow)) {
        copy_status_text(L"OCR: TGM4 window not found");
        if (GetTickCount64() < retry) return false;
        retry = GetTickCount64()+500;
        gameWindow = NULL;
        gamePid = find_process_id(TARGET_PROCESS_NAME);
        if (gamePid) EnumWindows(find_game_window,0);
        if (!gameWindow) return false;
    }
    if (IsIconic(gameWindow)) {
        copy_status_text(L"OCR: restore minimized TGM4");
        return false;
    }
    copy_status_text(L"OCR: screen capture failed");
    if (!GetClientRect(gameWindow,&r) || !ClientToScreen(gameWindow,&origin)) return false;
    int w = min(r.right, r.bottom*16/9), h = w*9/16;
    if (w < 640) return false;
    HDC src = GetDC(NULL);
    if (!src) return false;
    HDC dc = CreateCompatibleDC(src);
    BITMAPINFO info = {0};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = HUD_W;
    info.bmiHeader.biHeight = -230;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void *pixels = NULL;
    HBITMAP bmp = CreateDIBSection(src, &info, DIB_RGB_COLORS, &pixels, NULL, 0);
    bool ok = false;
    if (dc && bmp) {
        HGDIOBJ old = SelectObject(dc, bmp);
        SetViewportOrgEx(src, -origin.x, -origin.y, NULL);
        const int origins[] = {600,1200,1560};
        for (int i = 0; i < 3 && !ok; ++i) {
            if (StretchBlt(dc,0,0,HUD_W,HUD_H,src,
                    (r.right-w)/2+MulDiv(origins[i],w,1920),
                    (r.bottom-h)/2+MulDiv(794,h,1080),
                    MulDiv(HUD_W,w,1920),MulDiv(HUD_H,h,1080),SRCCOPY)) {
                GdiFlush();
                swprintf(g_app.statusText, ARRAY_COUNT(g_app.statusText),
                    L"OCR: digits not matched (%ldx%ld)", r.right, r.bottom);
                ok = decode_hud(pixels,level,frames);
            }
        }
        if (!ok && g_app.autoScreen) {
            for (int i = 0; i < 3; ++i) {
                if (!StretchBlt(dc,0,0,HUD_W,230,src,
                    (r.right-w)/2+MulDiv(origins[i]-340,w,1920),
                    (r.bottom-h)/2+MulDiv(520,h,1080),
                    MulDiv(HUD_W,w,1920),MulDiv(230,h,1080),SRCCOPY)) continue;
                GdiFlush();
                int value = menu_choice(pixels);
                if (value >= 0) {
                    menuCandidate = value ? find_config_index_for_cursor_value(value) : -1;
                    menuSeen = GetTickCount64();
                    break;
                }
            }
        }
        SelectObject(dc,old);
    }
    if (bmp) DeleteObject(bmp);
    if (dc) DeleteDC(dc);
    ReleaseDC(NULL,src);
    return ok;
}
