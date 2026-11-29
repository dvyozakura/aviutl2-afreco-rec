// アフレコ録音 for AviUtl ExEdit2 (汎用プラグイン .aux2)
// 録音開始と同時にプレビュー再生し、停止すると録音した音声を開始位置に配置する。
// CRT不使用 (freestanding) / Win32 API のみ。

typedef unsigned long DWORD;
typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef long LONG;
typedef wchar_t WCHAR;
typedef const WCHAR* LPCWSTR;
typedef WCHAR* LPWSTR;
typedef const char* LPCSTR;
typedef void* HANDLE;
typedef void* HWND;
typedef void* HINSTANCE;
typedef void* HDC;
typedef void* HBRUSH;
typedef void* HGDIOBJ;
typedef void* HWAVEIN;
typedef unsigned long long UINT_PTR, ULONG_PTR, WPARAM, DWORD_PTR, SIZE_T;
typedef long long LONG_PTR, LPARAM, LRESULT, INT64;

#define IMP extern "C" __declspec(dllimport)

struct RECT { LONG left, top, right, bottom; };
struct SYSTEMTIME { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; };
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
struct WNDCLASSEXW {
	UINT cbSize; UINT style; WNDPROC lpfnWndProc; int cbClsExtra; int cbWndExtra;
	HINSTANCE hInstance; HANDLE hIcon; HANDLE hCursor; HBRUSH hbrBackground;
	LPCWSTR lpszMenuName; LPCWSTR lpszClassName; HANDLE hIconSm;
};
struct PAINTSTRUCT { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32]; };
struct KEYBDINPUT { WORD wVk; WORD wScan; DWORD dwFlags; DWORD time; ULONG_PTR dwExtraInfo; };
struct INPUT { DWORD type; union { KEYBDINPUT ki; BYTE pad[32]; }; };
struct WAVEFORMATEX { WORD wFormatTag; WORD nChannels; DWORD nSamplesPerSec; DWORD nAvgBytesPerSec; WORD nBlockAlign; WORD wBitsPerSample; WORD cbSize; };
struct WAVEHDR { char* lpData; DWORD dwBufferLength; DWORD dwBytesRecorded; DWORD_PTR dwUser; DWORD dwFlags; DWORD dwLoops; WAVEHDR* lpNext; DWORD_PTR reserved; };
struct BROWSEINFOW { HWND hwndOwner; void* pidlRoot; LPWSTR pszDisplayName; LPCWSTR lpszTitle; UINT ulFlags; void* lpfn; LPARAM lParam; int iImage; };

// kernel32
IMP HANDLE CreateFileW(LPCWSTR, DWORD, DWORD, void*, DWORD, DWORD, HANDLE);
IMP BOOL WriteFile(HANDLE, const void*, DWORD, DWORD*, void*);
IMP BOOL ReadFile(HANDLE, void*, DWORD, DWORD*, void*);
IMP BOOL SetFilePointerEx(HANDLE, INT64, INT64*, DWORD);
IMP BOOL SetEndOfFile(HANDLE);
IMP BOOL CloseHandle(HANDLE);
IMP BOOL CreateDirectoryW(LPCWSTR, void*);
IMP BOOL DeleteFileW(LPCWSTR);
IMP DWORD GetFileAttributesW(LPCWSTR);
IMP void GetLocalTime(SYSTEMTIME*);
IMP BOOL QueryPerformanceCounter(INT64*);
IMP BOOL QueryPerformanceFrequency(INT64*);
IMP HANDLE CreateThread(void*, SIZE_T, DWORD (*)(void*), void*, DWORD, DWORD*);
IMP DWORD WaitForSingleObject(HANDLE, DWORD);
IMP HANDLE CreateEventW(void*, BOOL, BOOL, LPCWSTR);
IMP BOOL SetEvent(HANDLE);
IMP DWORD GetModuleFileNameW(HINSTANCE, LPWSTR, DWORD);
IMP DWORD GetPrivateProfileStringW(LPCWSTR, LPCWSTR, LPCWSTR, LPWSTR, DWORD, LPCWSTR);
IMP BOOL WritePrivateProfileStringW(LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR);
IMP void* VirtualAlloc(void*, SIZE_T, DWORD, DWORD);
IMP BOOL VirtualFree(void*, SIZE_T, DWORD);
IMP UINT GetPrivateProfileIntW(LPCWSTR, LPCWSTR, int, LPCWSTR);
IMP DWORD GetTempPathW(DWORD, LPWSTR);
IMP BOOL GetFileSizeEx(HANDLE, INT64*);
IMP BOOL CreateProcessW(LPCWSTR, LPWSTR, void*, void*, BOOL, DWORD, void*, LPCWSTR, void*, void*);
IMP BOOL GetExitCodeProcess(HANDLE, DWORD*);
IMP BOOL TerminateProcess(HANDLE, UINT);
IMP int MultiByteToWideChar(UINT, DWORD, LPCSTR, int, LPWSTR, int);
IMP int WideCharToMultiByte(UINT, DWORD, LPCWSTR, int, char*, int, LPCSTR, BOOL*);
IMP DWORD GetEnvironmentVariableW(LPCWSTR, LPWSTR, DWORD);
IMP DWORD SearchPathW(LPCWSTR, LPCWSTR, LPCWSTR, DWORD, LPWSTR, LPWSTR*);
IMP HANDLE FindFirstFileW(LPCWSTR, void*);
IMP BOOL FindNextFileW(HANDLE, void*);
IMP BOOL FindClose(HANDLE);
IMP int lstrcmpA(LPCSTR, LPCSTR);
IMP int lstrcmpiW(LPCWSTR, LPCWSTR);
IMP char* lstrcpynA(char*, LPCSTR, int);
// user32
IMP WORD RegisterClassExW(const WNDCLASSEXW*);
IMP HWND CreateWindowExW(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HANDLE, HINSTANCE, void*);
IMP LRESULT DefWindowProcW(HWND, UINT, WPARAM, LPARAM);
IMP BOOL DestroyWindow(HWND);
IMP BOOL PostMessageW(HWND, UINT, WPARAM, LPARAM);
IMP UINT_PTR SetTimer(HWND, UINT_PTR, UINT, void*);
IMP BOOL KillTimer(HWND, UINT_PTR);
IMP UINT SendInput(UINT, INPUT*, int);
IMP BOOL SetForegroundWindow(HWND);
IMP int MessageBoxW(HWND, LPCWSTR, LPCWSTR, UINT);
IMP BOOL GetWindowRect(HWND, RECT*);
IMP BOOL GetClientRect(HWND, RECT*);
IMP BOOL ShowWindow(HWND, int);
IMP BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT);
IMP HDC BeginPaint(HWND, PAINTSTRUCT*);
IMP BOOL EndPaint(HWND, const PAINTSTRUCT*);
IMP int FillRect(HDC, const RECT*, HBRUSH);
IMP int DrawTextW(HDC, LPCWSTR, int, RECT*, UINT);
IMP int wsprintfW(LPWSTR, LPCWSTR, ...);
IMP int wsprintfA(char*, LPCSTR, ...);
IMP HWND SetCapture(HWND);
IMP BOOL ReleaseCapture();
IMP BOOL InvalidateRect(HWND, const RECT*, BOOL);
IMP UINT GetDpiForWindow(HWND);
IMP BOOL AdjustWindowRectEx(RECT*, DWORD, BOOL, DWORD);
IMP HANDLE LoadCursorW(HINSTANCE, LPCWSTR);
IMP void* CreatePopupMenu();
IMP BOOL AppendMenuW(void*, UINT, UINT_PTR, LPCWSTR);
IMP BOOL TrackPopupMenu(void*, UINT, int, int, int, HWND, const RECT*);
IMP BOOL DestroyMenu(void*);
IMP BOOL ClientToScreen(HWND, void*);
// gdi32
IMP HBRUSH CreateSolidBrush(DWORD);
IMP BOOL DeleteObject(HGDIOBJ);
IMP int SetBkMode(HDC, int);
IMP DWORD SetTextColor(HDC, DWORD);
IMP HGDIOBJ SelectObject(HDC, HGDIOBJ);
IMP HGDIOBJ GetStockObject(int);
IMP HDC CreateCompatibleDC(HDC);
IMP HGDIOBJ CreateCompatibleBitmap(HDC, int, int);
IMP BOOL BitBlt(HDC, int, int, int, int, HDC, int, int, DWORD);
IMP BOOL DeleteDC(HDC);
IMP HGDIOBJ CreatePen(int, int, DWORD);
IMP BOOL Polyline(HDC, const struct POINT*, int);
IMP BOOL Polygon(HDC, const struct POINT*, int);
IMP BOOL Ellipse(HDC, int, int, int, int);
IMP BOOL MoveToEx(HDC, int, int, void*);
IMP BOOL LineTo(HDC, int, int);
IMP void* CreateFontW(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCWSTR);
// winmm
IMP UINT waveInOpen(HWAVEIN*, UINT, const WAVEFORMATEX*, DWORD_PTR, DWORD_PTR, DWORD);
IMP UINT waveInPrepareHeader(HWAVEIN, WAVEHDR*, UINT);
IMP UINT waveInUnprepareHeader(HWAVEIN, WAVEHDR*, UINT);
IMP UINT waveInAddBuffer(HWAVEIN, WAVEHDR*, UINT);
IMP UINT waveInStart(HWAVEIN);
IMP UINT waveInReset(HWAVEIN);
IMP UINT waveInClose(HWAVEIN);
IMP UINT waveInGetNumDevs();
IMP UINT waveInGetDevCapsW(UINT_PTR, void*, UINT);
// shell32 / ole32
IMP long SHGetFolderPathW(HWND, int, HANDLE, DWORD, LPWSTR);
IMP void* SHBrowseForFolderW(BROWSEINFOW*);
IMP BOOL SHGetPathFromIDListW(void*, LPWSTR);
IMP HINSTANCE ShellExecuteW(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, int);
IMP void CoTaskMemFree(void*);
struct SHFILEOPSTRUCTW { HWND hwnd; UINT wFunc; LPCWSTR pFrom; LPCWSTR pTo; WORD fFlags; BOOL fAnyOperationsAborted; void* hNameMappings; LPCWSTR lpszProgressTitle; };
IMP int SHFileOperationW(SHFILEOPSTRUCTW*);

extern "C" int _fltused = 0;
extern "C" void* memset(void* d, int c, SIZE_T n) { BYTE* p = (BYTE*)d; while (n--) *p++ = (BYTE)c; return d; }
extern "C" void* memcpy(void* d, const void* s, SIZE_T n) { BYTE* p = (BYTE*)d; const BYTE* q = (const BYTE*)s; while (n--) *p++ = *q++; return d; }

//---------------------------------------------------------------------------
// AviUtl2 SDK (plugin2.h) の必要部分。構造体は関数ポインタの並びなので
// 使わないメンバーは同サイズのポインタで埋めて順序だけ合わせている。
struct COMMON_PLUGIN_TABLE { LPCWSTR name; LPCWSTR information; };
typedef void* OBJECT_HANDLE;
struct OBJECT_LAYER_FRAME { int layer; int start; int end; };
struct EDIT_INFO_HEAD { int width, height; int rate, scale; int sample_rate; int frame; int layer; };

struct EDIT_SECTION {
	EDIT_INFO_HEAD* info;                                                       // 0
	void* p1;                                                                   // 1 create_object_from_alias
	OBJECT_HANDLE (*find_object)(int layer, int frame);                         // 2
	void* p3;                                                                   // 3
	OBJECT_LAYER_FRAME (*get_object_layer_frame)(OBJECT_HANDLE object);         // 4
	LPCSTR (*get_object_alias)(OBJECT_HANDLE object);                          // 5
	void* p6; void* p7; void* p8; void* p9; void* p10;                          // 6-10
	void (*set_focus_object)(OBJECT_HANDLE object);                             // 11
	struct PROJECT_FILE_T* (*get_project_file)(struct EDIT_HANDLE* edit);      // 12
	void* p13; void* p14; void* p15; void* p16; void* p17; void* p18;           // 13-18
	OBJECT_HANDLE (*create_object_from_media_file)(LPCWSTR file, int layer, int frame, int length); // 19
};
struct EDIT_HANDLE {
	void* p0;                                                                   // 0 call_edit_section
	bool (*call_edit_section_param)(void* param, void (*func)(void* param, EDIT_SECTION* edit)); // 1
	void (*get_edit_info)(EDIT_INFO_HEAD* info, int info_size);                 // 2
	void* p3; void* p4; void* p5;                                               // 3-5
	HWND (*get_host_app_window)();                                              // 6
	int (*get_edit_state)();                                                    // 7
	void* p8; void* p9;                                                         // 8-9
	bool (*enum_effect_item)(LPCWSTR effect, void* param, void (*func)(void* param, LPCWSTR name, int type)); // 10
};
enum { EDIT_STATE_EDIT = 0, EDIT_STATE_PLAY = 1, EDIT_STATE_SAVE = 2 };
struct PROJECT_FILE_T {
	void* p0_4[5];                                                              // 0-4
	LPCWSTR (*get_project_file_path)();                                         // 5
};
struct HOST_APP_TABLE {
	void* p0_7[8];                                                              // 0-7
	EDIT_HANDLE* (*create_edit_handle)();                                       // 8
	void (*register_project_load_handler)(void (*func)(PROJECT_FILE_T* project)); // 9
	void (*register_project_save_handler)(void (*func)(PROJECT_FILE_T* project)); // 10
	void* p11_20[10];                                                           // 11-20
	void (*register_edit_menu_param)(LPCWSTR name, void* param, void (*func)(void* param)); // 21
};

