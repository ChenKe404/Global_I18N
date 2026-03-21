#include <vector>
#include <hack/patch.h>
#include <hack/hook.h>
#include <game/global.h>
#include <shellapi.h>
#include "reg.hpp"

static std::vector <std::pair<int, int>> g_resolutions;
static int g_sel_width = 0, g_sel_height = 0;

void on_dlg_setting_init(HWND hDlg);
void on_dlg_setting_ok(HWND hDlg);
void on_restore_default(HWND hDlg);

HBITMAP read_bitmap(const void* buf) {
	auto hdr = (BITMAPFILEHEADER*)buf;
	BITMAPINFO* pBMI = (BITMAPINFO*)((BYTE*)buf + sizeof(BITMAPFILEHEADER));
	void* pBits = (BYTE*)buf + hdr->bfOffBits;
	HDC hdc = GetDC(NULL);
	HBITMAP hBitmap = CreateDIBitmap(hdc, &pBMI->bmiHeader, CBM_INIT, pBits, pBMI, DIB_RGB_COLORS);
	ReleaseDC(NULL, hdc);
	return hBitmap;
}

WPARAM __stdcall patch_proc_start(HWND, UINT, WPARAM, LPARAM);
DEF_HOOK(0x0041A6A0, patch_proc_start, false, H_patch_proc_start)
WPARAM __stdcall patch_proc_start(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
	auto ret = H_patch_proc_start(hDlg, msg, wParam, lParam);
	if (msg == WM_INITDIALOG) 
	{
		auto item = GetDlgItem(hDlg, 1042);
		if (item)
		{
			auto dat = g_zip_loc.read("startup.bmp");
			if (dat) {
				auto bmp = read_bitmap(dat.get());
				if (bmp) SendMessage(item, STM_SETIMAGE, (WPARAM)IMAGE_BITMAP, (LPARAM)bmp);
			}
		}
	}
	return ret;
}

WPARAM __stdcall patch_proc_settings(HWND, UINT, WPARAM, HWND);
DEF_HOOK(0x0041A5A0, patch_proc_settings, false, H_patch_proc_settings)
WPARAM __stdcall patch_proc_settings(HWND hDlg, UINT msg, WPARAM wParam, HWND hCtrl) {
	const auto id = GetDlgCtrlID(hCtrl);
	const auto ret = H_patch_proc_settings(hDlg, msg, wParam, hCtrl);
	if (msg == WM_INITDIALOG && hDlg)
		on_dlg_setting_init(hDlg);
	if (ret == 0)
		return ret;

	switch (id)
	{
	case 1020:	// 分辨率下拉框
	{
		auto i = SendMessageA(hCtrl, CB_GETCURSEL, 0, 0);
		if (i >= 0 && i < g_resolutions.size())
		{
			g_sel_width = g_resolutions[i].first;
			g_sel_height = g_resolutions[i].second;
		}
	}
	break;
	case 1034:
		on_restore_default(hDlg);
		break;
	case 1:	// OK
	{
		g_width = g_sel_width;
		g_height = g_sel_height;
		on_dlg_setting_ok(hDlg);
	}
	break;
	}

	return ret;
}

extern void on_start();
struct StartWndClass
{
	int OnOK(HWND a2) {
		auto ret = H_OnOK(this, a2);
		if (ret) on_start();
		return ret;
	}
	DEF_HOOKMEM(0x011850A0, &StartWndClass::OnOK, false, H_OnOK)

	int InitGameDialog(HWND hDlg) {
		auto ret = H_InitGameDialog(this, hDlg);
		if (ret) {
			auto grp = g_text.get();
			if (grp) {
				auto str = grp->u8("Conflict: Global Storm");
				if (str) {
					std::wstring wstr;
					u8_to_wide(str, wstr);
					SetWindowTextW(hDlg, wstr.c_str());
				}
			}
		}
		return ret;
	}
	DEF_HOOKMEM(0x0041B100, &StartWndClass::InitGameDialog, false, H_InitGameDialog);

	int OnCobResolution(
		HWND a1,
		int a2,
		int a3,
		int a4,
		int a5,
		int a6
	)
	{
		g_sel_width = g_width;
		g_sel_height = g_height;
		g_resolutions.clear();
		return H_OnCobResolution(this, a1, a2, a3, a4, a5, a6);
	}
	DEF_HOOKMEM(0x0045B306, &StartWndClass::OnCobResolution, false, H_OnCobResolution)

