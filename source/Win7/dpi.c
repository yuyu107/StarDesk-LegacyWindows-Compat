#define IMP __declspec(dllimport)
typedef void *HANDLE;
IMP int IsWindow(HANDLE);
IMP HANDLE GetDC(HANDLE);
IMP int ReleaseDC(HANDLE,HANDLE);
IMP int GetDeviceCaps(HANDLE,int);
unsigned int GetDpiForWindow(HANDLE hwnd) {
    if (!IsWindow(hwnd)) return 0;
    HANDLE dc=GetDC(hwnd);
    if(dc) { int dpi=GetDeviceCaps(dc,88); ReleaseDC(hwnd,dc); if(dpi>0) return (unsigned int)dpi; }
    return 96;
}