//---------------------------------------------------------------------------
#define NBUF 4
#define WM_APP_SPACE 0x8001
#define TIMER_POLL 1
#define TIMER_INSERT 2
#define WHDR_DONE 1

static HINSTANCE g_hinst;
static EDIT_HANDLE* g_edit;
static HWND g_wnd;
static HBRUSH g_brush;

static volatile int g_rec;        // 録音中
static volatile int g_stopping;   // 録音スレッド終了要求
static HWAVEIN g_wi;
static WAVEHDR g_hdr[NBUF];
static char* g_bufmem;
static HANDLE g_evt, g_thread, g_file;
static volatile unsigned long long g_bytes;  // 書き込んだPCMバイト数
static int g_sr, g_rate, g_scale, g_start_frame, g_layer;
static int g_seen_play;
static INT64 g_t0, g_tplay, g_qpf;
static int g_len_frames, g_retry;
static OBJECT_HANDLE g_obj;
static int g_obj_layer;
static WCHAR g_path[600];
static WCHAR g_dir[300];       // 共有フォルダ
static WCHAR g_outdir[300];    // 今回の録音の保存先
static WCHAR g_projpath[300];  // 開いているプロジェクトファイルのパス
static int g_out_fallback;     // プロジェクト未保存のため共有フォルダにした
static WCHAR g_ini[300];
static WCHAR g_msg[900];
static BYTE g_copy[65536];

static const WCHAR* TITLE = L"アフレコ録音";
static int c_off;            // 遅れ補正 (ms)。録音をこのぶん前にずらす
static int g_ui_rate = 30, g_ui_scale = 1;
static void load_cfg();
static void hist_add(LPCWSTR wav);
static void menu_choose_dir(void*);
static void menu_open_dir(void*);
static WCHAR c_mic[64];      // 使うマイクの名前 (空ならWindowsの既定)
static UINT mic_device_id();
static int c_trim_head, c_trim_tail;   // 最初・最後の無音を切る
static int c_split, c_gap = 600;       // 途中の無音で分ける / 分ける無音の長さ(ms)
static int c_dirmode;                  // 保存先 0:共有フォルダ 1:プロジェクトと同じフォルダ
static int g_head_frames;              // 頭を切ったぶん配置を後ろへずらすフレーム数
static volatile int g_peak_now, g_peak_max;   // 入力のピーク (16bit の絶対値)
static int g_test;           // マイクテスト中
struct WAVEINCAPSW { WORD wMid; WORD wPid; UINT vDriverVersion; WCHAR szPname[32]; DWORD dwFormats; WORD wChannels; WORD wReserved1; };
static void wcopy(WCHAR* d, const WCHAR* s, int n) { int i = 0; for (; s[i] && i < n - 1; i++) d[i] = s[i]; d[i] = 0; }
static int wsame(const WCHAR* a, const WCHAR* b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }
// ピーク値 (0〜32767) → メーター用 0〜1 (-60dB〜0dB)
static double level01(int p) {
	if (p <= 0) return 0;
	double x = p / 32767.0; int e = 0;
	while (x < 1.0 && e > -40) { x *= 2; e--; }
	double db = 6.0206 * (e + (x - 1.0));
	double v = (db + 60.0) / 60.0;
	return v < 0 ? 0 : (v > 1 ? 1 : v);
}

static void msgbox(LPCWSTR text) {
	MessageBoxW(g_edit ? g_edit->get_host_app_window() : 0, text, TITLE, 0x30);
}

static void ini_path() {
	if (g_ini[0]) return;
	DWORD n = GetModuleFileNameW(g_hinst, g_ini, 290);
	int dot = -1;
	for (DWORD i = 0; i < n; i++) { if (g_ini[i] == L'.') dot = (int)i; if (g_ini[i] == L'\\') dot = -1; }
	if (dot < 0) dot = (int)n;
	g_ini[dot] = L'.'; g_ini[dot + 1] = L'i'; g_ini[dot + 2] = L'n'; g_ini[dot + 3] = L'i'; g_ini[dot + 4] = 0;
}

// 保存先フォルダを決める (ini の設定 → 無ければ ドキュメント\AviUtl2Rec)
static void load_dir() {
	ini_path();
	g_dir[0] = 0;
	GetPrivateProfileStringW(L"config", L"dir", L"", g_dir, 290, g_ini);
	if (!g_dir[0]) {
		WCHAR doc[300]; doc[0] = 0;
		SHGetFolderPathW(0, 5 /*CSIDL_PERSONAL*/, 0, 0, doc);
		wsprintfW(g_dir, L"%s\\AviUtl2Rec", doc);
	}
	CreateDirectoryW(g_dir, 0);
}

static void set_projpath(LPCWSTR p, int clear_if_empty) {
	if (p && p[0]) { int i = 0; for (; p[i] && i < 299; i++) g_projpath[i] = p[i]; g_projpath[i] = 0; }
	else if (clear_if_empty) g_projpath[0] = 0;
}
static void on_project_load(PROJECT_FILE_T* pf) { set_projpath(pf ? pf->get_project_file_path() : 0, 1); }
static void on_project_save(PROJECT_FILE_T* pf) { set_projpath(pf ? pf->get_project_file_path() : 0, 0); }
static void proj_proc(void*, EDIT_SECTION* e) {
	PROJECT_FILE_T* pf = e->get_project_file(g_edit);
	if (pf) set_projpath(pf->get_project_file_path(), 0);
}
// 今回の保存先を g_outdir に決める
static void resolve_outdir() {
	load_dir();
	load_cfg();
	g_out_fallback = 0;
	if (c_dirmode == 1) {
		if (g_edit && g_edit->get_edit_state() == EDIT_STATE_EDIT) g_edit->call_edit_section_param(0, proj_proc);
		int last = -1;
		for (int i = 0; g_projpath[i]; i++) if (g_projpath[i] == L'\\' || g_projpath[i] == L'/') last = i;
		if (last > 0) {
			int i = 0; for (; i < last && i < 299; i++) g_outdir[i] = g_projpath[i]; g_outdir[i] = 0;
			return;
		}
		g_out_fallback = 1;
	}
	int i = 0; for (; g_dir[i] && i < 299; i++) g_outdir[i] = g_dir[i]; g_outdir[i] = 0;
}

static void save_dir() {
	ini_path();
	if (GetFileAttributesW(g_ini) == 0xFFFFFFFF) {   // 日本語パス用に UTF-16 の ini を作る
		HANDLE h = CreateFileW(g_ini, 0x40000000, 0, 0, 1 /*CREATE_NEW*/, 0x80, 0);
		if (h != (HANDLE)-1) { WORD bom = 0xFEFF; DWORD w; WriteFile(h, &bom, 2, &w, 0); CloseHandle(h); }
	}
	WritePrivateProfileStringW(L"config", L"dir", g_dir, g_ini);
}

static void send_space() {
	HWND host = g_edit->get_host_app_window();
	SetForegroundWindow(host);
	INPUT in[2];
	memset(in, 0, sizeof(in));
	in[0].type = 1; in[0].ki.wVk = 0x20;
	in[1].type = 1; in[1].ki.wVk = 0x20; in[1].ki.dwFlags = 2 /*KEYEVENTF_KEYUP*/;
	SendInput(2, in, sizeof(INPUT));
}

static void write_header(HANDLE f, DWORD data_bytes, int sr) {
	BYTE h[44];
	DWORD riff = 36 + data_bytes, byte_rate = (DWORD)sr * 2;
	h[0]='R';h[1]='I';h[2]='F';h[3]='F'; memcpy(h + 4, &riff, 4);
	h[8]='W';h[9]='A';h[10]='V';h[11]='E'; h[12]='f';h[13]='m';h[14]='t';h[15]=' ';
	DWORD v = 16; memcpy(h + 16, &v, 4);
	WORD w = 1; memcpy(h + 20, &w, 2);          // PCM
	w = 1; memcpy(h + 22, &w, 2);               // mono
	v = (DWORD)sr; memcpy(h + 24, &v, 4);
	memcpy(h + 28, &byte_rate, 4);
	w = 2; memcpy(h + 32, &w, 2);               // block align
	w = 16; memcpy(h + 34, &w, 2);              // bits
	h[36]='d';h[37]='a';h[38]='t';h[39]='a'; memcpy(h + 40, &data_bytes, 4);
	DWORD wr; SetFilePointerEx(f, 0, 0, 0); WriteFile(f, h, 44, &wr, 0);
}

static DWORD rec_thread(void*) {
	int next = 0;
	for (;;) {
		WaitForSingleObject(g_evt, 50);
		int stopping = g_stopping;
		for (int n = 0; n < NBUF; n++) {
			WAVEHDR* h = &g_hdr[next];
			if (!(h->dwFlags & WHDR_DONE)) break;
			if (h->dwBytesRecorded) {
				const short* smp = (const short*)h->lpData;
				int cnt = (int)(h->dwBytesRecorded / 2), pk = 0;
				for (int k = 0; k < cnt; k++) { int a = smp[k]; if (a < 0) a = -a; if (a > pk) pk = a; }
				if (pk > g_peak_now) g_peak_now = pk;
				if (pk > g_peak_max) g_peak_max = pk;
				if (g_file) {
					DWORD wr = 0;
					WriteFile(g_file, h->lpData, h->dwBytesRecorded, &wr, 0);
					g_bytes += wr;
				}
			}
			h->dwFlags &= ~(DWORD)WHDR_DONE;
			h->dwBytesRecorded = 0;
			if (!stopping) waveInAddBuffer(g_wi, h, sizeof(WAVEHDR));
			next = (next + 1) % NBUF;
		}
		if (stopping) break;
	}
	return 0;
}

static bool audio_start(int sr) {
	WAVEFORMATEX wf;
	memset(&wf, 0, sizeof(wf));
	wf.wFormatTag = 1; wf.nChannels = 1; wf.nSamplesPerSec = (DWORD)sr;
	wf.wBitsPerSample = 16; wf.nBlockAlign = 2; wf.nAvgBytesPerSec = (DWORD)sr * 2;
	g_evt = CreateEventW(0, 0, 0, 0);
	UINT dev = mic_device_id();
	UINT r = waveInOpen(&g_wi, dev, &wf, (DWORD_PTR)g_evt, 0, 0x50000 /*CALLBACK_EVENT*/ | (dev != 0xFFFFFFFF ? 0x4 /*WAVE_MAPPED*/ : 0));
	if (r != 0 && dev != 0xFFFFFFFF) r = waveInOpen(&g_wi, 0xFFFFFFFF, &wf, (DWORD_PTR)g_evt, 0, 0x50000);
	if (r != 0) {
		CloseHandle(g_evt); g_evt = 0; g_wi = 0;
		return false;
	}
	DWORD blen = ((DWORD)sr / 20) * 2;   // 50ms
	g_bufmem = (char*)VirtualAlloc(0, (SIZE_T)blen * NBUF, 0x3000, 4);
	memset(g_hdr, 0, sizeof(g_hdr));
	for (int i = 0; i < NBUF; i++) {
		g_hdr[i].lpData = g_bufmem + (SIZE_T)blen * i;
		g_hdr[i].dwBufferLength = blen;
		waveInPrepareHeader(g_wi, &g_hdr[i], sizeof(WAVEHDR));
		waveInAddBuffer(g_wi, &g_hdr[i], sizeof(WAVEHDR));
	}
	g_bytes = 0; g_stopping = 0; g_peak_now = 0; g_peak_max = 0;
	g_thread = CreateThread(0, 0, rec_thread, 0, 0, 0);
	waveInStart(g_wi);
	QueryPerformanceCounter(&g_t0);
	return true;
}

static void audio_stop() {
	if (!g_wi) return;
	waveInReset(g_wi);          // 残りのバッファが録音済みとして返る
	g_stopping = 1;
	SetEvent(g_evt);
	WaitForSingleObject(g_thread, 3000);
	CloseHandle(g_thread); g_thread = 0;
	waveInReset(g_wi);
	for (int i = 0; i < NBUF; i++) waveInUnprepareHeader(g_wi, &g_hdr[i], sizeof(WAVEHDR));
	waveInClose(g_wi); g_wi = 0;
	CloseHandle(g_evt); g_evt = 0;
	VirtualFree(g_bufmem, 0, 0x8000); g_bufmem = 0;
}