	// "扫描硬件"
	int OnInitScanHardware(HWND hDlg) {
		const wchar_t* text = L"";
		__asm {
			push 0x0CC00150A
			push ds:0x00727C78
			call Fetch_Message
			mov text, eax
		}
		SetWindowTextW(hDlg, text);
		return H_OnInitScanHardware(this, hDlg);
	}
	DEF_HOOKMEM(0x004197E0, &StartWndClass::OnInitScanHardware, false, H_OnInitScanHardware)
};

void __stdcall add_pair(int width, int height) {
	g_resolutions.push_back(std::make_pair(width, height));
}

void __stdcall resolution_unique() {
	auto iter = std::unique(g_resolutions.begin(), g_resolutions.end());
	g_resolutions.erase(iter, g_resolutions.end());
}

// 当前分辨率索引
int __stdcall resolution_index() {
	for (int i = 0;i < g_resolutions.size();++i) {
		auto& it = g_resolutions[i];
		if (it.first == g_sel_width && it.second == g_sel_height)
			return i;
	}
	return 0;
}

BOOL __cdecl patch_available_resolution(int width, int height) {
	return true;	// 原始游戏只支持640,800,1280宽度分辨率, 就是用这个函数过滤的, 现在让它直接返回true, 即不过滤
}
DEF_HOOK(0x00575880, patch_available_resolution, false, H_available_resolution);

// 下拉框添加分辨率时
NAKED_FUNC_NOINLINE
void patch_on_add_resolution()
{
	static int w, h;
	_asm {
		mov h, ecx
		mov w, edx
		push ecx
		push edx
		push  0x6C3784 // "%dx%d"
	}

	add_pair(w, h);

	_asm {
		mov ecx, 0x0041889D
		jmp ecx
	}
}

// 初始分辨率
NAKED_FUNC_NOINLINE
void patch_on_sel_resolution()
{
	static HWND wnd = 0;
	static int idx = 0;

	_asm {
		mov [edi + 8], eax
		mov eax, [edi + 0x120]
		mov wnd, eax	// 分辨率下拉框句柄
	}

	resolution_unique();
	idx = resolution_index();

	_asm {
		mov edx, idx
	}
	SendMessageA(wnd, CB_SETCURSEL, idx, 0);

	_asm {
		mov eax, 0x00418984
		jmp eax
	}
}

// 控件文本
NAKED_FUNC_NOINLINE
void patch_set_window_text_0() {
	__asm {
		push eax
		push edi
		call SetWindowTextW
		mov eax, 0x00417F48
		jmp eax
	}
}

// "设置"
NAKED_FUNC_NOINLINE
void patch_set_window_text_1() {
	__asm {
		mov ebp, [esp + 0x264]
		push eax
		push ebp
		call SetWindowTextW
		mov eax, 0x00418BF7
		jmp eax
	}
}

// "高级设置"
NAKED_FUNC_NOINLINE
void patch_set_window_text_2() {
	__asm {
		mov esi, [esp+0x134]
		push eax
		push esi
		call SetWindowTextW
		mov eax, 0x004195AD
		jmp eax
	}
}

// 高彩色 16位
NAKED_FUNC_NOINLINE
void patch_send_message_0() {
	__asm {
		push eax
		push 0
		push 0x143
		push esi
		call SendMessageW
		add esp, 8
		mov ebx, 0x00419036
		jmp ebx
	}
}

// 真彩色 24位
NAKED_FUNC_NOINLINE
void patch_send_message_1() {
	__asm {
		push eax
		push 0
		push 0x143
		push esi
		call SendMessageW
		add esp, 8
		mov ebx, 0x00419080
		jmp ebx
	}
}

// 真彩色 32位
NAKED_FUNC_NOINLINE
void patch_send_message_2() {
	__asm {
		push eax
		push 0
		push 0x143
		push esi
		call SendMessageW
		add esp, 8
		mov ebx, 0x004190CA
		jmp ebx
	}
}

