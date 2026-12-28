#include "display.hpp"
#include "scene.hpp"
#include <cstdio>
using namespace rail;
static Display screen;
static Canvas frame;
static LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM k,LPARAM l){
    if(msg==WM_DESTROY){PostQuitMessage(0);return 0;}
    if(msg==WM_KEYDOWN&&k==VK_ESCAPE){DestroyWindow(w);return 0;}
    if(msg==WM_SIZE&&screen.window)screen.resize();
    return DefWindowProc(w,msg,k,l);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE,PWSTR args,int show){
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASS wc{};wc.lpfnWndProc=proc;wc.hInstance=inst;wc.lpszClassName=L"NocturneRail";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    RegisterClass(&wc);
    HWND w=CreateWindow(wc.lpszClassName,L"无灯线   /   Nocturne Rail",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1296,759,nullptr,nullptr,inst,nullptr);
    if(!w)return 1;
    screen.init(w);screen.resize();
    ShowWindow(w,show);
    DWORD start=GetTickCount();int count=0;MSG m{};
    for(;;){
        while(PeekMessage(&m,nullptr,0,0,PM_REMOVE)){
            if(m.message==WM_QUIT)return 0;TranslateMessage(&m);DispatchMessage(&m);
        }
        cover(frame,(GetTickCount()-start)*.001f,false);
        screen.present(frame,true);
        if(wcsstr(args,L"--probe")&&++count==120){
            FILE* f=nullptr;_wfopen_s(&f,L"probe.bgra",L"wb");if(f){fwrite(frame.pix.data(),4,W*H,f);fclose(f);}
            return screen.gpu?0:2;
        }
        if(!screen.gpu)Sleep(12);
    }
}