// データ部の [src, src+len) を先頭 (44) へ詰める。戻り値は詰めたバイト数
static unsigned long long compact_data(unsigned long long src, unsigned long long len) {
	unsigned long long pos = 0;
	while (pos < len) {
		DWORD want = (len - pos > sizeof(g_copy)) ? (DWORD)sizeof(g_copy) : (DWORD)(len - pos), rd = 0, wr = 0;
		SetFilePointerEx(g_file, (INT64)(44 + src + pos), 0, 0);
		if (!ReadFile(g_file, g_copy, want, &rd, 0) || !rd) break;
		SetFilePointerEx(g_file, (INT64)(44 + pos), 0, 0);
		WriteFile(g_file, g_copy, rd, &wr, 0);
		pos += rd;
	}
	return pos;
}

// SEG-BEGIN : 無音区間の判定 (純粋な計算のみ)
#define MAXSEG 200
struct SEG { unsigned long long s0, s1; int f, len; };   // サンプル範囲 / 先頭からのフレーム / フレーム数

static int seg_frames_floor(unsigned long long smp, int sr, int rate, int scale) {
	return (int)((long long)smp * rate / ((long long)sr * scale));
}
static unsigned long long seg_frame_sample(int f, int sr, int rate, int scale) {
	long long den = (long long)sr * scale;
	return (unsigned long long)(((long long)f * den + rate / 2) / rate);
}
static int seg_len_frames(unsigned long long smp, int sr, int rate, int scale) {
	long long den = (long long)sr * scale;
	int n = (int)(((long long)smp * rate + den - 1) / den);
	return n < 1 ? 1 : n;
}
static void seg_align(SEG* g, int sr, int rate, int scale) {
	g->f = seg_frames_floor(g->s0, sr, rate, scale);
	g->s0 = seg_frame_sample(g->f, sr, rate, scale);   // 頭はフレームの境目に合わせる (映像とずれないように)
	if (g->s0 > g->s1) g->s0 = g->s1;
	g->len = seg_len_frames(g->s1 - g->s0, sr, rate, scale);
}

// pk: 10ms ごとのピーク, nw: 個数, win: 1窓のサンプル数, ns: 全サンプル数
// 戻り値: 区間の数 (0 なら何もしない)
static int compute_segments(const unsigned short* pk, unsigned long long nw, unsigned long long win, unsigned long long ns,
		int sr, int rate, int scale, int trim_head, int trim_tail, int split, int gap_ms, SEG* out, int maxseg) {
	if (!trim_head && !trim_tail && !split) return 0;
	if (nw < 2 || ns < 2) return 0;
	int maxp = 0;
	for (unsigned long long w = 0; w < nw; w++) if (pk[w] > maxp) maxp = pk[w];
	int thr = maxp / 20;            // 一番大きい音より約26dB小さい音までを「声」とみなす
	if (thr < 100) thr = 100;       // ただし約-50dB未満は常に無音扱い
	unsigned long long gapw = split ? (unsigned long long)(gap_ms / 10) : ~0ull;
	if (gapw < 1) gapw = 1;
	unsigned long long pre = (unsigned long long)sr * 15 / 100, post = (unsigned long long)sr * 25 / 100;
	if (split) {
		unsigned long long g = (unsigned long long)sr * gap_ms / 1000;
		if (pre > g * 3 / 10) pre = g * 3 / 10;
		if (post > g * 4 / 10) post = g * 4 / 10;
	}
	// 声のある窓の連続をまとめる (間の無音が gap 未満ならつなげる)
	int n = 0;
	long long a = -1, b = -1;
	for (unsigned long long w = 0; w <= nw; w++) {
		int voiced = w < nw && pk[w] >= thr;
		if (voiced) {
			if (a < 0) { a = b = (long long)w; }
			else if ((unsigned long long)((long long)w - b - 1) >= gapw) {
				if (n < maxseg) { out[n].s0 = (unsigned long long)a; out[n].s1 = (unsigned long long)b; n++; }
				a = b = (long long)w;
			} else b = (long long)w;
		}
		if (w == nw && a >= 0 && n < maxseg) { out[n].s0 = (unsigned long long)a; out[n].s1 = (unsigned long long)b; n++; }
	}
	if (n == 0) return 0;           // 全部無音なら何もしない
	// 窓番号 → サンプル範囲 (前後に少し余白)
	for (int i = 0; i < n; i++) {
		unsigned long long s0 = out[i].s0 * win, s1 = (out[i].s1 + 1) * win;
		s0 = s0 > pre ? s0 - pre : 0;
		s1 = s1 + post;
		if (s1 > ns) s1 = ns;
		out[i].s0 = s0; out[i].s1 = s1;
	}
	if (!trim_head) out[0].s0 = 0;
	if (!trim_tail) out[n - 1].s1 = ns;
	// フレームに合わせ、重なる区間はつなげる (同じレイヤーに並べるため)
	int m = 0;
	for (int i = 0; i < n; i++) {
		SEG g = out[i];
		seg_align(&g, sr, rate, scale);
		if (m > 0 && g.f < out[m - 1].f + out[m - 1].len) {
			out[m - 1].s1 = g.s1;
			out[m - 1].len = seg_len_frames(out[m - 1].s1 - out[m - 1].s0, sr, rate, scale);
		} else out[m++] = g;
	}
	return m;
}
// SEG-END

static SEG g_seg[MAXSEG];
static int g_nseg;                       // 2以上なら分割して別ファイルにした
static WCHAR g_seg_path[MAXSEG][320];

// 区間を別の WAV ファイルに書き出す。失敗したら false
static bool write_segment(int i) {
	int len = 0; while (g_path[len]) len++;
	int base = len >= 4 ? len - 4 : len;   // ".wav" を除く
	int k = 0;
	for (; k < base && k < 300; k++) g_seg_path[i][k] = g_path[k];
	g_seg_path[i][k] = 0;
	wsprintfW(g_seg_path[i] + k, L"_%02d.wav", i + 1);
	HANDLE f = CreateFileW(g_seg_path[i], 0xC0000000, 1, 0, 2, 0x80, 0);
	if (f == (HANDLE)-1) return false;
	unsigned long long bytes = (g_seg[i].s1 - g_seg[i].s0) * 2, pos = 0;
	write_header(f, (DWORD)bytes, g_sr);
	while (pos < bytes) {
		DWORD want = (bytes - pos > sizeof(g_copy)) ? (DWORD)sizeof(g_copy) : (DWORD)(bytes - pos), rd = 0, wr = 0;
		SetFilePointerEx(g_file, (INT64)(44 + g_seg[i].s0 * 2 + pos), 0, 0);
		if (!ReadFile(g_file, g_copy, want, &rd, 0) || !rd) break;
		SetFilePointerEx(f, (INT64)(44 + pos), 0, 0);
		if (!WriteFile(f, g_copy, rd, &wr, 0) || wr != rd) { CloseHandle(f); return false; }
		pos += rd;
	}
	CloseHandle(f);
	return pos == bytes;
}

// 無音の処理。区間が1つならファイル内で詰め、2つ以上なら区間ごとのファイルを作る
static unsigned long long process_silence(unsigned long long total) {
	g_head_frames = 0; g_nseg = 0;
	if (!c_trim_head && !c_trim_tail && !c_split) return total;
	unsigned long long ns = total / 2;
	unsigned long long win = (unsigned long long)(g_sr / 100 > 0 ? g_sr / 100 : 1);
	unsigned long long nw = (ns + win - 1) / win;
	if (nw < 2) return total;
	WORD* pk = (WORD*)VirtualAlloc(0, (SIZE_T)(nw * 2), 0x3000, 4);
	if (!pk) return total;
	unsigned long long pos = 0;
	SetFilePointerEx(g_file, 44, 0, 0);
	while (pos < total) {
		DWORD want = (total - pos > sizeof(g_copy)) ? (DWORD)sizeof(g_copy) : (DWORD)(total - pos), rd = 0;
		if (!ReadFile(g_file, g_copy, want, &rd, 0) || rd < 2) break;
		const short* smp = (const short*)g_copy;
		unsigned long long base = pos / 2;
		for (DWORD k = 0; k < rd / 2; k++) {
			int a = smp[k]; if (a < 0) a = -a;
			unsigned long long w = (base + k) / win;
			if (w < nw && a > pk[w]) pk[w] = (WORD)a;
		}
		pos += rd & ~1u;
	}
	int n = compute_segments(pk, nw, win, ns, g_sr, g_rate, g_scale, c_trim_head, c_trim_tail, c_split, c_gap, g_seg, MAXSEG);
	VirtualFree(pk, 0, 0x8000);
	if (n <= 0) return total;
	if (n >= 2) {
		bool ok = true;
		for (int i = 0; i < n && ok; i++) ok = write_segment(i);
		if (ok) { g_nseg = n; return total; }
		for (int i = 0; i < n; i++) DeleteFileW(g_seg_path[i]);   // 失敗したら分けずに 1 つとして扱う
		SEG all; all.s0 = g_seg[0].s0; all.s1 = g_seg[n - 1].s1; all.f = g_seg[0].f; all.len = 0;
		g_seg[0] = all;
	}
	g_head_frames = g_seg[0].f;
	if (g_seg[0].s0) return compact_data(g_seg[0].s0 * 2, (g_seg[0].s1 - g_seg[0].s0) * 2);
	return g_seg[0].s1 * 2;
}

// 録音開始から再生開始までの頭の余白を詰めて WAV を確定する。戻り値は PCM バイト数
static DWORD finalize_file() {
	unsigned long long total = g_bytes, skip = 0;
	if (g_seen_play && g_tplay > g_t0 && g_qpf > 0) {
		skip = (unsigned long long)(g_tplay - g_t0) * (unsigned long long)g_sr / (unsigned long long)g_qpf * 2;
	}
	load_cfg();
	skip += (unsigned long long)c_off * (unsigned long long)g_sr / 1000 * 2;   // 遅れ補正ぶん頭を詰める
	if (skip > total) skip = total;
	if (skip) total = compact_data(skip, total - skip);
	total = process_silence(total);
	SetFilePointerEx(g_file, (INT64)(44 + total), 0, 0);
	SetEndOfFile(g_file);
	write_header(g_file, (DWORD)total, g_sr);
	CloseHandle(g_file); g_file = 0;
	if (g_nseg >= 2) DeleteFileW(g_path);   // 分けたファイルだけ残す
	return (DWORD)total;
}

//---------------------------------------------------------------------------
// エフェクト設定 (イコライザー / コンプレッサー) と設定ウィンドウ
typedef void* EFFECT_HANDLE;
typedef void* HFONT;
struct POINT { LONG x, y; };
#define ES_FN(e, idx, type) ((type)(((void**)(e))[idx]))
typedef OBJECT_HANDLE (*FN_get_focus_object)();                                   // 10
typedef EFFECT_HANDLE (*FN_find_effect)(OBJECT_HANDLE, LPCWSTR);                  // 50
typedef bool (*FN_set_effect_item_value)(EFFECT_HANDLE, LPCWSTR, LPCSTR);         // 58
typedef EFFECT_HANDLE (*FN_create_effect)(OBJECT_HANDLE, LPCWSTR);                // 64

#define NBAND 8
static const WCHAR* BAND_ITEM[NBAND] = { L"100Hz", L"200Hz", L"400Hz", L"800Hz", L"1600Hz", L"3200Hz", L"6400Hz", L"12800Hz" };
static const WCHAR* BAND_LABEL[NBAND] = { L"100", L"200", L"400", L"800", L"1.6k", L"3.2k", L"6.4k", L"12.8k" };
static const WCHAR* BAND_KEY[NBAND] = { L"eq0", L"eq1", L"eq2", L"eq3", L"eq4", L"eq5", L"eq6", L"eq7" };

static int c_loaded;
static int c_eq_on, c_eq[NBAND];                 // 0.1dB 単位 (-150〜150)
static int c_cp_on, c_thr, c_ratio, c_vol, c_src, c_adj;   // 閾値x100, 比率x100, 音量, 原音, 閾値調整x10

struct SLIDER { const WCHAR* label; const WCHAR* item; const WCHAR* key; int* val; int vmin, vmax, div; };
#define NSLIDER 5
static SLIDER g_sl[NSLIDER] = {
	{ L"閾値（これより大きい音を抑える）", L"閾値(Threshold)", L"thr", &c_thr, 1, 100, 100 },
	{ L"圧縮比率（抑える強さ）", L"圧縮比率(Ratio)", L"ratio", &c_ratio, 100, 2000, 100 },
	{ L"音量（圧縮後）", L"音量(圧縮後)", L"vol", &c_vol, 0, 300, 1 },
	{ L"原音", L"原音", L"src", &c_src, 0, 300, 1 },
	{ L"閾値調整", L"閾値調整", L"adj", &c_adj, 10, 1000, 10 },
};

static int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

