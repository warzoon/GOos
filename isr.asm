[bits 32]
extern irq0_handler
extern irq1_handler
global isr_stub_0, isr_stub_1

; معالج المقاطعة IRQ0 (المؤقت)
isr_stub_0:
    pushad
    push esp           ; تمرير مؤشر المكدس المحفوظ
    call irq0_handler
    add esp, 4         ; تنظيف المعامل
    popad
    iretd

; معالج المقاطعة IRQ1 (لوحة المفاتيح)
isr_stub_1:
    pushad
    call irq1_handler
    popad
    iretd