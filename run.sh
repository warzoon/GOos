#!/bin/bash

# تحديد المسارات بناءً على ما يظهر في الـ Explorer الخاص بك
MYOS_DIR="./GoOS-dev/myos"
# هذا المسار يبحث عن النواة في مجلدها الأصلي بعد البناء
KERNEL_BIN="$HOME/linux-6.6/arch/x86/boot/bzImage"
OUTPUT_IMG="./rootfs.cpio.gz"

echo "--- Step 1: Building RootFS ---"

# إنشاء المجلد والملف الترحيبي آلياً لضمان عدم وجود أخطاء
mkdir -p "$MYOS_DIR"
if [ ! -f "$MYOS_DIR/init" ]; then
    cat <<EOF > "$MYOS_DIR/init"
#!/bin/sh
mount -t proc proc /proc
mount -t sysfs sysfs /sys
clear
echo "========================================"
echo "        Welcome to Go OS 2026           "
echo "========================================"
exec /bin/sh
EOF
    chmod +x "$MYOS_DIR/init"
fi

# تجميع ملفات النظام
cd "$MYOS_DIR" || exit
find . | cpio -o -H newc | gzip > "../../$OUTPUT_IMG"
cd ../..

echo "--- Step 2: Booting Go OS ---"

# تشغيل المحاكي
qemu-system-x86_64 \
    -kernel "$KERNEL_BIN" \
    -initrd "$OUTPUT_IMG" \
    -nographic \
    -append "console=ttyS0 quiet"