static void load_cfg() {
	if (c_loaded) return;
	c_loaded = 1;
	ini_path();
	c_eq_on = (int)GetPrivateProfileIntW(L"effect", L"eq_on", 0, g_ini) ? 1 : 0;
	for (int i = 0; i < NBAND; i++) c_eq[i] = clampi((int)GetPrivateProfileIntW(L"effect", BAND_KEY[i], 150, g_ini) - 150, -150, 150);
	c_cp_on = (int)GetPrivateProfileIntW(L"effect", L"cp_on", 0, g_ini) ? 1 : 0;
	c_thr = clampi((int)GetPrivateProfileIntW(L"effect", L"thr", 30, g_ini), 1, 100);
	c_ratio = clampi((int)GetPrivateProfileIntW(L"effect", L"ratio", 300, g_ini), 100, 2000);
	c_vol = clampi((int)GetPrivateProfileIntW(L"effect", L"vol", 100, g_ini), 0, 300);
	c_src = clampi((int)GetPrivateProfileIntW(L"effect", L"src", 100, g_ini), 0, 300);
	c_adj = clampi((int)GetPrivateProfileIntW(L"effect", L"adj", 100, g_ini), 10, 1000);
	c_off = clampi((int)GetPrivateProfileIntW(L"config", L"offset_ms", 0, g_ini), 0, 500);
	c_trim_head = (int)GetPrivateProfileIntW(L"config", L"trim_head", 0, g_ini) ? 1 : 0;
	c_trim_tail = (int)GetPrivateProfileIntW(L"config", L"trim_tail", 0, g_ini) ? 1 : 0;
	c_split = (int)GetPrivateProfileIntW(L"config", L"split", 0, g_ini) ? 1 : 0;
	c_dirmode = (int)GetPrivateProfileIntW(L"config", L"dir_mode", 0, g_ini) ? 1 : 0;
	c_gap = clampi((int)GetPrivateProfileIntW(L"config", L"split_gap_ms", 600, g_ini), 300, 3000);
	c_mic[0] = 0;
	GetPrivateProfileStringW(L"config", L"mic", L"", c_mic, 64, g_ini);
}

static void put_int(LPCWSTR key, int v) {
	WCHAR b[32]; wsprintfW(b, L"%d", v);
	WritePrivateProfileStringW(L"effect", key, b, g_ini);
}

static void save_cfg() {
	ini_path();
	if (GetFileAttributesW(g_ini) == 0xFFFFFFFF) {
		HANDLE h = CreateFileW(g_ini, 0x40000000, 0, 0, 1, 0x80, 0);
		if (h != (HANDLE)-1) { WORD bom = 0xFEFF; DWORD w; WriteFile(h, &bom, 2, &w, 0); CloseHandle(h); }
	}
	put_int(L"eq_on", c_eq_on);
	for (int i = 0; i < NBAND; i++) put_int(BAND_KEY[i], c_eq[i] + 150);
	put_int(L"cp_on", c_cp_on);
	for (int i = 0; i < NSLIDER; i++) put_int(g_sl[i].key, *g_sl[i].val);
	WCHAR b[32]; wsprintfW(b, L"%d", c_off);
	WritePrivateProfileStringW(L"config", L"offset_ms", b, g_ini);
	WritePrivateProfileStringW(L"config", L"mic", c_mic, g_ini);
	WritePrivateProfileStringW(L"config", L"trim_head", c_trim_head ? L"1" : L"0", g_ini);
	WritePrivateProfileStringW(L"config", L"trim_tail", c_trim_tail ? L"1" : L"0", g_ini);
	WritePrivateProfileStringW(L"config", L"split", c_split ? L"1" : L"0", g_ini);
	WritePrivateProfileStringW(L"config", L"dir_mode", c_dirmode ? L"1" : L"0", g_ini);
	wsprintfW(b, L"%d", c_gap);
	WritePrivateProfileStringW(L"config", L"split_gap_ms", b, g_ini);
}

static UINT mic_device_id() {
	load_cfg();
	if (!c_mic[0]) return 0xFFFFFFFF;
	UINT n = waveInGetNumDevs();
	for (UINT i = 0; i < n && i < 64; i++) {
		WAVEINCAPSW caps; memset(&caps, 0, sizeof(caps));
		if (waveInGetDevCapsW(i, &caps, sizeof(caps)) == 0 && wsame(caps.szPname, c_mic)) return i;
	}
	return 0xFFFFFFFF;   // 見つからなければ既定
}
static int mic_found() { return !c_mic[0] || mic_device_id() != 0xFFFFFFFF; }
static void mic_label(WCHAR* out) {
	if (!c_mic[0]) wcopy(out, L"Windowsの既定のマイク", 64);
	else if (!mic_found()) wsprintfW(out, L"（見つかりません）%s", c_mic);
	else wcopy(out, c_mic, 64);
}

// 値を "-3.5" のような文字列にする (div: 1, 10, 100)
static void fmt_val(char* out, int v, int div) {
	int neg = v < 0; if (neg) v = -v;
	if (div == 1) wsprintfA(out, "%s%d", neg ? "-" : "", v);
	else if (div == 10) wsprintfA(out, "%s%d.%d", neg ? "-" : "", v / 10, v % 10);
	else wsprintfA(out, "%s%d.%02d", neg ? "-" : "", v / 100, v % 100);
}
static void fmt_valw(WCHAR* out, int v, int div, int plus) {
	char a[32]; fmt_val(a, v, div);
	int k = 0;
	if (plus && v > 0) out[k++] = L'+';
	for (int i = 0; a[i]; i++) out[k++] = (WCHAR)a[i];
	out[k] = 0;
}

// Utsbox のイコライザー／コンプレッサーが入っているか (項目名まで一致するかで判断)
static int g_has_eq = 1, g_has_cp = 1, g_fx_checked;
struct ITEMFIND { const WCHAR* want; int found; };
static void item_cb(void* p, LPCWSTR name, int) { ITEMFIND* f = (ITEMFIND*)p; if (name && wsame(name, f->want)) f->found = 1; }
static int has_item(LPCWSTR effect, LPCWSTR item) {
	ITEMFIND f; f.want = item; f.found = 0;
	if (!g_edit->enum_effect_item(effect, &f, item_cb)) return 0;
	return f.found;
}
static void detect_effects() {
	if (g_fx_checked || !g_edit) return;
	g_fx_checked = 1;
	g_has_eq = has_item(L"イコライザー", L"100Hz");
	g_has_cp = has_item(L"コンプレッサー", L"圧縮比率(Ratio)");
}

// オブジェクトに現在の設定のエフェクトを付ける。戻り値: 付けられなかった数
static int apply_effects(EDIT_SECTION* e, OBJECT_HANDLE obj) {
	load_cfg();
	FN_find_effect find_effect = ES_FN(e, 50, FN_find_effect);
	FN_create_effect create_effect = ES_FN(e, 64, FN_create_effect);
	FN_set_effect_item_value set_value = ES_FN(e, 58, FN_set_effect_item_value);
	int fail = 0;
	char v[32];
	if (c_eq_on && g_has_eq) {
		EFFECT_HANDLE ef = find_effect(obj, L"イコライザー");
		if (!ef) ef = create_effect(obj, L"イコライザー");
		if (!ef) fail++;
		else for (int i = 0; i < NBAND; i++) { fmt_val(v, c_eq[i], 10); set_value(ef, BAND_ITEM[i], v); }
	}
	if (c_cp_on && g_has_cp) {
		EFFECT_HANDLE ef = find_effect(obj, L"コンプレッサー");
		if (!ef) ef = create_effect(obj, L"コンプレッサー");
		if (!ef) fail++;
		else for (int i = 0; i < NSLIDER; i++) { fmt_val(v, *g_sl[i].val, g_sl[i].div); set_value(ef, g_sl[i].item, v); }
	}
	return fail;
}

static int g_apply_result;   // 0:成功 1:未選択 2:付けられない 3:何も有効でない
static void apply_sel_proc(void*, EDIT_SECTION* e) {
	OBJECT_HANDLE obj = ES_FN(e, 10, FN_get_focus_object)();
	if (!obj) { g_apply_result = 1; return; }
	if (!(c_eq_on && g_has_eq) && !(c_cp_on && g_has_cp)) { g_apply_result = 3; return; }
	g_apply_result = apply_effects(e, obj) ? 2 : 0;
}
static void apply_to_selected() {
	load_cfg();
	detect_effects();
	g_apply_result = 0;
	if (!g_edit->call_edit_section_param(0, apply_sel_proc)) { msgbox(L"今は編集できない状態です（再生中・出力中など）。"); return; }
	if (g_apply_result == 1) msgbox(L"エフェクトを付けたい音声オブジェクトを選択してください。");
	else if (g_apply_result == 2) msgbox(L"エフェクトを付けられませんでした。音声オブジェクトを選択しているか、Utsbox のイコライザー／コンプレッサーが入っているか確認してください。");
	else if (g_apply_result == 3) msgbox(L"イコライザーもコンプレッサーもオフになっています。");
}

//--- 設定ウィンドウ ---------------------------------------------------------
#define CW 660
#define EQH (g_has_eq ? 226 : 0)    // イコライザー欄の高さ (無ければ詰める)
#define CPH (g_has_cp ? 186 : 0)    // コンプレッサー欄の高さ
#define CPT (44 + EQH)              // コンプレッサー欄の上端
#define RT (44 + EQH + CPH)         // 録音欄の上端
#define CH (RT + 196)
#define OFY (RT + 8)
#define MICY (RT + 38)
#define MTY (RT + 72)
#define TRY (RT + 94)
#define TRY2 (RT + 120)
#define BTNY (RT + 156)
static HWND g_set;
static int g_dpi = 96;
static HFONT g_font, g_font_b;
static int g_drag;        // 0:なし 1:EQ 2+i:スライダー
static double g_lvl_test;
static int S(int v) { return v * g_dpi / 96; }

#define COL_BG 0x221F1E
#define COL_PANEL 0x312D2B
#define COL_GRID 0x4A4542
#define COL_TEXT 0xE8E8E8
#define COL_DIM 0xA09A96
#define COL_ACC 0xFFA14E
#define COL_ACC_D 0x6B4A2A
#define COL_BTN 0x4A4542

// 配置 (96dpi 基準)
#define GX 62
#define GY 100
#define GW 562
#define GH 120
#define SLX 250
#define SLW 200
#define SLY (CPT + 52)
#define SLH 24
#define CVX 528
#define CVY (CPT + 48)
#define CVS 96
struct BTN { int x, y, w, h; const WCHAR* text; };
static const BTN g_btn[] = {
	{ 250, 54, 92, 28, L"フラット" }, { 348, 54, 92, 28, L"声くっきり" }, { 446, 54, 92, 28, L"こもり取り" }, { 544, 54, 92, 28, L"低音カット" },
	{ 14, 612, 250, 30, L"選択中のオブジェクトに適用" }, { 546, 612, 100, 30, L"閉じる" },
};
static const int PRESET[4][NBAND] = {
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	{ -30, -10, -15, 0, 10, 30, 25, 10 },
	{ -20, -30, -40, -10, 0, 15, 15, 0 },
	{ -150, -80, -20, 0, 0, 0, 0, 0 },
};

static void fill(HDC dc, int x, int y, int w, int h, DWORD col) {
	RECT r; r.left = S(x); r.top = S(y); r.right = S(x + w); r.bottom = S(y + h);
	HBRUSH b = CreateSolidBrush(col); FillRect(dc, &r, b); DeleteObject(b);
}
static void text(HDC dc, LPCWSTR s, int x, int y, int w, int h, DWORD col, UINT fl) {
	RECT r; r.left = S(x); r.top = S(y); r.right = S(x + w); r.bottom = S(y + h);
	SetTextColor(dc, col);
	DrawTextW(dc, s, -1, &r, fl | 0x24 /*VCENTER|SINGLELINE*/);
}
static void line(HDC dc, int x1, int y1, int x2, int y2, DWORD col, int width) {
	HGDIOBJ pen = CreatePen(0, width, col), old = SelectObject(dc, pen);
	MoveToEx(dc, x1, y1, 0); LineTo(dc, x2, y2);
	SelectObject(dc, old); DeleteObject(pen);
}
static void checkbox(HDC dc, int x, int y, int on, LPCWSTR label) {
	fill(dc, x, y, 20, 20, on ? COL_ACC : COL_GRID);
	if (!on) fill(dc, x + 2, y + 2, 16, 16, COL_PANEL);
	else text(dc, L"✓", x, y, 20, 20, 0x000000, 1);
	HGDIOBJ old = SelectObject(dc, g_font_b);
	text(dc, label, x + 28, y - 2, 400, 24, COL_TEXT, 0);
	SelectObject(dc, old);
}
static int band_x(int i) { return S(GX) + S(24) + i * (S(GW) - S(48)) / (NBAND - 1); }
static int eq_y(int v) { return S(GY) + (150 - v) * S(GH) / 300; }