void patch_dialog()
{
	using namespace ck;

	CReg reg;
	if (OpenGameReg(reg))
	{
		reg.Read("ResWidth", g_width);
		reg.Read("ResHeight", g_height);
		if (g_width < 1 || g_height < 1)
		{
			g_width = 800;
			g_height = 600;
		}
	}

	H_patch_proc_start.hook();
	H_patch_proc_settings.hook();
	StartWndClass::H_InitGameDialog.hook();
	StartWndClass::H_OnCobResolution.hook();
	StartWndClass::H_OnOK.hook();
	StartWndClass::H_OnInitScanHardware.hook();

	// 分辨率下拉框相关
	H_available_resolution.hook();
	write_jmp(0x00418896, patch_on_add_resolution);
	write_jmp(0x0041897D, patch_on_sel_resolution);
	// 窗口文本设置相关
	write_jmp(0x00417F2E, patch_set_window_text_0);
	write_jmp(0x00418BD0, patch_set_window_text_1);
	write_jmp(0x0041958C, patch_set_window_text_2);
	// 颜色深度下拉框的三个选项
	write_jmp(0x0041901D, patch_send_message_0);
	write_jmp(0x00419067, patch_send_message_1);
	write_jmp(0x004190B1, patch_send_message_2);
}

#define RID constexpr int
// 原有控件ID
RID IDC_BTN_OK = 1;
RID IDC_BTN_CANCEL = 2;
RID IDC_CHK_WINDOWED = 1025;
RID IDC_COB_LANGUAGE = 1074;
RID IDC_COB_RESOLUTION = 1020;
// 新控件ID
RID IDC_CHK_MOVIE_SUB = 1075;	// 过场动画字幕	
RID IDC_CHK_AUDIO_SUB = 1076;	// 音频字幕
RID IDC_CHK_DXVK = 1077;	// 是否启用DXVK
RID IDC_CHK_FPS = 1078;		// 锁60帧
RID IDC_CHK_VSYNC = 1079;		// 垂直同步
RID IDC_COB_SMAA_TYPE = 1080;
RID IDC_COB_SMAA_LEVEL = 1081;
RID IDC_STC_AUTHOR = 1082;	// "作者"超链接
RID IDC_STC_CODE = 1083;	// "代码"超链接

inline void MapDialogBox(HWND hwnd, Box& box) {
	RECT rc{ box.x,box.y,box.x + box.w,box.y + box.h };
	MapDialogRect(hwnd, &rc);
	box = { rc.left,rc.top,rc.right - rc.left,rc.bottom - rc.top };
}

inline void MoveDlgItem(HWND hwnd,HWND item, Box box) {
	MapDialogBox(hwnd,box);
	MoveWindow(item, box.x, box.y, box.w, box.h, false);
}

inline void SetCheck(HWND hwnd, bool check) {
	SendMessage(hwnd, BM_SETCHECK, check ? BST_CHECKED : BST_UNCHECKED, 0);
}

inline bool IsChecked(HWND hwnd) {
	return SendMessage(hwnd, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

INT_PTR CALLBACK proc_item(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam);
inline void SetProc(HWND hwnd, WNDPROC proc) {
	auto oldProc = (WNDPROC)GetWindowLongPtr(hwnd, GWLP_WNDPROC);
	if (oldProc != proc) {
		SetWindowLongPtr(hwnd, GWLP_WNDPROC, (LONG_PTR)proc);
		SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)oldProc);
	}
}

inline HWND CreateControl(
	HWND hDlg, 
	const char* classname, const char* text,
	int id, int style, 
	Box box
) {
	MapDialogBox(hDlg, box);
	auto hf = SendMessageA(hDlg, WM_GETFONT, 0, 0);
	auto item = CreateWindowExA(
		0, classname, text,
		WS_VISIBLE | WS_CHILD | style,
		box.x, box.y,
		box.w, box.h,
		hDlg,
		(HMENU)id,
		g_hInstance,
		NULL
	);
	if (item) {
		SendMessageA(item, WM_SETFONT, hf, 0);
		auto trs = tr_ui(text);
		if (trs) {
			std::wstring wide;
			u8_to_wide(trs, wide);
			SetWindowTextW(item, wide.c_str());
		}
		SetProc(item, (WNDPROC)proc_item);
	}
	return item;
}
inline HWND CreateStatic(HWND hDlg, const char* text, const Box& box) {
	return CreateControl(hDlg, "STATIC", text, 0, 0, box);
}
inline HWND CreateCheckBox(HWND hDlg, int id, const char* text, const Box& box) {
	return CreateControl(hDlg, "BUTTON", text, id, BS_CHECKBOX | BS_AUTOCHECKBOX, box);
}
inline HWND CreateComboBox(HWND hDlg, int id, const std::vector<const char*>& arr, const Box& box) {
	auto item = CreateControl(hDlg, "COMBOBOX", "", id, CBN_DROPDOWN, box);
	if (item) {
		std::wstring wstr;
		for (auto it : arr) {
			auto trs = tr_ui(it);
			if(!trs)
				SendMessageA(item, CB_ADDSTRING, 0, (LPARAM)it);
			else
			{
				u8_to_wide(trs, wstr);
				SendMessageW(item, CB_ADDSTRING, 0, (LPARAM)wstr.c_str());
			}
		}
		SendMessageA(item, CB_SETCURSEL, 0, 0);
	}
	return item;
}

