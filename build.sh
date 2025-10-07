#!/usr/bin/env bash
set -e

SRC_DIR="./src"
BUILD_DIR="./build"
ISO_DIR="./iso"
KERNEL_BIN="kernel.elf"
ISO_NAME="MinimalOS.iso"

rm -rf "$BUILD_DIR" "$ISO_DIR"
mkdir -p "$BUILD_DIR" "$ISO_DIR/boot/grub"

echo "[1/4] Assembling boot.asm..."
# assemble as 32-bit
nasm -f elf32 "$SRC_DIR/boot.asm" -o "$BUILD_DIR/boot.o"

echo "[2/4] Compiling kernel.cpp..."
# compile as 32-bit freestanding
g++ -m32 -ffreestanding -fno-exceptions -fno-rtti -O2 -c "$SRC_DIR/kernel.cpp" -o "$BUILD_DIR/kernel.o"

echo "[3/4] Linking..."
# link as 32-bit
ld -m elf_i386 -nostdlib -T "$SRC_DIR/link.ld" "$BUILD_DIR/boot.o" "$BUILD_DIR/kernel.o" -o "$BUILD_DIR/$KERNEL_BIN"

echo "[4/4] Building ISO..."
cp "$BUILD_DIR/$KERNEL_BIN" "$ISO_DIR/boot/"
cat > "$ISO_DIR/boot/grub/grub.cfg" <<EOF
set timeout=0
set default=0
menuentry "MinimalOS" {
    multiboot /boot/$KERNEL_BIN
    boot
}
EOF

grub-mkrescue -o "$ISO_NAME" "$ISO_DIR" >/dev/null 2>&1

echo "✅ Build complete!"
echo "ISO: $ISO_NAME"
echo "Run it with: qemu-system-x86_64 -cdrom $ISO_NAME"
