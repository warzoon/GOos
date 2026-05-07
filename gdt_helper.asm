[bits 32]
global load_gdt, reload_segments

load_gdt:
    mov eax, [esp+4]      ; عنوان مؤشر GDT
    lgdt [eax]
    jmp 0x08:.reload_cs
.reload_cs:
    ret

reload_segments:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    ret