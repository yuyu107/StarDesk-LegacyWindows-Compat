#define IMP __declspec(dllimport)
typedef void *HANDLE;
IMP int IsWindow(HANDLE);
IMP HANDLE MonitorFromWindow(HANDLE,unsigned long);
IMP long GetDpiForMonitor(HANDLE,int,unsigned int *,unsigned int *);
IMP HANDLE GetDC(HANDLE);
IMP int ReleaseDC(HANDLE,HANDLE);
IMP int GetDeviceCaps(HANDLE,int);
unsigned int GetDpiForWindow(HANDLE hwnd) {
    unsigned int x=0,y=0;
    if (!IsWindow(hwnd)) return 0;
    HANDLE mon=MonitorFromWindow(hwnd,2);
    if(mon && GetDpiForMonitor(mon,0,&x,&y)==0 && x) return x;
    HANDLE dc=GetDC(hwnd);
    if(dc) { int dpi=GetDeviceCaps(dc,88); ReleaseDC(hwnd,dc); if(dpi>0) return (unsigned int)dpi; }
    return 96;
}