struct _static_state {
	std::wstring text;
	bool hover = false;
	TRACKMOUSEEVENT tme;

	_static_state() {
		tme.cbSize = sizeof(tme);
		tme.dwFlags = TME_LEAVE;
		tme.dwHoverTime = 1;
	}
} stc_author, stc_code;

void on_dlg_setting_init(HWND hDlg) {
	auto item = GetDlgItem(hDlg, 1017);
	if (item) DestroyWindow(item);

	auto idx = resolution_index();
	SendMessageA(GetDlgItem(hDlg, IDC_COB_RESOLUTION), CB_SETCURSEL, idx, 0);

	RECT rc;
	GetWindowRect(hDlg, &rc);
	{
		RECT crc;
		GetClientRect(hDlg, &crc);
		auto hb = rc.right - rc.left - crc.right + crc.left;	// 左右水平边框宽度
		auto vb = rc.bottom - rc.top - crc.bottom + crc.top;	// 上下垂直边框宽度

		RECT rc1{ 0,0,266,251 };
		MapDialogRect(hDlg, &rc1);
		rc.right = rc.left + rc1.right - rc1.left + hb;
		rc.bottom = rc.top + rc1.bottom - rc1.top + vb;
	}
	MoveWindow(hDlg, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, true);

	// 确定
	item = GetDlgItem(hDlg, IDC_BTN_OK);
	if (item) MoveDlgItem(hDlg, item, { 135,229,50,14 });
	// 取消
	item = GetDlgItem(hDlg, IDC_BTN_CANCEL);
	if (item) MoveDlgItem(hDlg, item, { 195,229,50,14 });
	// 窗口化
	item = GetDlgItem(hDlg, IDC_CHK_WINDOWED);
	if (item)
	{
		char tmp[256];
		SetCheck(item, g_cfg.windowed);
		GetWindowTextA(item, tmp, 256);
		if (tmp)
		{
			auto trs = tr_ui(tmp);
			if (!trs) trs = tmp;
			std::wstring wstr;
			u8_to_wide(trs, wstr);
			SetWindowTextW(item, wstr.c_str());
		}

		MoveDlgItem(hDlg, item, { 140,134,96,10 });
		ShowWindow(item, SW_SHOW);
	}

	// 语言
	item = GetDlgItem(hDlg, IDC_COB_LANGUAGE);
	if (item) {
		SetProc(item, (WNDPROC)proc_item);
		MoveDlgItem(hDlg, item, { 7,132,119,60 });
		ShowWindow(item, SW_SHOW);

		auto desc = local_desc(L"en-us");
		SendMessageW(item, CB_ADDSTRING, 0, (LPARAM)(desc.empty() ? L"English" : desc.c_str()));
		SendMessageA(item, CB_SETITEMDATA, 0, (LPARAM)"en-us");
		SendMessageW(item, CB_SETCURSEL, 0, 0);

		std::wstring wstr;
		auto subs = enum_children(g_res_dir, 1);
		int idx = 1;
		for (auto& it : subs)
		{
			multi_to_wide(it.c_str(), wstr);
			auto lcid = LocaleNameToLCID(wstr.c_str(), 0);
			if (lcid == 0)
				SendMessageW(item, CB_ADDSTRING, 0, (LPARAM)wstr.c_str());
			else
			{
				auto desc = local_desc(lcid);
				if (desc.empty())
					desc = wstr;
				SendMessageW(item, CB_ADDSTRING, 0, (LPARAM)desc.c_str());
			}
			if (equalnc(it.c_str(), g_cfg.loc.c_str()))
				SendMessageW(item, CB_SETCURSEL, idx, 0);

			const auto len = it.size();
			auto data = new char[len + 1];
			memcpy(data, it.data(), len);
			data[len] = '\0';
			SendMessageA(item, CB_SETITEMDATA, idx, (LPARAM)data);
			++idx;
		}
	}

	// 过场动画字幕
	item = CreateCheckBox(hDlg, IDC_CHK_MOVIE_SUB, "Movie Subtitle", { 112,155,81,10 });
	SetCheck(item, g_cfg.sub_movie);
	// 语音字幕
	item = CreateCheckBox(hDlg, IDC_CHK_AUDIO_SUB, "Audio Subtitle", { 112,172,81,10 });
	SetCheck(item, g_cfg.sub_audio);
	// DXVK
	//item = CreateCheckBox(hDlg, IDC_CHK_DXVK, "DXVK", { 112,190,81,10 });
	//SetCheck(item, g_cfg.dxvk);
	// 锁帧
	item = CreateCheckBox(hDlg, IDC_CHK_FPS, "Lock FPS 60", { 112,207,65,10 });
	SetCheck(item, g_cfg.lock_fps);
	// 垂直同步
	item = CreateCheckBox(hDlg, IDC_CHK_VSYNC, "VSync", { 184,207,62,10 });
	SetCheck(item, g_cfg.vsync);
	
	// 作者
	wchar_t tmp[256];
	item = CreateControl(hDlg, "STATIC", "Author", IDC_STC_AUTHOR, SS_NOTIFY, { 11,232,43,10 });
	if (item) {
		GetWindowTextW(item, tmp, 256);
		stc_author.text = tmp;
	}
	// 代码
	item = CreateControl(hDlg, "STATIC", "Code", IDC_STC_CODE, SS_NOTIFY, { 61,232,43,10 });
	if (item) {
		GetWindowTextW(item, tmp, 256);
		stc_code.text = tmp;
	}
	// SMAA 组
	CreateControl(hDlg, "BUTTON", "SMAA", 0, BS_GROUPBOX, { 8,153,89,72 });
	CreateStatic(hDlg, "Level:", { 13,165,78,10 });
	CreateStatic(hDlg, "Type:", { 13,195,78,10 });
	// SMAA 等级
	std::vector<const char*> arr{ "Close", "Low", "Medium", "High", "Ultra" };
	item = CreateComboBox(hDlg, IDC_COB_SMAA_LEVEL, arr, { 13,176,78,60 });
	if (item) {
		fix_in_range(g_cfg.smaa_level, 0, 4);
		SendMessageA(item, CB_SETCURSEL, g_cfg.smaa_level, 0);
	}
	// SMAA 类型
	arr = { "Color", "Depth", "Luma" };
	item = CreateComboBox(hDlg, IDC_COB_SMAA_TYPE, arr, { 13,207,78,60 });
	if (item) {
		fix_in_range(g_cfg.smaa_type, 0, 2);
		SendMessageA(item, CB_SETCURSEL, g_cfg.smaa_type, 0);
		EnableWindow(item, g_cfg.smaa_level != 0);
	}
}