static void paint(HDC dc) {
	static POINT pts[140];
	WCHAR b[64];
	SetBkMode(dc, 1);
	SelectObject(dc, g_font);
	fill(dc, 0, 0, CW, CH, COL_BG);
	// ---- 保存先
	text(dc, L"保存先", 16, 10, 56, 26, COL_TEXT, 0);
	fill(dc, 72, 10, 112, 26, c_dirmode == 0 ? COL_ACC_D : COL_BTN);
	text(dc, c_dirmode == 0 ? L"● 共有フォルダ" : L"共有フォルダ", 72, 10, 112, 26, c_dirmode == 0 ? COL_TEXT : COL_DIM, 1);
	fill(dc, 190, 10, 206, 26, c_dirmode == 1 ? COL_ACC_D : COL_BTN);
	text(dc, c_dirmode == 1 ? L"● プロジェクトと同じフォルダ" : L"プロジェクトと同じフォルダ", 190, 10, 206, 26, c_dirmode == 1 ? COL_TEXT : COL_DIM, 1);
	fill(dc, 402, 10, 150, 26, COL_BTN);
	text(dc, L"共有フォルダを選ぶ…", 402, 10, 150, 26, COL_TEXT, 1);
	fill(dc, 558, 10, 88, 26, COL_BTN);
	text(dc, L"フォルダを開く", 558, 10, 88, 26, COL_TEXT, 1);

	// ---- イコライザー
	if (g_has_eq) {
	fill(dc, 14, 44, 632, 220, COL_PANEL);
	checkbox(dc, 28, 58, c_eq_on, L"イコライザー");
	for (int i = 0; i < 4; i++) { fill(dc, g_btn[i].x, g_btn[i].y, g_btn[i].w, g_btn[i].h, COL_BTN); text(dc, g_btn[i].text, g_btn[i].x, g_btn[i].y, g_btn[i].w, g_btn[i].h, COL_TEXT, 1); }
	fill(dc, GX, GY, GW, GH, COL_BG);
	for (int db = -15; db <= 15; db += 5) {
		int y = eq_y(db * 10);
		line(dc, S(GX), y, S(GX + GW), y, db == 0 ? COL_DIM : COL_GRID, 1);
		wsprintfW(b, db > 0 ? L"+%d" : L"%d", db);
		RECT r; r.left = S(GX - 44); r.right = S(GX - 8); r.top = y - S(10); r.bottom = y + S(10);
		SetTextColor(dc, COL_DIM); DrawTextW(dc, b, -1, &r, 0x26 /*RIGHT|VCENTER|SINGLELINE*/);
	}
	text(dc, L"dB", GX - 44, GY - 24, 36, 18, COL_DIM, 2);
	for (int i = 0; i < NBAND; i++) {
		int x = band_x(i);
		line(dc, x, S(GY), x, S(GY + GH), COL_GRID, 1);
		RECT r; r.left = x - S(34); r.right = x + S(34); r.top = S(GY + GH + 4); r.bottom = S(GY + GH + 24);
		SetTextColor(dc, COL_DIM); DrawTextW(dc, BAND_LABEL[i], -1, &r, 0x25);
	}
	text(dc, L"低い音 ←  Hz  → 高い音", GX + GW - 240, GY + GH + 22, 240, 20, COL_DIM, 2);
	{
		// 8点を通るなめらかな曲線 (Catmull-Rom)
		DWORD ccol = c_eq_on ? COL_ACC : COL_DIM;
		int n = 0, zero = eq_y(0), top = S(GY), bot = S(GY + GH);
		pts[n].x = S(GX); pts[n].y = eq_y(c_eq[0]); n++;
		for (int i = 0; i < NBAND - 1; i++) {
			double p0 = eq_y(c_eq[i > 0 ? i - 1 : 0]), p1 = eq_y(c_eq[i]), p2 = eq_y(c_eq[i + 1]), p3 = eq_y(c_eq[i + 2 < NBAND ? i + 2 : NBAND - 1]);
			int x1 = band_x(i), x2 = band_x(i + 1);
			for (int k = 0; k < 16; k++) {
				double t = k / 16.0, t2 = t * t, t3 = t2 * t;
				double y = 0.5 * ((2 * p1) + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 + (-p0 + 3 * p1 - 3 * p2 + p3) * t3);
				int yi = (int)(y + 0.5);
				pts[n].x = x1 + (x2 - x1) * k / 16; pts[n].y = clampi(yi, top, bot); n++;
			}
		}
		pts[n].x = band_x(NBAND - 1); pts[n].y = eq_y(c_eq[NBAND - 1]); n++;
		pts[n].x = S(GX + GW); pts[n].y = eq_y(c_eq[NBAND - 1]); n++;
		int nc = n;
		pts[n].x = S(GX + GW); pts[n].y = zero; n++;
		pts[n].x = S(GX); pts[n].y = zero; n++;
		HBRUSH fb = CreateSolidBrush(c_eq_on ? COL_ACC_D : COL_GRID);
		HGDIOBJ ob = SelectObject(dc, fb), op = SelectObject(dc, GetStockObject(8 /*NULL_PEN*/));
		Polygon(dc, pts, n);
		SelectObject(dc, ob); SelectObject(dc, op); DeleteObject(fb);
		line(dc, S(GX), zero, S(GX + GW), zero, COL_DIM, 1);
		HGDIOBJ pen = CreatePen(0, S(2), ccol); op = SelectObject(dc, pen);
		Polyline(dc, pts, nc);
		HBRUSH hb = CreateSolidBrush(ccol); ob = SelectObject(dc, hb);
		for (int i = 0; i < NBAND; i++) {
			int x = band_x(i), y = eq_y(c_eq[i]), r = S(6);
			Ellipse(dc, x - r, y - r, x + r, y + r);
		}
		SelectObject(dc, ob); SelectObject(dc, op); DeleteObject(pen); DeleteObject(hb);
		for (int i = 0; i < NBAND; i++) {
			int x = band_x(i), y = eq_y(c_eq[i]);
			fmt_valw(b, c_eq[i], 10, 1);
			RECT r; r.left = x - S(30); r.right = x + S(30);
			if (c_eq[i] >= 0 && y - S(26) > top) { r.top = y - S(26); r.bottom = y - S(8); } else { r.top = y + S(8); r.bottom = y + S(26); }
			if (r.bottom > bot) { r.top = y - S(26); r.bottom = y - S(8); }
			SetTextColor(dc, COL_TEXT); DrawTextW(dc, b, -1, &r, 0x25);
		}
	}
	text(dc, L"点を上下にドラッグ（右クリックで0に戻す）", 28, GY + GH + 22, 330, 20, COL_DIM, 0);
	}

	// ---- コンプレッサー
	if (g_has_cp) {
	fill(dc, 14, CPT, 632, 180, COL_PANEL);
	checkbox(dc, 28, CPT + 14, c_cp_on, L"コンプレッサー（大きい音を抑えて音量差をならす）");
	DWORD scol = c_cp_on ? COL_ACC : COL_DIM;
	for (int i = 0; i < NSLIDER; i++) {
		int y = SLY + i * SLH;
		text(dc, g_sl[i].label, 28, y, 216, SLH, COL_TEXT, 0);
		fill(dc, SLX, y + SLH / 2 - 2, SLW, 4, COL_GRID);
		int pos = (*g_sl[i].val - g_sl[i].vmin) * SLW / (g_sl[i].vmax - g_sl[i].vmin);
		fill(dc, SLX, y + SLH / 2 - 2, pos, 4, scol);
		fill(dc, SLX + pos - 5, y + SLH / 2 - 9, 10, 18, scol);
		fmt_valw(b, *g_sl[i].val, g_sl[i].div, 0);
		text(dc, b, SLX + SLW + 10, y, 52, SLH, COL_TEXT, 0);
	}
	{
		// 入力→出力の折れ線 (閾値より上が比率ぶん寝る)
		fill(dc, CVX, CVY, CVS, CVS, COL_BG);
		int x0 = S(CVX), y1 = S(CVY + CVS), s = S(CVS);
		line(dc, x0, y1, x0 + s, y1 - s, COL_GRID, 1);
		int tp = s * c_thr / 100;
		int end = tp + (s - tp) * 100 / c_ratio;
		line(dc, x0 + tp, y1, x0 + tp, y1 - s, COL_GRID, 1);
		POINT p[3];
		p[0].x = x0; p[0].y = y1; p[1].x = x0 + tp; p[1].y = y1 - tp; p[2].x = x0 + s; p[2].y = y1 - end;
		HGDIOBJ pen = CreatePen(0, S(2), scol), op = SelectObject(dc, pen);
		Polyline(dc, p, 3);
		SelectObject(dc, op); DeleteObject(pen);
		text(dc, L"入力の大きさ →", CVX - 6, CVY + CVS + 2, CVS + 12, 18, COL_DIM, 1);
		text(dc, L"出力", CVX - 4, CVY - 20, 60, 18, COL_DIM, 0);
	}
	}

	// ---- 遅れ補正
	fill(dc, 14, RT, 632, 148, COL_PANEL);
	{
		text(dc, L"遅れ補正（録音を前にずらす）", 28, OFY, 216, SLH, COL_TEXT, 0);
		fill(dc, SLX, OFY + SLH / 2 - 2, SLW, 4, COL_GRID);
		int pos = c_off * SLW / 500;
		fill(dc, SLX, OFY + SLH / 2 - 2, pos, 4, COL_ACC);
		fill(dc, SLX + pos - 5, OFY + SLH / 2 - 9, 10, 18, COL_ACC);
		int f10 = c_off * g_ui_rate / (g_ui_scale * 100);
		wsprintfW(b, L"%d ms（約%d.%dフレーム）", c_off, f10 / 10, f10 % 10);
		text(dc, b, SLX + SLW + 10, OFY, 180, SLH, COL_TEXT, 0);
	}
	// ---- マイク
	{
		WCHAR nm[96];
		text(dc, L"マイク", 28, MICY, 216, 28, COL_TEXT, 0);
		fill(dc, 250, MICY, 262, 28, COL_BTN);
		mic_label(nm);
		text(dc, nm, 258, MICY, 230, 28, mic_found() ? COL_TEXT : 0x4060FF, 0x8000 /*END_ELLIPSIS*/);
		text(dc, L"▼", 490, MICY, 20, 28, COL_DIM, 1);
		fill(dc, 520, MICY, 112, 28, g_test ? COL_ACC_D : COL_BTN);
		text(dc, g_test ? L"テストを止める" : L"マイクテスト", 520, MICY, 112, 28, COL_TEXT, 1);
		text(dc, g_test ? L"声を出すとバーが伸びればOK" : L"入力レベル", 28, MTY - 4, 216, 20, COL_DIM, 0);
		fill(dc, 250, MTY, 382, 12, COL_BG);
		double lv = g_lvl_test;
		if (lv > 0) fill(dc, 250, MTY, (int)(382 * lv), 12, lv > 0.9 ? 0x30D0F0 : 0x4CC24C);
	}
	// ---- 無音カット
	checkbox(dc, 28, TRY, c_trim_head, L"最初の無音を切る");
	checkbox(dc, 250, TRY, c_trim_tail, L"最後の無音を切る");
	text(dc, L"声の前後は少し残します", 470, TRY - 2, 170, 24, COL_DIM, 0);
	checkbox(dc, 28, TRY2, c_split, L"途中の無音で分ける");
	{
		DWORD gcol = c_split ? COL_ACC : COL_DIM;
		int gy = TRY2 - 2, gh = 24;
		fill(dc, SLX, gy + gh / 2 - 2, SLW, 4, COL_GRID);
		int pos = (c_gap - 300) * SLW / 2700;
		fill(dc, SLX, gy + gh / 2 - 2, pos, 4, gcol);
		fill(dc, SLX + pos - 5, gy + gh / 2 - 9, 10, 18, gcol);
		wsprintfW(b, L"%d.%d秒以上の無音で", c_gap / 1000, (c_gap % 1000) / 100);
		text(dc, b, SLX + SLW + 10, gy, 180, gh, c_split ? COL_TEXT : COL_DIM, 0);
	}

	for (int i = 4; i < 6; i++) {
		if (i == 4 && !g_has_eq && !g_has_cp) continue;
		fill(dc, g_btn[i].x, BTNY, g_btn[i].w, g_btn[i].h, i == 4 ? COL_ACC_D : COL_BTN); text(dc, g_btn[i].text, g_btn[i].x, BTNY, g_btn[i].w, g_btn[i].h, COL_TEXT, 1);
	}
}

static int in_rect(int mx, int my, int x, int y, int w, int h) { return mx >= S(x) && mx < S(x + w) && my >= S(y) && my < S(y + h); }

