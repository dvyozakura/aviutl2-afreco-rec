#!/bin/sh
# アフレコ録音プラグインのビルド (clang + lld-link + llvm-dlltool。Windows SDK/CRT 不要)
set -e
mk(){ dll=$1; shift; { echo "LIBRARY $dll"; echo EXPORTS; for f in "$@"; do echo "  $f"; done; } > $dll.def; llvm-dlltool -m i386:x86-64 -d $dll.def -D $dll -l $dll.lib; }
mk KERNEL32.dll CreateFileW WriteFile ReadFile SetFilePointerEx SetEndOfFile CloseHandle CreateDirectoryW DeleteFileW GetFileAttributesW GetLocalTime QueryPerformanceCounter QueryPerformanceFrequency CreateThread WaitForSingleObject CreateEventW SetEvent GetModuleFileNameW GetPrivateProfileStringW GetPrivateProfileIntW GetTempPathW GetFileSizeEx CreateProcessW GetExitCodeProcess TerminateProcess MultiByteToWideChar WideCharToMultiByte GetEnvironmentVariableW SearchPathW FindFirstFileW FindNextFileW FindClose lstrcmpA lstrcmpiW lstrcpynA WritePrivateProfileStringW VirtualAlloc VirtualFree
mk USER32.dll RegisterClassExW CreateWindowExW DefWindowProcW DestroyWindow PostMessageW SetTimer KillTimer SendInput SetForegroundWindow MessageBoxW GetWindowRect GetClientRect ShowWindow SetWindowPos BeginPaint EndPaint FillRect DrawTextW wsprintfW wsprintfA SetCapture ReleaseCapture InvalidateRect GetDpiForWindow AdjustWindowRectEx LoadCursorW CreatePopupMenu AppendMenuW TrackPopupMenu DestroyMenu ClientToScreen
mk GDI32.dll CreateSolidBrush DeleteObject SetBkMode SetTextColor SelectObject GetStockObject CreateCompatibleDC CreateCompatibleBitmap BitBlt DeleteDC CreatePen Polyline Polygon Ellipse MoveToEx LineTo CreateFontW
mk WINMM.dll waveInOpen waveInPrepareHeader waveInUnprepareHeader waveInAddBuffer waveInStart waveInReset waveInClose waveInGetNumDevs waveInGetDevCapsW
mk SHELL32.dll SHGetFolderPathW SHBrowseForFolderW SHGetPathFromIDListW ShellExecuteW SHFileOperationW
mk ole32.dll CoTaskMemFree
clang++ --target=x86_64-pc-windows-msvc -std=c++17 -O2 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-stack-protector -mstack-probe-size=65536 -nostdlib -Wall -c afreco_rec.cpp -o afreco_rec.obj
lld-link /dll /out:afreco_rec.aux2 /entry:DllMain /nodefaultlib /subsystem:windows afreco_rec.obj KERNEL32.dll.lib USER32.dll.lib GDI32.dll.lib WINMM.dll.lib SHELL32.dll.lib ole32.dll.lib
