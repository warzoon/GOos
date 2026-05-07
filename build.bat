@echo off
setlocal EnableDelayedExpansion

:: ------ إعدادات المسارات ------
:: إذا لم يكن i686-elf في PATH، استخدم المسار الكامل هنا
set CC=C:\cross\bin\i686-elf-g++
set LD=C:\cross\bin\i686-elf-ld
set ASM=nasm

set ASMFLAGS=-f elf32
set CFLAGS=-ffreestanding -nostdlib -fno-rtti -fno-exceptions

echo تجميع ملفات التجميع...
%ASM% %ASMFLAGS% entry.nasm -o entry.o
%ASM% %ASMFLAGS% isr.asm -o isr.o
%ASM% %ASMFLAGS% gdt_helper.asm -o gdt_helper.o
%ASM% %ASMFLAGS% idt_helper.asm -o idt_helper.o
%ASM% %ASMFLAGS% io.asm -o io.o
if %errorlevel% neq 0 pause & exit /b

echo تجميع ملفات C++...
%CC% %CFLAGS% -c kernel.cpp -o kernel.o
%CC% %CFLAGS% -c multitask.cpp -o multitask.o
%CC% %CFLAGS% -c memory.cpp -o memory.o
%CC% %CFLAGS% -c gdt.cpp -o gdt.o
%CC% %CFLAGS% -c idt.cpp -o idt.o
%CC% %CFLAGS% -c pit.cpp -o pit.o
%CC% %CFLAGS% -c keyboard.cpp -o keyboard.o
%CC% %CFLAGS% -c fat12.cpp -o fat12.o
%CC% %CFLAGS% -c shell.cpp -o shell.o
%CC% %CFLAGS% -c ui.cpp -o ui.o
%CC% %CFLAGS% -c fileman.cpp -o fileman.o
%CC% %CFLAGS% -c editor.cpp -o editor.o
%CC% %CFLAGS% -c basic.cpp -o basic.o
%CC% %CFLAGS% -c sysinfo.cpp -o sysinfo.o
%CC% %CFLAGS% -c taskman.cpp -o taskman.o
%CC% %CFLAGS% -c netutils.cpp -o netutils.o
%CC% %CFLAGS% -c sound.cpp -o sound.o
%CC% %CFLAGS% -c acpi.cpp -o acpi.o
%CC% %CFLAGS% -c tasks.cpp -o tasks.o
if %errorlevel% neq 0 pause & exit /b

echo ربط النواة...
%LD% -T linker.ld -o kernel.bin entry.o kernel.o multitask.o memory.o gdt.o idt.o pit.o keyboard.o fat12.o shell.o ui.o fileman.o editor.o basic.o sysinfo.o taskman.o netutils.o sound.o acpi.o tasks.o isr.o gdt_helper.o idt_helper.o io.o
if %errorlevel% neq 0 pause & exit /b

echo بناء محمل الإقلاع...
%ASM% -f bin boot.nasm -o boot.bin
if %errorlevel% neq 0 pause & exit /b

echo إنشاء صورة القرص...
:: سنستخدم PowerShell لإنشاء disk.img دفعة واحدة
powershell -Command ^
  "$disk = [System.IO.File]::Create('disk.img');" ^
  "$disk.SetLength(1474560);" ^
  "$disk.Close();" ^
  "$boot = [System.IO.File]::ReadAllBytes('boot.bin');" ^
  "$kernel = [System.IO.File]::ReadAllBytes('kernel.bin');" ^
  "$fs = [System.IO.File]::OpenWrite('disk.img');" ^
  "$fs.Write($boot, 0, $boot.Length);" ^
  "$fs.Seek(512, [System.IO.SeekOrigin]::Begin);" ^
  "$fs.Write($kernel, 0, $kernel.Length);" ^
  "$fs.Close();"

if not exist ramdisk.img (
    echo إنشاء ramdisk.img فارغة...
    powershell -Command "$fs = [System.IO.File]::Create('ramdisk.img'); $fs.SetLength(1474560); $fs.Close();"
) else (
    echo إضافة ramdisk.img إلى صورة القرص...
    powershell -Command ^
      "$ramdisk = [System.IO.File]::ReadAllBytes('ramdisk.img');" ^
      "$fs = [System.IO.File]::OpenWrite('disk.img');" ^
      "$fs.Seek(65*512, [System.IO.SeekOrigin]::Begin);" ^
      "$fs.Write($ramdisk, 0, $ramdisk.Length);" ^
      "$fs.Close();"
)

echo ==============================
echo تم البناء بنجاح! disk.img جاهزة.
echo لتشغيل النظام: qemu-system-i386 -drive file=disk.img,format=raw -m 32M
pause