static void drag_eq(int mx, int my) {
	int best = 0, bd = 1 << 30;
	for (int i = 0; i < NBAND; i++) { int d = mx - band_x(i); if (d < 0) d = -d; if (d < bd) { bd = d; best = i; } }
	int v = 150 - (my - S(GY)) * 300 / S(GH);
	v = clampi(v, -150, 150);
	v = (v >= 0 ? (v + 2) / 5 : -((-v + 2) / 5)) * 5;   // 0.5dB 刻み
	c_eq[best] = v;
	c_eq_on = 1;
}
static void drag_slider(int i, int mx) {
	int v = g_sl[i].vmin + (mx - S(SLX)) * (g_sl[i].vmax - g_sl[i].vmin) / S(SLW);
	*g_sl[i].val = clampi(v, g_sl[i].vmin, g_sl[i].vmax);
	c_cp_on = 1;
}

static void test_stop() {
	if (!g_test) return;
	g_test = 0;
	if (g_set) KillTimer(g_set, 7);
	audio_stop();
	g_lvl_test = 0;
}
static void test_start() {
	if (g_test || g_rec || g_wi) return;
	if (!audio_start(48000)) { msgbox(L"マイクを開けませんでした。別のマイクを選んでみてください。"); return; }
	g_test = 1;
	SetTimer(g_set, 7, 50, 0);
}
static void choose_mic(HWND hwnd) {
	void* m = CreatePopupMenu();
	AppendMenuW(m, c_mic[0] ? 0 : 0x8 /*MF_CHECKED*/, 1, L"Windowsの既定のマイク");
	AppendMenuW(m, 0x800 /*MF_SEPARATOR*/, 0, 0);
	UINT n = waveInGetNumDevs();
	static WCHAR names[64][32];
	for (UINT i = 0; i < n && i < 64; i++) {
		WAVEINCAPSW caps; memset(&caps, 0, sizeof(caps));
		if (waveInGetDevCapsW(i, &caps, sizeof(caps)) != 0) continue;
		wcopy(names[i], caps.szPname, 32);
		AppendMenuW(m, (c_mic[0] && wsame(c_mic, names[i])) ? 0x8 : 0, 2 + i, names[i]);
	}
	if (n == 0) AppendMenuW(m, 0x1 /*MF_GRAYED*/, 0, L"（マイクが見つかりません）");
	POINT p; p.x = S(250); p.y = S(MICY + 28);
	ClientToScreen(hwnd, &p);
	int id = (int)TrackPopupMenu(m, 0x180 /*RETURNCMD|NONOTIFY*/, p.x, p.y, 0, hwnd, 0);
	DestroyMenu(m);
	if (id <= 0) return;
	if (id == 1) c_mic[0] = 0; else wcopy(c_mic, names[id - 2], 64);
	save_cfg();
	if (g_test) { test_stop(); test_start(); }
}

static void drag_gap(int mx) {
	int v = 300 + (mx - S(SLX)) * 2700 / S(SLW);
	c_gap = clampi((v + 50) / 100 * 100, 300, 3000);   // 0.1 秒刻み
	c_split = 1;
}

static void drag_off(int mx) {
	int v = (mx - S(SLX)) * 500 / S(SLW);
	c_off = clampi((v + 2) / 5 * 5, 0, 500);   // 5ms 刻み
}

static LRESULT setproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	int mx = (int)(short)(lp & 0xFFFF), my = (int)(short)((lp >> 16) & 0xFFFF);
	switch (msg) {
	case 0x0014: return 1;   // WM_ERASEBKGND
	case 0x000F: {
		PAINTSTRUCT ps;
		HDC dc = BeginPaint(hwnd, &ps);
		RECT rc; GetClientRect(hwnd, &rc);
		HDC mem = CreateCompatibleDC(dc);
		HGDIOBJ bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom), old = SelectObject(mem, bmp);
		paint(mem);
		BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, 0x00CC0020);
		SelectObject(mem, old); DeleteObject(bmp); DeleteDC(mem);
		EndPaint(hwnd, &ps);
		return 0;
	}
	case 0x0201: // WM_LBUTTONDOWN
		if (in_rect(mx, my, 72, 10, 112, 26)) { c_dirmode = 0; save_cfg(); }
		else if (in_rect(mx, my, 190, 10, 206, 26)) { c_dirmode = 1; save_cfg(); }
		else if (in_rect(mx, my, 402, 10, 150, 26)) { menu_choose_dir(0); }
		else if (in_rect(mx, my, 558, 10, 88, 26)) { menu_open_dir(0); }
		else if (g_has_eq && in_rect(mx, my, 28, 54, 200, 28)) { c_eq_on = !c_eq_on; save_cfg(); }
		else if (g_has_cp && in_rect(mx, my, 28, CPT + 10, 460, 28)) { c_cp_on = !c_cp_on; save_cfg(); }
		else if (in_rect(mx, my, 28, TRY2 - 2, 210, 24)) { c_split = !c_split; save_cfg(); }
		else if (in_rect(mx, my, SLX - 8, TRY2 - 4, SLW + 16, 28)) { g_drag = 101; SetCapture(hwnd); drag_gap(mx); }
		else if (in_rect(mx, my, 28, TRY - 2, 210, 24)) { c_trim_head = !c_trim_head; save_cfg(); }
		else if (in_rect(mx, my, 250, TRY - 2, 210, 24)) { c_trim_tail = !c_trim_tail; save_cfg(); }
		else if (g_has_eq && in_rect(mx, my, GX, GY - 8, GW, GH + 16)) { g_drag = 1; SetCapture(hwnd); drag_eq(mx, my); }
		else if (g_has_cp && in_rect(mx, my, SLX - 8, SLY, SLW + 16, SLH * NSLIDER)) {
			int i = (my - S(SLY)) / S(SLH);
			if (i >= 0 && i < NSLIDER) { g_drag = 2 + i; SetCapture(hwnd); drag_slider(i, mx); }
		} else if (in_rect(mx, my, SLX - 8, OFY, SLW + 16, SLH)) { g_drag = 100; SetCapture(hwnd); drag_off(mx); }
		else if (in_rect(mx, my, 250, MICY, 262, 28)) { choose_mic(hwnd); }
		else if (in_rect(mx, my, 520, MICY, 112, 28)) { if (g_test) test_stop(); else test_start(); }
		else {
			for (int i = 0; i < 6; i++) if ((i < 4 ? g_has_eq : (i == 5 || g_has_eq || g_has_cp)) && in_rect(mx, my, g_btn[i].x, i < 4 ? g_btn[i].y : BTNY, g_btn[i].w, g_btn[i].h)) {
				if (i < 4) { for (int k = 0; k < NBAND; k++) c_eq[k] = PRESET[i][k]; c_eq_on = 1; save_cfg(); }
				else if (i == 4) { save_cfg(); apply_to_selected(); }
				else { test_stop(); ShowWindow(hwnd, 0); }
			}
		}
		InvalidateRect(hwnd, 0, 0);
		return 0;
	case 0x0200: // WM_MOUSEMOVE
		if (g_drag == 1) { drag_eq(mx, my); InvalidateRect(hwnd, 0, 0); }
		else if (g_drag == 100) { drag_off(mx); InvalidateRect(hwnd, 0, 0); }
		else if (g_drag == 101) { drag_gap(mx); InvalidateRect(hwnd, 0, 0); }
		else if (g_drag >= 2) { drag_slider(g_drag - 2, mx); InvalidateRect(hwnd, 0, 0); }
		return 0;
	case 0x0202: // WM_LBUTTONUP
		if (g_drag) { g_drag = 0; ReleaseCapture(); save_cfg(); }
		return 0;
	case 0x0204: // WM_RBUTTONDOWN : そのバンドを0に戻す
		if (g_has_eq && in_rect(mx, my, GX, GY - 8, GW, GH + 16)) {
			int best = 0, bd = 1 << 30;
			for (int i = 0; i < NBAND; i++) { int d = mx - band_x(i); if (d < 0) d = -d; if (d < bd) { bd = d; best = i; } }
			c_eq[best] = 0; save_cfg(); InvalidateRect(hwnd, 0, 0);
		}
		return 0;
	case 0x0010: // WM_CLOSE
		test_stop();
		ShowWindow(hwnd, 0);
		return 0;
	case 0x0113: // WM_TIMER : テストのメーター
		if (wp == 7 && g_test) {
			int p = g_peak_now; g_peak_now = 0;
			double nl = level01(p);
			g_lvl_test = nl > g_lvl_test ? nl : (g_lvl_test > 0.06 ? g_lvl_test - 0.06 : 0);
			InvalidateRect(hwnd, 0, 0);
		}
		return 0;
	}
	return DefWindowProcW(hwnd, msg, wp, lp);
}

static void menu_settings(void*) {
	if (!g_edit) return;
	load_cfg();
	detect_effects();
	{
		EDIT_INFO_HEAD info;
		memset(&info, 0, sizeof(info));
		g_edit->get_edit_info(&info, sizeof(info));
		if (info.rate > 0 && info.scale > 0) { g_ui_rate = info.rate; g_ui_scale = info.scale; }
	}
	HWND host = g_edit->get_host_app_window();
	if (!g_set) {
		WNDCLASSEXW wc;
		memset(&wc, 0, sizeof(wc));
		wc.cbSize = sizeof(wc);
		wc.lpfnWndProc = setproc;
		wc.hInstance = g_hinst;
		wc.hCursor = LoadCursorW(0, (LPCWSTR)32512);
		wc.lpszClassName = L"AfrecoRecSettings";
		RegisterClassExW(&wc);
		g_set = CreateWindowExW(0, L"AfrecoRecSettings", L"アフレコ録音の設定", 0x80C80000 /*POPUP|CAPTION|SYSMENU*/, 0, 0, 100, 100, host, 0, g_hinst, 0);
		if (!g_set) { msgbox(L"設定ウィンドウを作成できませんでした。"); return; }
		int dpi = (int)GetDpiForWindow(g_set);
		if (dpi >= 96 && dpi <= 480) g_dpi = dpi;
		g_font = CreateFontW(-S(13), 0, 0, 0, 400, 0, 0, 0, 1, 0, 0, 5, 0, L"Yu Gothic UI");
		g_font_b = CreateFontW(-S(14), 0, 0, 0, 700, 0, 0, 0, 1, 0, 0, 5, 0, L"Yu Gothic UI");
		RECT r; r.left = 0; r.top = 0; r.right = S(CW); r.bottom = S(CH);
		AdjustWindowRectEx(&r, 0x80C80000, 0, 0);
		RECT hr; hr.left = hr.top = 100; hr.right = 900; hr.bottom = 700;
		GetWindowRect(host, &hr);
		int w = r.right - r.left, h = r.bottom - r.top;
		SetWindowPos(g_set, 0, hr.left + (hr.right - hr.left - w) / 2, hr.top + (hr.bottom - hr.top - h) / 2, w, h, 0x0014 /*NOZORDER|NOACTIVATE*/);
	}
	ShowWindow(g_set, 5);
	SetForegroundWindow(g_set);
	InvalidateRect(g_set, 0, 0);
}

static void menu_apply_selected(void*) { if (g_edit) apply_to_selected(); }

//---------------------------------------------------------------------------
static bool layer_free(EDIT_SECTION* e, int layer, int start, int len) {
	OBJECT_HANDLE o = e->find_object(layer, start);
	if (!o) return true;
	OBJECT_LAYER_FRAME lf = e->get_object_layer_frame(o);
	return lf.start > start + len - 1;
}

static int g_fx_fail;
static double g_lvl_rec;
static int g_ticks;
static int g_placed;
static void insert_proc(void*, EDIT_SECTION* e) {
	g_obj = 0; g_fx_fail = 0; g_placed = 0;
	if (g_nseg >= 2) {
		for (int li = 0; li < 40 && !g_obj; li++) {
			int layer = g_layer + li, fits = 1;
			for (int i = 0; i < g_nseg && fits; i++) fits = layer_free(e, layer, g_start_frame + g_seg[i].f, g_seg[i].len);
			if (!fits) continue;
			for (int i = 0; i < g_nseg; i++) {
				OBJECT_HANDLE o = e->create_object_from_media_file(g_seg_path[i], layer, g_start_frame + g_seg[i].f, g_seg[i].len);
				if (!o) continue;
				if (!g_obj) g_obj = o;
				g_placed++;
				g_fx_fail += apply_effects(e, o);
			}
			g_obj_layer = layer;
		}
		if (g_obj) e->set_focus_object(g_obj);
		return;
	}
	for (int i = 0; i < 40 && !g_obj; i++) {
		int layer = g_layer + i;
		if (!layer_free(e, layer, g_start_frame, g_len_frames)) continue;
		g_obj = e->create_object_from_media_file(g_path, layer, g_start_frame, g_len_frames);
		g_obj_layer = layer;
	}
	if (g_obj) { e->set_focus_object(g_obj); g_fx_fail = apply_effects(e, g_obj); }
}

