#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shlobj.h>
#include <commdlg.h>
#include <stdio.h>
#include <wchar.h>
#include "data.h"
#define gold RGB(239,201,138)
#define paper RGB(237,245,247)
#define muted RGB(165,193,206)
#define ink RGB(12,26,38)
#define panel RGB(22,45,61)
#define title L"Война за Кубань 2.0   /   Кампании     •     OpenRealm"
HWND win;
WCHAR ini[600],exe[600],docs[600];
int idx=26;
void box(HDC d,int x,int y,int w,int h,COLORREF c){
 RECT r={x,y,x+w,y+h};HBRUSH b=CreateSolidBrush(c);FillRect(d,&r,b);DeleteObject(b);
}
void label(HDC d,int x,int y,int w,int h,int sz,int bold,COLORREF c,LPCWSTR s,int align){
 RECT r={x,y,x+w,y+h};
 HFONT f=CreateFontW(-sz,0,0,0,bold,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 HGDIOBJ old=SelectObject(d,f);SetTextColor(d,c);SetBkMode(d,TRANSPARENT);
 DrawTextW(d,s,-1,&r,DT_NOPREFIX|align);SelectObject(d,old);DeleteObject(f);
}
void draw(HDC d){
 WCHAR s[600];struct Chapter a=chapters[idx];
 box(d,0,0,900,570,ink);box(d,0,0,900,4,gold);
 label(d,32,20,600,48,32,700,paper,L"ВОЙНА ЗА КУБАНЬ",0);
 label(d,35,67,520,26,15,600,gold,L"И С Т О Р И И    К У Б А Н И     /     60 ГЛАВ",0);
 label(d,650,34,214,35,16,500,muted,L"Папка данных  …",DT_RIGHT);
 box(d,32,108,310,365,panel);
 int first=idx>=26?26:0, count=first?34:26;
 box(d,52,119,178,34,first?gold:ink);
 box(d,234,119,86,34,first?ink:gold);
 label(d,52,119,178,34,15,600,first?ink:paper,L"Основная история",DT_CENTER|DT_VCENTER|DT_SINGLELINE);
 label(d,234,119,86,34,15,600,first?paper:ink,L"Эхо",DT_CENTER|DT_VCENTER|DT_SINGLELINE);
 HBITMAP pic=LoadBitmapW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(a.pic));
 if(pic){
  HDC src=CreateCompatibleDC(d); HGDIOBJ last=SelectObject(src,pic);
  BitBlt(d,777,113,88,88,src,0,0,SRCCOPY);
  SelectObject(src,last);DeleteDC(src);DeleteObject(pic);
 }
 for(int j=0;j<count;j++){
  int x=52+(j%5)*55,y=164+(j/5)*39;
  box(d,x,y,48,33,j+first==idx?gold:RGB(34,63,80));
  swprintf(s,600,L"%02d",j+1);
  label(d,x,y,48,33,17,600,j+first==idx?ink:paper,s,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
 }
 label(d,52,442,270,22,14,400,muted,L"←  →   глава       Tab   кампания",0);
 swprintf(s,600,L"%02d   /   %02d       %ls",idx-first+1,count,a.hero);
 label(d,375,114,490,28,16,600,gold,s,0);
 label(d,374,148,395,80,26,700,paper,a.name,DT_WORDBREAK);
 label(d,375,230,503,45,17,500,muted,a.place,DT_WORDBREAK);
 box(d,375,277,490,1,RGB(56,83,98));
 label(d,375,295,490,100,18,400,paper,a.goal,DT_WORDBREAK);
 swprintf(s,600,L"«%ls»",a.quote);
 label(d,375,402,490,76,16,400,muted,s,DT_WORDBREAK|DT_END_ELLIPSIS);
 label(d,32,499,332,58,14,400,muted,exe[0]?L"OpenRealm   •   Кубань 2.0\nF9 в игре — журнал заданий":L"Укажи папку данных\nWarcraft III",DT_WORDBREAK);
 box(d,375,495,490,52,gold);
 label(d,375,495,490,52,18,700,ink,L"ИГРАТЬ     ›",DT_CENTER|DT_VCENTER|DT_SINGLELINE);
}

#include <shlwapi.h>
#include <stdlib.h>
#include <stdint.h>
extern int KW_Mount(const char *);
extern unsigned char* KW_Read(const char*, unsigned int*);
static int go;
static char pathMB[1800],map[100];
static char *args[]={"KubanWar2.exe","-data",pathMB,"+set","extra_data",".","-tft","+map",map,NULL};
static int has(LPCWSTR path,LPCWSTR file){
 WCHAR name[900];swprintf(name,900,L"%ls\\%ls",path,file);
 return PathFileExistsW(name);
}
static int valid(LPCWSTR path){
 return *path&&(has(path,L"War3.mpq")||(has(path,L".build.info")&&has(path,L"Data\\data")));
}
static int pick(void){
 BROWSEINFOW b={0};b.hwndOwner=win;b.lpszTitle=L"Выбери папку Warcraft III с Data или War3.mpq";b.ulFlags=BIF_RETURNONLYFSDIRS|BIF_NEWDIALOGSTYLE;
 LPITEMIDLIST item=SHBrowseForFolderW(&b);if(!item)return 0;
 WCHAR p[MAX_PATH]={0};int ok=SHGetPathFromIDListW(item,p);CoTaskMemFree(item);
 if(ok&&!valid(p)&&(has(p,L"Warcraft III.exe")||has(p,L"data")))PathRemoveFileSpecW(p);
 if(!ok||!valid(p)){MessageBoxW(win,L"Выбери корневую папку игры с .build.info и Data или с War3.mpq.",title,MB_ICONWARNING);return 0;}
 wcscpy(exe,p);InvalidateRect(win,NULL,FALSE);return 1;
}
static void play(void){
 if(!valid(exe)&&!pick())return;
 WCHAR shortname[600];DWORD n=GetShortPathNameW(exe,shortname,600);
 LPCWSTR name=n&&n<600?shortname:exe;
 if(!WideCharToMultiByte(CP_ACP,0,name,-1,pathMB,sizeof pathMB,NULL,NULL)||strlen(pathMB)>=240){
 MessageBoxW(win,L"Путь к ресурсам слишком длинный.",title,MB_ICONWARNING);return;
 }
 if(!has(exe,L"War3.mpq")){
 unsigned int size=0;
 unsigned char *sample=KW_Mount(pathMB)?KW_Read("Units\\UnitData.slk",&size):NULL;
 if(!sample){
 MessageBoxW(win,L"Не удалось прочитать Units\\UnitData.slk из CASC. Проверь полноту Data или выбери папку с классическими MPQ. Перезапусти приложение перед сменой данных.",title,MB_ICONWARNING);
 DestroyWindow(win);return;
 }
 free(sample);
 }
 snprintf(map,sizeof map,idx>=26?"Maps/Kuban/Main%02d.w3x":"Maps/Kuban/Echo%02d.w3x",idx>=26?idx-25:idx+1);
 if(GetFileAttributesA(map)==INVALID_FILE_ATTRIBUTES){MessageBoxW(win,L"Не найдена карта. Распакуй архив целиком.",title,MB_ICONWARNING);return;}
 WritePrivateProfileStringW(L"Echo",L"Client",exe,ini);
 WCHAR s[10];swprintf(s,10,L"%d",idx);WritePrivateProfileStringW(L"Echo",L"StoryIndex",s,ini);
 go=1;DestroyWindow(win);
}
LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM key,LPARAM lp){
 switch(msg){
 case WM_PAINT:{PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps),b=CreateCompatibleDC(d);
 HBITMAP image=CreateCompatibleBitmap(d,900,570);HGDIOBJ old=SelectObject(b,image);draw(b);
 BitBlt(d,0,0,900,570,b,0,0,SRCCOPY);SelectObject(b,old);DeleteObject(image);DeleteDC(b);EndPaint(w,&ps);return 0;}
 case WM_LBUTTONUP:{int x=LOWORD(lp),y=HIWORD(lp);
 if(x>=650&&x<874&&y>=22&&y<76)pick();
 if(x>=375&&x<865&&y>=495&&y<547){play();return 0;}
 if(y>=119&&y<153&&x>=52&&x<320)idx=x<232?26:0;
 if(x>=52&&x<327&&y>=164&&y<437&&(x-52)%55<48&&(y-164)%39<33){
  int n=(x-52)/55+(y-164)/39*5;
  if(n<(idx>=26?34:26))idx=n+(idx>=26?26:0);
 }
 InvalidateRect(w,NULL,FALSE);return 0;}
 case WM_KEYDOWN:
 if(key==VK_TAB)idx=idx>=26?0:26;
 if(key==VK_LEFT)idx=idx>=26?26+(idx-26+33)%34:(idx+25)%26;
 if(key==VK_RIGHT)idx=idx>=26?26+(idx-26+1)%34:(idx+1)%26;
 if(key==VK_RETURN&&!(lp&(1L<<30))){play();return 0;}
 InvalidateRect(w,NULL,FALSE);return 0;
 case WM_DESTROY: PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(w,msg,key,lp);
}

