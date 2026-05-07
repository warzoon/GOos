# أدوات البناء (تأكد من أنها موجودة في PATH أو ضع المسارات الكاملة)
NASM := nasm
CXX := i686-w64-mingw32-g++
LD  := i686-w64-mingw32-ld

# خيارات الترجمة
CXXFLAGS := -m32 -ffreestanding -nostdlib -fno-exceptions -fno-rtti -std=c++11

# قائمة الملفات الهدف (كل ملفات .o)
KERNEL_OBJS := kernel/entry.o kernel/kernel.o kernel/memory.o kernel/gdt.o \
               kernel/idt.o kernel/isr.o kernel/pit.o kernel/keyboard.o \
               kernel/multitask.o kernel/tasks.o kernel/fat12.o kernel/sysinfo.o \
               kernel/sound.o kernel/acpi.o kernel/ui.o kernel/shell.o \
               kernel/editor.o kernel/basic.o kernel/fileman.o kernel/taskman.o \
               kernel/netutils.o kernel/io.o kernel/gdt_helper.o kernel/idt_helper.o

# الهدف النهائي
all: goos.img

# بناء صورة القرص المرن (2880 قطاع)
goos.img: boot/boot.bin kernel/kernel.bin fat12.img
	dd if=/dev/zero of=$@ bs=512 count=2880
	dd if=boot/boot.bin of=$@ bs=512 seek=0 conv=notrunc
	dd if=kernel/kernel.bin of=$@ bs=512 seek=1 conv=notrunc
	dd if=fat12.img of=$@ bs=512 seek=129 conv=notrunc

# بناء محمل الإقلاع
boot/boot.bin: boot/boot.asm
	$(NASM) -f bin $< -o $@

# ربط الكرنل (ملف ثنائي مسطح)
kernel/kernel.bin: $(KERNEL_OBJS) kernel/linker.ld
	$(LD) -T kernel/linker.ld -m elf_i386 -o $@ $(KERNEL_OBJS)

# قاعدة عامة لترجمة .cpp إلى .o
kernel/%.o: kernel/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# قاعدة لتجميع ملفات .asm (تنسيق elf32)
kernel/%.o: kernel/%.asm
	$(NASM) -f elf32 $< -o $@

# بناء صورة FAT12 (قرص وهمي)
fat12.img:
	dd if=/dev/zero of=$@ bs=512 count=2880
	mkdosfs -F 12 $@
	@mkdir -p mnt
	@sudo mount -o loop $@ mnt
	@echo "Hello from Go OS!" | sudo tee mnt/test.txt > /dev/null
	@sudo umount mnt
	@rmdir mnt

# تنظيف الملفات الناتجة
clean:
	rm -f boot/boot.bin kernel/*.o kernel/kernel.bin goos.img fat12.img

# تشغيل النظام في QEMU
run: goos.img
	qemu-system-i386 -drive format=raw,file=goos.img -netdev user,id=n0 -device rtl8139,netdev=n0