static void try_insert() {
	KillTimer(g_wnd, TIMER_INSERT);
	bool ok = g_edit->call_edit_section_param(0, insert_proc);
	if (!ok) {   // 再生停止直後などで編集できない間は少し待って再試行
		if (++g_retry < 50) { SetTimer(g_wnd, TIMER_INSERT, 100, 0); return; }
		wsprintfW(g_msg, L"タイムラインに配置できませんでした。\n録音ファイルは保存されています:\n%s", g_nseg >= 2 ? g_outdir : g_path);
		msgbox(g_msg);
		return;
	}
	if (!g_obj) {
		wsprintfW(g_msg, L"空いているレイヤーが見つからず配置できませんでした。\n録音ファイルは保存されています:\n%s", g_nseg >= 2 ? g_outdir : g_path);
		msgbox(g_msg);
	} else if (g_nseg >= 2 && g_placed < g_nseg) {
		wsprintfW(g_msg, L"%d 個に分けたうち %d 個しか配置できませんでした。\n録音ファイルは保存されています:\n%s", g_nseg, g_placed, g_outdir);
		msgbox(g_msg);
	} else if (g_fx_fail) {
		msgbox(L"録音は配置しましたが、エフェクトを付けられませんでした。Utsbox のイコライザー／コンプレッサーが入っているか確認してください。");
	}
}

static void finish() {
	if (!g_rec) return;
	g_rec = 0;
	KillTimer(g_wnd, TIMER_POLL);
	ShowWindow(g_wnd, 0);
	audio_stop();
	int silent = g_peak_max < 40;   // 約 -58dB 未満 = ほぼ無音
	DWORD bytes = finalize_file();
	if (bytes < 2) {
		DeleteFileW(g_path);
		msgbox(L"音声が録音されませんでした。設定画面の「マイク」で使うマイクを選び、「マイクテスト」で声に反応するか確かめてください。");
		return;
	}
	if (g_nseg < 2) {
		long long samples = bytes / 2;
		long long den = (long long)g_scale * g_sr;
		g_len_frames = (int)((samples * g_rate + den - 1) / den);
		if (g_len_frames < 1) g_len_frames = 1;
		g_start_frame += g_head_frames;   // 切った頭のぶん後ろに置いて映像とのタイミングを保つ
	}
	g_retry = 0;
	try_insert();
	if (g_nseg >= 2) { for (int i = 0; i < g_nseg; i++) hist_add(g_seg_path[i]); }
	else hist_add(g_path);
	if (g_out_fallback) {
		wsprintfW(g_msg, L"プロジェクトがまだ保存されていないため、録音は共有フォルダに保存しました:\n%s\n\nプロジェクトを保存すると、次の録音からプロジェクトと同じフォルダに保存されます。", g_outdir);
		msgbox(g_msg);
	}
	if (silent) {
		WCHAR nm[96]; mic_label(nm);
		wsprintfW(g_msg, L"録音した音がほぼ無音でした。\n使ったマイク: %s\n\n「編集 > アフレコ録音 > エフェクト設定」の「マイク」で別のマイクを選び、「マイクテスト」で声に反応するか確かめてください。", nm);
		msgbox(g_msg);
	}
}

static LRESULT wndproc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	switch (msg) {
	case 0x0113: // WM_TIMER
		if (wp == TIMER_POLL && g_rec) {
			{
				int p = g_peak_now; g_peak_now = 0;
				double nl = level01(p);
				g_lvl_rec = nl > g_lvl_rec ? nl : (g_lvl_rec > 0.02 ? g_lvl_rec - 0.02 : 0);
				if ((++g_ticks & 1) == 0) InvalidateRect(hwnd, 0, 0);
			}
			int st = g_edit->get_edit_state();
			if (!g_seen_play) {
				if (st == EDIT_STATE_PLAY) { g_seen_play = 1; QueryPerformanceCounter(&g_tplay); }
			} else if (st != EDIT_STATE_PLAY) {
				finish();   // 再生が止まったら録音も終了
			}
		} else if (wp == TIMER_INSERT) {
			try_insert();
		}
		return 0;

	case WM_APP_SPACE:
		send_space();
		return 0;
	case 0x0201: // WM_LBUTTONDOWN : 録音中表示をクリックで停止
		if (g_rec) {
			if (g_edit->get_edit_state() == EDIT_STATE_PLAY) send_space();
			finish();
		}
		return 0;
	case 0x0021: // WM_MOUSEACTIVATE
		return 3; // MA_NOACTIVATE
	case 0x0014: // WM_ERASEBKGND
		return 1;
	case 0x000F: { // WM_PAINT
		PAINTSTRUCT ps;
		HDC dc = BeginPaint(hwnd, &ps);
		RECT rc; GetClientRect(hwnd, &rc);
		FillRect(dc, &rc, g_brush);
		SetBkMode(dc, 1);
		int noinput = g_ticks > 100 && g_peak_max < 40;   // 1.5秒たっても入力なし
		SetTextColor(dc, noinput ? 0x30E0FF : 0xFFFFFF);
		HGDIOBJ old = SelectObject(dc, GetStockObject(17 /*DEFAULT_GUI_FONT*/));
		RECT tr = rc; tr.bottom = rc.top + (rc.bottom - rc.top) * 6 / 10;
		DrawTextW(dc, noinput ? L"● 録音中：マイクに音が入っていません" : L"● 録音中（クリックで停止）", -1, &tr, 0x25 /*CENTER|VCENTER|SINGLELINE*/);
		SelectObject(dc, old);
		int w = rc.right - rc.left, h = rc.bottom - rc.top;
		RECT mb; mb.left = w / 25; mb.right = w - w / 25; mb.top = h * 64 / 100; mb.bottom = h * 84 / 100;
		HBRUSH bk = CreateSolidBrush(0x101060); FillRect(dc, &mb, bk); DeleteObject(bk);
		if (g_lvl_rec > 0) {
			RECT mf = mb; mf.right = mb.left + (LONG)((mb.right - mb.left) * g_lvl_rec);
			HBRUSH gb = CreateSolidBrush(g_lvl_rec > 0.9 ? 0x30D0F0 : 0x4CC24C); FillRect(dc, &mf, gb); DeleteObject(gb);
		}
		EndPaint(hwnd, &ps);
		return 0;
	}
	}
	return DefWindowProcW(hwnd, msg, wp, lp);
}

static bool ensure_window() {
	if (g_wnd) return true;
	g_brush = CreateSolidBrush(0x2020D0);   // 赤 (BGR)
	WNDCLASSEXW wc;
	memset(&wc, 0, sizeof(wc));
	wc.cbSize = sizeof(wc);
	wc.lpfnWndProc = wndproc;
	wc.hInstance = g_hinst;
	wc.lpszClassName = L"AfrecoRecIndicator";
	RegisterClassExW(&wc);
	g_wnd = CreateWindowExW(0x08000088 /*NOACTIVATE|TOOLWINDOW|TOPMOST*/, L"AfrecoRecIndicator", L"", 0x80000000 /*WS_POPUP*/,
		0, 0, 300, 48, g_edit->get_host_app_window(), 0, g_hinst, 0);
	return g_wnd != 0;
}