int KW_Start(int *argc,char ***argv){
 HINSTANCE inst=GetModuleHandleW(NULL);WCHAR self[1024]={0};
 GetModuleFileNameW(NULL,self,1024);PathRemoveFileSpecW(self);SetCurrentDirectoryW(self);
 CoInitializeEx(NULL,COINIT_APARTMENTTHREADED);
 WCHAR folder[MAX_PATH]={0};
 if(FAILED(SHGetFolderPathW(NULL,CSIDL_LOCAL_APPDATA,NULL,0,folder)))return 0;
 swprintf(docs,600,L"%ls\\KubanWar2",folder);
 int result=SHCreateDirectoryExW(NULL,docs,NULL);
 if(result!=ERROR_SUCCESS&&result!=ERROR_ALREADY_EXISTS){MessageBoxW(NULL,L"Не удалось создать папку настроек.",title,MB_ICONERROR);return 0;}
 swprintf(ini,600,L"%ls\\KubanWar.ini",docs);
 HANDLE f=CreateFileW(ini,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
 if(f!=INVALID_HANDLE_VALUE){WORD bom=0xfeff;DWORD written;WriteFile(f,&bom,2,&written,NULL);CloseHandle(f);}
 GetPrivateProfileStringW(L"Echo",L"Client",L"",exe,512,ini);
 idx=GetPrivateProfileIntW(L"Echo",L"StoryIndex",26,ini);if(idx<0||idx>=60)idx=26;
 if(!valid(exe)){
 exe[0]=0;
 LPCWSTR roots[]={L"C:\\Program Files (x86)\\Warcraft III",L"C:\\Program Files\\Warcraft III",L"D:\\Games\\Warcraft III",L"C:\\Games\\Warcraft III"};

 for(int i=0;i<4&&!exe[0];i++)if(valid(roots[i]))wcscpy(exe,roots[i]);
 if(!exe[0]&&valid(L".."))GetFullPathNameW(L"..",600,exe,NULL);
 }
 WNDCLASSW c={0};c.lpfnWndProc=proc;c.hInstance=inst;c.hCursor=LoadCursorW(NULL,IDC_ARROW);
 c.hIcon=LoadIconW(inst,MAKEINTRESOURCEW(1));c.lpszClassName=L"KubanEcho131";RegisterClassW(&c);
 DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;RECT rc={0,0,900,570};AdjustWindowRect(&rc,style,0);
 win=CreateWindowW(c.lpszClassName,title,style,CW_USEDEFAULT,CW_USEDEFAULT,rc.right-rc.left,rc.bottom-rc.top,NULL,NULL,inst,NULL);
 if(!win)return 0;
 ShowWindow(win,SW_SHOW);MSG m;
 while(GetMessageW(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}
 CoUninitialize();if(!go)return 0;
 *argc=9;*argv=args;return 1;
}
