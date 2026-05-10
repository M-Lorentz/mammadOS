set disassembly-flavor intel
target remote | qemu-system-x86_64 -S -gdb stdio -hda build/disk.img -m 4096