INT_PTR CALLBACK proc_item(HWND item, UINT msg, WPARAM wParam, LPARAM lParam) {
	const int id = GetDlgCtrlID(item);
	const auto hDlg = GetParent(item);
	const auto oldProc = (WNDPROC)GetWindowLongPtr(item, GWLP_USERDATA);

	switch (msg)
	{
	case WM_LBUTTONDOWN:
		if (id == IDC_STC_AUTHOR)
			ShellExecute(NULL, "open", AUTHOR_URL, NULL, NULL, SW_SHOWNORMAL);
		else if (id == IDC_STC_CODE)
			ShellExecute(NULL, "open", CODE_URL, NULL, NULL, SW_SHOWNORMAL);
		break;
	case WM_MOUSELEAVE:
	{
		auto handle = [item](auto& it) {
			it.hover = false;
			SetWindowTextW(item, it.text.c_str());
		};
		if (id == IDC_STC_AUTHOR)
			handle(stc_author);
		else if (id == IDC_STC_CODE)
			handle(stc_code);
	}
	break;
	case WM_MOUSEMOVE:
	{
		POINT pt = { LOWORD(lParam), HIWORD(lParam) };
		ClientToScreen(item, &pt);
		RECT rc;
		GetWindowRect(item, &rc);

		auto handle = [item, &rc, &pt](auto& it) {
			it.tme.hwndTrack = item;
			TrackMouseEvent(&it.tme);
			SetCursor(LoadCursor(NULL, IDC_HAND));
			if (!it.hover && PtInRect(&rc, pt))
			{
				it.hover = true;
				std::wstring text = L">";
				text.append(it.text).append(L"<");
				SetWindowTextW(item, text.c_str());
			}
		};

		if (id == IDC_STC_AUTHOR)
			handle(stc_author);
		else if (id == IDC_STC_CODE)
			handle(stc_code);
	}
	break;
	case WM_COMMAND:
	{
		switch (HIWORD(wParam))
		{
		case CBN_SELCHANGE:
		{
			if (id == IDC_COB_SMAA_LEVEL) {
				auto idx = SendMessageA(item, CB_GETCURSEL, 0, 0);
				if (idx < 0) idx = 0;
				EnableWindow(GetDlgItem(hDlg, IDC_COB_SMAA_TYPE), idx > 0);
			}
		}
		break;
		}
	}
	break;
	}
	return CallWindowProc(oldProc, item, msg, wParam, lParam);
}

