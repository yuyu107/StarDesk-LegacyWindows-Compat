# Build notes

The two application-local DPI compatibility DLLs are implemented in C with PE export forwarders. The source under `source/Win7` is used for Windows 7 and 8; `source/Win81` targets Windows 8.1.

Use an x64-capable LLVM toolchain (clang, llvm-dlltool and lld-link). In each respective source directory, create the import libraries:

```sh
llvm-dlltool -m i386:x86-64 -d user32.def -l user32.lib
llvm-dlltool -m i386:x86-64 -d gdi32.def -l gdi32.lib
```

For Windows 8.1 also run:

```sh
llvm-dlltool -m i386:x86-64 -d shcore.def -l shcore.lib
```

Windows 7 / 8:

```sh
clang --target=x86_64-pc-windows-msvc -O2 -ffreestanding -fno-stack-protector -c dpi.c -o dpi.obj
lld-link /dll /noentry /nodefaultlib /machine:x64 /subsystem:windows,6.00 /osversion:6.0 /def:SDW7UI.def /out:SDW7UI.dll dpi.obj user32.lib gdi32.lib
```

Windows 8.1 (suggested equivalent build command):

```sh
clang --target=x86_64-pc-windows-msvc -O2 -ffreestanding -fno-stack-protector -c dpi.c -o dpi.obj
lld-link /dll /noentry /nodefaultlib /machine:x64 /subsystem:windows,6.03 /osversion:6.3 /def:SDUser.def /out:SDUser.dll dpi.obj user32.lib gdi32.lib shcore.lib
```

These instructions are not a guarantee of a reproducible binary. Linker versions and timestamps can change hashes. The release installer validates the exact supplied DLL hashes, so use the matched release archive for installation. Do not substitute an independently built DLL for the release binary. No proprietary StarDesk executable or third-party SDK binary is included.