static void start() {
	int st = g_edit->get_edit_state();
	if (st == EDIT_STATE_SAVE) { msgbox(L"ファイル出力中は録音できません。"); return; }
	if (!ensure_window()) { msgbox(L"ウィンドウを作成できませんでした。"); return; }
	test_stop();
	detect_effects();

	EDIT_INFO_HEAD info;
	memset(&info, 0, sizeof(info));
	g_edit->get_edit_info(&info, sizeof(info));
	g_sr = info.sample_rate > 0 ? info.sample_rate : 48000;
	g_rate = info.rate > 0 ? info.rate : 30;
	g_scale = info.scale > 0 ? info.scale : 1;
	g_start_frame = info.frame;
	g_layer = info.layer;

	resolve_outdir();
	SYSTEMTIME t; GetLocalTime(&t);
	wsprintfW(g_path, L"%s\\rec_%04d%02d%02d_%02d%02d%02d.wav", g_outdir, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
	g_file = CreateFileW(g_path, 0xC0000000, 1, 0, 2 /*CREATE_ALWAYS*/, 0x80, 0);
	if (g_file == (HANDLE)-1) {
		g_file = 0;
		wsprintfW(g_msg, L"録音ファイルを作成できませんでした:\n%s", g_path);
		msgbox(g_msg);
		return;
	}
	write_header(g_file, 0, g_sr);

	QueryPerformanceFrequency(&g_qpf);
	if (!audio_start(g_sr)) {
		CloseHandle(g_file); g_file = 0; DeleteFileW(g_path);
		msgbox(L"マイクを開けませんでした。設定画面の「マイク」で別のマイクを選んでください。");
		return;
	}
	g_rec = 1;
	g_ticks = 0; g_lvl_rec = 0;
	g_seen_play = 0; g_tplay = 0;
	if (st == EDIT_STATE_PLAY) { g_seen_play = 1; g_tplay = g_t0; }

	RECT r; r.left = r.top = 0; r.right = 800; r.bottom = 600;
	GetWindowRect(g_edit->get_host_app_window(), &r);
	{
		int dpi = (int)GetDpiForWindow(g_edit->get_host_app_window());
		if (dpi < 96 || dpi > 480) dpi = 96;
		int ww = 300 * dpi / 96, wh = 48 * dpi / 96;
		SetWindowPos(g_wnd, (HWND)-1, r.left + (r.right - r.left - ww) / 2, r.top + 4, ww, wh, 0x0050 /*NOACTIVATE|SHOWWINDOW*/);
	}
	SetTimer(g_wnd, TIMER_POLL, 15, 0);
	if (st != EDIT_STATE_PLAY) PostMessageW(g_wnd, WM_APP_SPACE, 0, 0);   // メニューが閉じてから再生開始
}

static void menu_toggle(void*) {
	if (!g_edit) return;
	if (g_rec) {
		if (g_edit->get_edit_state() == EDIT_STATE_PLAY) send_space();
		finish();
	} else {
		start();
	}
}

static void menu_choose_dir(void*) {
	static WCHAR disp[300], sel[300];
	BROWSEINFOW bi;
	memset(&bi, 0, sizeof(bi));
	bi.hwndOwner = g_edit ? g_edit->get_host_app_window() : 0;
	bi.pszDisplayName = disp;
	bi.lpszTitle = L"録音ファイルの保存先フォルダを選んでください";
	bi.ulFlags = 0x41;   // RETURNONLYFSDIRS | NEWDIALOGSTYLE
	void* pidl = SHBrowseForFolderW(&bi);
	if (!pidl) return;
	if (SHGetPathFromIDListW(pidl, sel) && sel[0]) {
		int i = 0; for (; sel[i] && i < 289; i++) g_dir[i] = sel[i]; g_dir[i] = 0;
		save_dir();
	}
	CoTaskMemFree(pidl);
}

static void menu_open_dir(void*) {
	resolve_outdir();
	ShellExecuteW(0, L"open", g_outdir, 0, 0, 1);
}


//---------------------------------------------------------------------------
// 使わなかった録音の削除
//  対象: ① プロジェクトと同じフォルダの rec_*.wav  ② このプロジェクトで録音した記録が残っているファイル
//  使っているかどうか: 保存済みのプロジェクトファイル＋今開いているシーンのオブジェクトにファイル名が出てくるか
//  削除はごみ箱へ移動 (元に戻せる)
static WCHAR g_hist[300];
static void hist_path() {
	ini_path();
	int dot = -1, i = 0;
	for (; g_ini[i]; i++) { if (g_ini[i] == L'.') dot = i; if (g_ini[i] == L'\\') dot = -1; }
	if (dot < 0) dot = i;
	int k = 0; for (; k < dot && k < 270; k++) g_hist[k] = g_ini[k];
	const WCHAR* suf = L"_history.ini"; for (int j = 0; suf[j]; j++) g_hist[k++] = suf[j];
	g_hist[k] = 0;
	if (GetFileAttributesW(g_hist) == 0xFFFFFFFF) {   // 日本語パス用に UTF-16 で作る
		HANDLE h = CreateFileW(g_hist, 0x40000000, 0, 0, 1 /*CREATE_NEW*/, 0x80, 0);
		if (h != (HANDLE)-1) { WORD bom = 0xFEFF; DWORD w; WriteFile(h, &bom, 2, &w, 0); CloseHandle(h); }
	}
}
static void hist_add(LPCWSTR wav) {
	if (!wav || !wav[0] || !g_projpath[0]) return;
	if (GetFileAttributesW(wav) == 0xFFFFFFFF) return;
	hist_path();
	WritePrivateProfileStringW(L"files", wav, g_projpath, g_hist);
}

struct WFD { DWORD attr; DWORD ft[6]; DWORD szHi, szLo; DWORD r0, r1; WCHAR name[260]; WCHAR alt[14]; DWORD pad[8]; };

#define CL_MAX 4000
#define CL_PATH 320
static WCHAR (*g_cl)[CL_PATH];     // 候補のフルパス
static int g_ncl;
static WCHAR* g_ref;               // 使っているファイル名を探す文字列 (プロジェクト＋シーン)
static SIZE_T g_refn, g_refcap;

static WCHAR lowc(WCHAR c) { return (c >= L'A' && c <= L'Z') ? (WCHAR)(c + 32) : c; }
static const WCHAR* fname_of(const WCHAR* p) { const WCHAR* f = p; for (; *p; p++) if (*p == L'\\' || *p == L'/') f = p + 1; return f; }
static int ref_has(const WCHAR* name) {
	SIZE_T n = 0; while (name[n]) n++;
	if (!n || !g_ref) return 0;
	for (SIZE_T i = 0; i + n <= g_refn; i++) {
		SIZE_T k = 0;
		while (k < n && lowc(g_ref[i + k]) == lowc(name[k])) k++;
		if (k == n) return 1;
	}
	return 0;
}
static void ref_add_utf8(const char* s, int len) {
	if (!s || len <= 0 || !g_ref) return;
	int need = MultiByteToWideChar(65001, 0, s, len, 0, 0);
	if (need <= 0 || g_refn + need + 2 > g_refcap) return;
	MultiByteToWideChar(65001, 0, s, len, g_ref + g_refn, need);
	g_refn += need;
	g_ref[g_refn++] = L'\n';
}
static int cl_add(const WCHAR* path) {
	if (g_ncl >= CL_MAX) return 0;
	for (int i = 0; i < g_ncl; i++) if (lstrcmpiW(g_cl[i], path) == 0) return 0;
	wcopy(g_cl[g_ncl++], path, CL_PATH);
	return 1;
}
static int g_scan_ok;
static void scan_proc(void*, EDIT_SECTION* e) {
	g_scan_ok = 1;
	for (int layer = 0; layer < 1000; layer++) {
		int f = 0;
		for (int guard = 0; guard < 100000; guard++) {
			OBJECT_HANDLE o = e->find_object(layer, f);
			if (!o) break;
			OBJECT_LAYER_FRAME lf = e->get_object_layer_frame(o);
			LPCSTR a = e->get_object_alias(o);
			if (a) { int n = 0; while (a[n]) n++; ref_add_utf8(a, n); }
			if (lf.end < f) break;
			f = lf.end + 1;
		}
	}
}

static void menu_cleanup(void*) {
	if (!g_edit) return;
	if (g_rec) { msgbox(L"録音中は削除できません。録音を止めてからもう一度実行してください。"); return; }
	if (g_edit->get_edit_state() != EDIT_STATE_EDIT) { msgbox(L"再生中・出力中は実行できません。停止してからもう一度実行してください。"); return; }
	g_edit->call_edit_section_param(0, proj_proc);
	if (!g_projpath[0] || GetFileAttributesW(g_projpath) == 0xFFFFFFFF) {
		msgbox(L"プロジェクトがまだ保存されていません。\nどの録音を使っているか判断できないので、先にプロジェクトを保存してください。");
		return;
	}
	if (!g_cl) g_cl = (WCHAR(*)[CL_PATH])VirtualAlloc(0, sizeof(WCHAR) * CL_PATH * CL_MAX, 0x3000, 4);
	if (!g_cl) return;
	g_ncl = 0;

	// ① プロジェクトと同じフォルダの rec_*.wav
	WCHAR pdir[300], pat[340], full[CL_PATH];
	int last = -1; for (int i = 0; g_projpath[i]; i++) if (g_projpath[i] == L'\\' || g_projpath[i] == L'/') last = i;
	{ int i = 0; for (; i < last && i < 299; i++) pdir[i] = g_projpath[i]; pdir[i] = 0; }
	if (last > 0) {
		wsprintfW(pat, L"%s\\rec_*.wav", pdir);
		static WFD fd;
		HANDLE h = FindFirstFileW(pat, &fd);
		if (h != (HANDLE)-1) {
			do { if (!(fd.attr & 0x10)) { wsprintfW(full, L"%s\\%s", pdir, fd.name); cl_add(full); } } while (FindNextFileW(h, &fd));
			FindClose(h);
		}
	}
	// ② このプロジェクトで録音した記録 (共有フォルダに保存した分)
	hist_path();
	const DWORD HB = 1 << 20;
	WCHAR* keys = (WCHAR*)VirtualAlloc(0, HB * sizeof(WCHAR), 0x3000, 4);
	if (keys) {
		GetPrivateProfileStringW(L"files", 0, L"", keys, HB, g_hist);
		static WCHAR val[300];
		for (WCHAR* k = keys; *k; ) {
			int len = 0; while (k[len]) len++;
			if (GetFileAttributesW(k) == 0xFFFFFFFF) {
				WritePrivateProfileStringW(L"files", k, 0, g_hist);   // もう無いファイルの記録は消す
			} else {
				GetPrivateProfileStringW(L"files", k, L"", val, 300, g_hist);
				if (lstrcmpiW(val, g_projpath) == 0) cl_add(k);
			}
			k += len + 1;
		}
		VirtualFree(keys, 0, 0x8000);
	}
	if (g_ncl == 0) { msgbox(L"このプロジェクトの録音ファイルが見つかりませんでした。"); return; }

	// 使っているファイル名を集める: 保存済みのプロジェクトファイル＋今のシーン
	g_refcap = 0; g_refn = 0;
	HANDLE pf = CreateFileW(g_projpath, 0x80000000, 3, 0, 3 /*OPEN_EXISTING*/, 0x80, 0);
	if (pf == (HANDLE)-1) { msgbox(L"プロジェクトファイルを読み込めませんでした。"); return; }
	INT64 psz = 0; GetFileSizeEx(pf, &psz);
	if (psz <= 0 || psz > 512LL * 1024 * 1024) { CloseHandle(pf); msgbox(L"プロジェクトファイルを読み込めませんでした。"); return; }
	char* raw = (char*)VirtualAlloc(0, (SIZE_T)psz + 1, 0x3000, 4);
	g_refcap = (SIZE_T)psz + 8 * 1024 * 1024;
	g_ref = (WCHAR*)VirtualAlloc(0, g_refcap * sizeof(WCHAR), 0x3000, 4);
	int read_ok = 0;
	if (raw && g_ref) {
		DWORD got = 0; INT64 tot = 0;
		while (tot < psz && ReadFile(pf, raw + tot, (DWORD)((psz - tot) > 0x10000000 ? 0x10000000 : (psz - tot)), &got, 0) && got) tot += got;
		read_ok = tot == psz;
		if (read_ok) ref_add_utf8(raw, (int)psz);
	}
	CloseHandle(pf);
	if (raw) VirtualFree(raw, 0, 0x8000);
	g_scan_ok = 0;
	if (read_ok) g_edit->call_edit_section_param(0, scan_proc);
	if (!read_ok || !g_scan_ok || g_refn == 0) {
		if (g_ref) { VirtualFree(g_ref, 0, 0x8000); g_ref = 0; }
		msgbox(L"プロジェクトの内容を確認できなかったので、何も削除していません。");
		return;
	}

	// 使っていないものを残す
	int nun = 0; INT64 bytes = 0;
	for (int i = 0; i < g_ncl; i++) {
		if (ref_has(fname_of(g_cl[i]))) continue;
		HANDLE h = CreateFileW(g_cl[i], 0x80000000, 7, 0, 3, 0x80, 0);
		if (h != (HANDLE)-1) { INT64 sz = 0; GetFileSizeEx(h, &sz); bytes += sz; CloseHandle(h); }
		if (nun != i) wcopy(g_cl[nun], g_cl[i], CL_PATH);
		nun++;
	}
	int total = g_ncl;
	VirtualFree(g_ref, 0, 0x8000); g_ref = 0;
	if (nun == 0) {
		wsprintfW(g_msg, L"このプロジェクトの録音 %d 件はすべて使われています。削除するものはありません。", total);
		msgbox(g_msg);
		return;
	}

	// 確認
	int mb10 = (int)(bytes * 10 / (1024 * 1024));
	int p = wsprintfW(g_msg, L"使っていない録音が %d 件（合計 %d.%d MB）見つかりました。\n（このプロジェクトの録音 %d 件中）\n\n", nun, mb10 / 10, mb10 % 10, total);
	int show = nun < 10 ? nun : 10;
	for (int i = 0; i < show && p < 800; i++) p += wsprintfW(g_msg + p, L"・%s\n", fname_of(g_cl[i]));
	if (nun > show) p += wsprintfW(g_msg + p, L"…ほか %d 件\n", nun - show);
	wsprintfW(g_msg + p, L"\nごみ箱へ移動します（あとで元に戻せます）。よろしいですか？\n\n※ほかのシーンに保存していない変更がある場合は、先にプロジェクトを保存してください。");
	if (MessageBoxW(g_edit->get_host_app_window(), g_msg, TITLE, 0x24 /*YESNO|QUESTION*/) != 6) return;

	// ごみ箱へ
	SIZE_T need = 1;
	for (int i = 0; i < nun; i++) { SIZE_T n = 0; while (g_cl[i][n]) n++; need += n + 1; }
	WCHAR* list = (WCHAR*)VirtualAlloc(0, need * sizeof(WCHAR), 0x3000, 4);
	if (!list) return;
	SIZE_T o = 0;
	for (int i = 0; i < nun; i++) { for (SIZE_T k = 0; g_cl[i][k]; k++) list[o++] = g_cl[i][k]; list[o++] = 0; }
	list[o] = 0;
	SHFILEOPSTRUCTW op; memset(&op, 0, sizeof(op));
	op.hwnd = g_edit->get_host_app_window();
	op.wFunc = 3;            // FO_DELETE
	op.pFrom = list;
	op.fFlags = 0x40 | 0x10 | 0x400 | 0x4;   // ALLOWUNDO | NOCONFIRMATION | NOERRORUI | SILENT
	int r = SHFileOperationW(&op);
	VirtualFree(list, 0, 0x8000);
	int left = 0;
	for (int i = 0; i < nun; i++) {
		if (GetFileAttributesW(g_cl[i]) == 0xFFFFFFFF) WritePrivateProfileStringW(L"files", g_cl[i], 0, g_hist);
		else left++;
	}
	if (r != 0 || left) wsprintfW(g_msg, L"%d 件をごみ箱へ移動しました。%d 件は移動できませんでした（ほかのアプリで開いている可能性があります）。", nun - left, left);
	else wsprintfW(g_msg, L"使っていない録音 %d 件をごみ箱へ移動しました。", nun);
	MessageBoxW(g_edit->get_host_app_window(), g_msg, TITLE, 0x40);
}
//---------------------------------------------------------------------------
static COMMON_PLUGIN_TABLE g_table = { L"アフレコ録音", L"アフレコ録音 v1.2 (再生しながら録音してタイムラインに配置)" };

extern "C" __declspec(dllexport) COMMON_PLUGIN_TABLE* GetCommonPluginTable(void) { return &g_table; }

extern "C" __declspec(dllexport) void RegisterPlugin(HOST_APP_TABLE* host) {
	g_edit = host->create_edit_handle();
	host->register_project_load_handler(on_project_load);
	host->register_project_save_handler(on_project_save);
	host->register_edit_menu_param(L"アフレコ録音\\録音 開始／停止（再生連動）", 0, menu_toggle);
	host->register_edit_menu_param(L"アフレコ録音\\設定", 0, menu_settings);
	{
		WCHAR self[300], d[300], p1[340], p2[340];
		GetModuleFileNameW(g_hinst, self, 300);
		int last = -1; for (int i = 0; self[i]; i++) if (self[i] == L'\\') last = i;
		int i = 0; for (; i < last && i < 299; i++) d[i] = self[i]; d[i] = 0;
		wsprintfW(p1, L"%s\\UtsboxEqualizer.auf2", d); wsprintfW(p2, L"%s\\UtsboxCompressor.auf2", d);
		DWORD a1 = GetFileAttributesW(p1), a2 = GetFileAttributesW(p2);
		if (a1 != 0xFFFFFFFF || a2 != 0xFFFFFFFF)   // Utsbox が入っているときだけ出す
			host->register_edit_menu_param(L"アフレコ録音\\選択中のオブジェクトにエフェクトを付ける", 0, menu_apply_selected);
	}
	host->register_edit_menu_param(L"アフレコ録音\\保存先フォルダを選ぶ", 0, menu_choose_dir);
	host->register_edit_menu_param(L"アフレコ録音\\保存先フォルダを開く", 0, menu_open_dir);
	host->register_edit_menu_param(L"アフレコ録音\\使わなかった録音を削除", 0, menu_cleanup);
}

extern "C" __declspec(dllexport) void UninitializePlugin() {
	if (g_test) { g_test = 0; audio_stop(); }
	if (g_rec) {
		g_rec = 0;
		audio_stop();
		if (g_file) finalize_file();
	}
	if (g_wnd) { DestroyWindow(g_wnd); g_wnd = 0; }
	if (g_set) { DestroyWindow(g_set); g_set = 0; }
	if (g_font) { DeleteObject(g_font); g_font = 0; }
	if (g_font_b) { DeleteObject(g_font_b); g_font_b = 0; }
	if (g_brush) { DeleteObject(g_brush); g_brush = 0; }
}

extern "C" BOOL DllMain(HINSTANCE h, DWORD reason, void*) {
	if (reason == 1) g_hinst = h;
	return 1;
}
