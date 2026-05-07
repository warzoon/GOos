[org 0x7c00]
[bits 16]

KERNEL_SECTORS  equ 64
RAMDISK_SECTORS equ 2880
KERNEL_SEG      equ 0x1000      ; Physical: 0x10000
RAMDISK_SEG     equ 0x4000      ; Physical: 0x40000 (بعيداً عن الكيرنل)
KERNEL_LOAD     equ 0x100000    ; 1MB — وجهة الكيرنل النهائية
STACK_TOP       equ 0x7c00

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, STACK_TOP
    sti

    mov si, boot_msg
    call print

    ; ─── تحميل الكيرنل (LBA 1) ───────────────────────
    mov si, dap_kernel
    mov ah, 0x42
    mov dl, 0x80
    int 0x13
    jc disk_err

    mov si, msg_kernel_ok
    call print

    ; ─── تحميل الـ Ramdisk (LBA 1+KERNEL_SECTORS) ────
    mov si, dap_ramdisk
    mov ah, 0x42
    mov dl, 0x80           ; ← إصلاح: إعادة تحديد DL
    int 0x13
    jc disk_err

    mov si, msg_ramdisk_ok
    call print

    ; ─── تفعيل A20 (Fast Gate + تأخير) ──────────────
    in al, 0x92
    or al, 0x02
    and al, 0xFE           ; ← لا نريد تفعيل بت الـ reset!
    out 0x92, al

    ; تأخير للتأكد من تفعيل A20
    xor cx, cx
.a20_wait:
    loop .a20_wait

    ; ─── تحميل GDT والدخول لـ Protected Mode ─────────
    lgdt [gdt_desc]
    cli

    mov eax, cr0
    or eax, 0x01
    mov cr0, eax

    jmp 0x08:pmode32        ; Far jump لتفريغ pipeline

; ─────────────────────────────────────────────────────
disk_err:
    mov si, msg_err
    call print
    cli
    hlt

; ─── دالة الطباعة (BIOS Teletype) ────────────────────
print:
    pusha                   ; ← إصلاح: حفظ جميع السجلات
.loop:
    lodsb
    test al, al
    jz .done
    mov ah, 0x0E
    mov bx, 0x0007          ; صفحة 0، لون رمادي فاتح
    int 0x10
    jmp .loop
.done:
    popa
    ret

; ─── الرسائل ──────────────────────────────────────────
boot_msg      db 'GoOS Advanced Bootloader v2.0', 13, 10, 0
msg_kernel_ok db '[OK] Kernel loaded', 13, 10, 0
msg_ramdisk_ok db '[OK] Ramdisk loaded', 13, 10, 0
msg_err       db '[FAIL] Disk read error! System halted.', 13, 10, 0

; ─── DAP: Disk Address Packet ─────────────────────────
dap_kernel:
    db 0x10                 ; حجم الـ DAP
    db 0x00                 ; محجوز
    dw KERNEL_SECTORS       ; عدد السيكتورات
    dw 0x0000               ; offset الوجهة
    dw KERNEL_SEG           ; segment الوجهة
    dq 1                    ; LBA الأول

dap_ramdisk:
    db 0x10
    db 0x00
    dw RAMDISK_SECTORS
    dw 0x0000
    dw RAMDISK_SEG
    dq (1 + KERNEL_SECTORS)

; ─── GDT ──────────────────────────────────────────────
align 8
gdt_start:
    dq 0x0000000000000000   ; Null descriptor

    ; Code segment: Base=0, Limit=4GB, 32-bit, Ring 0
    dw 0xFFFF               ; Limit[0:15]
    dw 0x0000               ; Base[0:15]
    db 0x00                 ; Base[16:23]
    db 0b10011010           ; Access: Present|Ring0|Code|Exec|Read
    db 0b11001111           ; Flags: 4KB gran|32bit + Limit[16:19]
    db 0x00                 ; Base[24:31]

    ; Data segment: Base=0, Limit=4GB, 32-bit, Ring 0
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0b10010010           ; Access: Present|Ring0|Data|Write
    db 0b11001111
    db 0x00

gdt_end:

gdt_desc:
    dw gdt_end - gdt_start - 1          ; Limit
    dd gdt_start + 0x7C00               ; ← إصلاح: العنوان المادي الحقيقي

; ─── Padding + Boot Signature ─────────────────────────
times 510 - ($ - $$) db 0
dw 0xAA55

; ═══════════════════════════════════════════════════════
; Protected Mode Entry (32-bit)
; ═══════════════════════════════════════════════════════
[bits 32]
pmode32:
    mov ax, 0x10            ; Data segment selector
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x00090000     ; Stack أسفل 640KB

    ; ─── نسخ الكيرنل من 0x10000 إلى 1MB ──────────────
    mov esi, (KERNEL_SEG << 4)              ; 0x10000
    mov edi, KERNEL_LOAD                    ; 0x100000
    mov ecx, ((KERNEL_SECTORS * 512) / 4)  ; ← أقواس صريحة
    cld
    rep movsd

    ; ─── القفز للكيرنل ────────────────────────────────
    jmp 0x08:KERNEL_LOAD