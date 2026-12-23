.DEFAULT_GOAL := all

CC = gcc
LD = ld
NASM = nasm
OBJCOPY = objcopy

VGA ?= 0
VBE ?= 1
USB ?= 0
PS2 ?= 1

BUILD = build

CFLAGS = -m32 -ffreestanding -fno-pie -fno-pic \
	-fno-stack-protector \
	-fno-asynchronous-unwind-tables \
	-fno-unwind-tables \
	-fomit-frame-pointer \
	-fno-builtin \
	-ffunction-sections \
	-fdata-sections \
	-Os \
	-Isrc

LDFLAGS = -m elf_i386 -T linker.ld

ifeq ($(VGA),1)
CFLAGS += -DENABLE_VGA
endif

ifeq ($(VBE),1)
CFLAGS += -DENABLE_VBE
endif

ifeq ($(USB),1)
CFLAGS += -DENABLE_USB
endif

ifeq ($(PS2),1)
CFLAGS += -DENABLE_PS2
endif

OBJECTS = \
	$(BUILD)/kernel.o \
	$(BUILD)/terminal.o \
	$(BUILD)/shell.o \
	$(BUILD)/stdio.o \
	$(BUILD)/memcpy.o \
	$(BUILD)/io.o \
	$(BUILD)/sti.o \
	$(BUILD)/pic.o \
	$(BUILD)/idt.o \
	$(BUILD)/lidt.o

ifeq ($(VGA),1)
OBJECTS += $(BUILD)/vga.o
endif

ifeq ($(VBE),1)
OBJECTS += $(BUILD)/vbe.o
OBJECTS += $(BUILD)/font.o
endif

ifeq ($(USB),1)
OBJECTS += \
	$(BUILD)/usbCore.o \
	$(BUILD)/xhci.o
endif

ifeq ($(PS2),1)
OBJECTS += \
	$(BUILD)/ps2Keyboard.o \
	$(BUILD)/ps2Handler.o
endif

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/kernel.o: src/kernel/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/terminal.o: src/kernel/term/terminal.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD)/shell.o: src/kernel/term/shell.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/stdio.o: src/lib/stdio/stdio.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/usbCore.o: src/drivers/usb/core/usbCore.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/xhci.o: src/drivers/usb/xhci/xhci.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/ps2Keyboard.o: src/drivers/ps2/keyboard/ps2Keyboard.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/ps2Handler.o: src/drivers/ps2/keyboard/asm/ps2Handler.S | $(BUILD)
	$(CC) $(CFLAGS) -D__ASSEMBLER__ -E -P $< -o $(BUILD)/ps2Handler.i
	$(NASM) -f elf32 $(BUILD)/ps2Handler.i -o $@

$(BUILD)/vga.o: src/drivers/vga/vga.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/vbe.o: src/drivers/vbe/vbe.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
	
$(BUILD)/font.o: src/drivers/vbe/font.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/pic.o: src/kernel/ints/pic/pic.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/idt.o: src/kernel/ints/idt/idt.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/lidt.o: src/kernel/ints/idt/asm/lidt.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/memcpy.o: src/lib/asm/memcpy.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/io.o: src/kernel/asm/io/io.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/sti.o: src/kernel/asm/sti.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/boot.bin: src/boot/boot.asm | $(BUILD)
	$(NASM) -f bin $< -o $@

$(BUILD)/install.bin: src/boot/install.asm | $(BUILD)
	$(NASM) -f bin $< -o $@

$(BUILD)/switch.bin: src/boot/switch.asm | $(BUILD)
	$(NASM) -f bin $< -o $@

$(BUILD)/kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $^ -o $@

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@
#$(BUILD)/install.bin truncate -s 10240 $@
$(BUILD)/os.img: $(BUILD)/boot.bin $(BUILD)/install.bin  $(BUILD)/switch.bin $(BUILD)/kernel.bin
	cat $^ > $@
	truncate -s 10240 $@
	stat -c '%s' $(BUILD)/kernel.bin
	@echo "ez: $@"

all: $(BUILD)/os.img

clean:
	rm -rf $(BUILD)

.PHONY: all clean