void on_restore_default(HWND hDlg) {
	auto item = GetDlgItem(hDlg, IDC_CHK_WINDOWED);
	if (item) ShowWindow(item, SW_SHOW);
	item = GetDlgItem(hDlg, IDC_COB_LANGUAGE);
	if (item) ShowWindow(item, SW_SHOW);
}

void on_dlg_setting_ok(HWND hDlg) {
	CReg reg;
	if (!OpenGameReg(reg))
		return;
	reg.Set("ResWidth", g_width);
	reg.Set("ResHeight", g_height);

	auto item = GetDlgItem(hDlg, IDC_CHK_WINDOWED);
	if (item) reg.Set("Windowed", IsChecked(item));
	item = GetDlgItem(hDlg, IDC_CHK_MOVIE_SUB);
	if (item) reg.Set("MovieSubtitle", IsChecked(item));
	item = GetDlgItem(hDlg, IDC_CHK_AUDIO_SUB);
	if (item) reg.Set("AudioSubtitle", IsChecked(item));
	item = GetDlgItem(hDlg, IDC_CHK_FPS);
	if (item) reg.Set("LockFPS", IsChecked(item));
	item = GetDlgItem(hDlg, IDC_CHK_VSYNC);
	if (item) reg.Set("VSync", IsChecked(item));

	item = GetDlgItem(hDlg, IDC_COB_SMAA_LEVEL);
	if (item) {
		auto idx = SendMessageA(item, CB_GETCURSEL, 0, 0);
		if (idx < 0) idx = 0;
		reg.Set("SMAALevel", idx);
	}

	item = GetDlgItem(hDlg, IDC_COB_SMAA_TYPE);
	if (item) {
		auto idx = SendMessageA(item, CB_GETCURSEL, 0, 0);
		if (idx < 0) idx = 0;
		reg.Set("SMAAType", idx);
	}
	
	/*
	item = GetDlgItem(hDlg, IDC_CHK_DXVK);
	if (item) {
		bool dxvk = IsChecked(item);
		reg.Set("DXVK", dxvk);
		if (g_cfg.dxvk != dxvk)
			info_tr("The \"DXVK\" option has been changed, please restart game to activate it.", hDlg);
	}
	*/

	item = GetDlgItem(hDlg, IDC_COB_LANGUAGE);
	if (item) {
		auto idx = SendMessage(item, CB_GETCURSEL, 0, 0);
		if (idx < 0) idx = 0;
		auto loc = (const char*)SendMessageA(item, CB_GETITEMDATA, idx, 0);
		if (loc)
		{
			reg.Set("Language", loc, strlen(loc));
			if (!equalnc(loc, g_cfg.loc.c_str()))
				info_tr("The language has been changed, please restart game to activate it.", hDlg);
		}
	}

	reg.Close();
	load_config();
}