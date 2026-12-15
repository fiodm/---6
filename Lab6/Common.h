#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <random>
#include <cmath>
#include <cwchar>
#include <cstring>
constexpr UINT RUN=WM_APP+1, DONE=WM_APP+2;
struct Params { int n; double lo,hi; };
inline HWND find(int i){return FindWindowW(i==2?L"Lab6Object2":L"Lab6Object3",nullptr);}
inline HWND start(int i){if(HWND h=find(i))return h; wchar_t path[32768]; DWORD len=GetModuleFileNameW(nullptr,path,32768); if(!len||len>=32768)return nullptr; std::wstring s(path,len); s.resize(s.find_last_of(L"\\/")+1); s+=i==2?L"Object2.exe":L"Object3.exe"; STARTUPINFOW si{};si.cb=sizeof(si); PROCESS_INFORMATION pi{}; if(!CreateProcessW(s.c_str(),nullptr,nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi))return nullptr; WaitForInputIdle(pi.hProcess,3000); CloseHandle(pi.hThread);CloseHandle(pi.hProcess);for(int j=0;j<50;j++){if(HWND h=find(i))return h;Sleep(40);}return nullptr;}
inline bool put(HWND h,const std::wstring& s){auto m=GlobalAlloc(GMEM_MOVEABLE,(s.size()+1)*sizeof(wchar_t));if(!m)return false;auto p=GlobalLock(m);if(!p){GlobalFree(m);return false;}memcpy(p,s.c_str(),(s.size()+1)*sizeof(wchar_t));GlobalUnlock(m);if(!OpenClipboard(h)){GlobalFree(m);return false;}bool ok=EmptyClipboard()&&SetClipboardData(CF_UNICODETEXT,m);CloseClipboard();if(!ok)GlobalFree(m);return ok;}
inline std::vector<double> get(HWND h){std::vector<double> a;if(!OpenClipboard(h))return a;auto m=GetClipboardData(CF_UNICODETEXT);if(m){auto p=(const wchar_t*)GlobalLock(m);if(p){std::wistringstream in(p);double x;while(in>>x)a.push_back(x);GlobalUnlock(m);}}CloseClipboard();return a;}
inline std::wstring grid(const std::vector<double>& a){std::wostringstream s;s<<std::fixed<<std::setprecision(3);for(size_t i=0;i<a.size();i++){s<<std::setw(15)<<a[i];if(i%4==3)s<<L"\r\n";}return s.str();}
inline HWND edit(HWND h,int id,int x,int y,int w,int height,const wchar_t* text,DWORD style=0){return CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",text,WS_CHILD|WS_VISIBLE|style,x,y,w,height,h,(HMENU)(INT_PTR)id,GetModuleHandleW(nullptr),nullptr);}
inline void label(HWND h,const wchar_t* s,int x,int y,int w){CreateWindowW(L"STATIC",s,WS_CHILD|WS_VISIBLE,x,y,w,24,h,nullptr,GetModuleHandleW(nullptr),nullptr);}
inline HWND window(HINSTANCE inst,const wchar_t* cls,const wchar_t* title,WNDPROC proc,int w,int h){WNDCLASSW c{};c.hInstance=inst;c.lpfnWndProc=proc;c.lpszClassName=cls;c.hCursor=LoadCursor(nullptr,IDC_ARROW);c.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&c);return CreateWindowW(cls,title,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,w,h,nullptr,nullptr,inst,nullptr);}
inline int loop(){MSG m;while(GetMessageW(&m,nullptr,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}return 0;}
