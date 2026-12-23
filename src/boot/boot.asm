bits 16
[org 0x7c00]

start:
    mov [bootDrive], dl
    
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    sti

    mov [bootDrive], dl
    mov al,dl
    call print_hex

    ; print S
    mov si, booting
    call printString
    
    ; set video mode 03h
    mov ax, 0x0003
    int 0x10
    jmp choose

choose:
    call getTicks
    mov dword [curTicks], eax
    
    mov si, loadMsg
    call printString
    mov si, installMsg
    call printString
    jmp .loop

.loop:
    call keyboardPoll
    jnz .key

    call getTicks
    sub eax, dword [curTicks]
    
    cmp eax, 18
    jae .update 

    hlt
    jmp .loop

.update:
    add dword [curTicks], 18
    dec byte [seconds]

    mov si, [seconds]
    call print_hex

    cmp byte [seconds], 0
    je load

    jmp .loop

.key:
    cmp al, '1'
    jz load
    cmp al, '2'
    jz install

    jmp .loop

install:
    mov si, loadingInstaller
    call printString

    ; read sector 2
    mov ah, 0x02
    mov al, 1          ; sectors to read
    mov ch, 0          ; cylinder
    mov cl, 2          ; sector (starts at 1)
    mov dh, 0          ; head
    mov dl, [bootDrive]

    xor bx, bx
    mov es, bx
    mov bx, 0x7e00     ; load address 0000:7e000

    int 0x13
    jc disk_error


    ; success
    mov si, success
    call printString
    xchg bx,bx
    mov dl, [bootDrive]
    jmp 0x0000:0x7e00

    cli
    hlt


load:
    
    mov si, loading2nd
    call printString

    ; read sector 2wwwwwwwwwww
    mov ah, 0x02
    mov al, 2          ; sectors to read
    mov ch, 0          ; cylinder
    mov cl, 3          ; sector (starts at 1)
    mov dh, 0          ; head
    mov dl, [bootDrive]

    xor bx, bx
    mov es, bx
    mov bx, 0x7e00     ; load address 0000:7e000

    int 0x13
    jc disk_error


    ; success
    mov si, success
    call printString
    xchg bx,bx
    mov dl, [bootDrive]
    jmp 0x0000:0x7e00

    cli
    hlt


    ;ah scancode
keyboardPoll:
    mov ah, 1h
    int 0x16
    jz .return

.has_key:
    mov ah, 00h
    int 16h

.return:
    ret



;eax ticks
getTicks:
    push ecx
    push dx

    mov ah, 0h
    int 0x1A

    shl ecx, 16
    movzx eax, dx
    or eax, ecx


    pop dx
    pop ecx
    ret

;si string
printString:
.loop:
    lodsb
    cmp al, 0
    je .done

    mov ah, 0x0e
    int 0x10

    jmp .loop

.done:
    ret

disk_error:
    mov [error_code], ah

    mov al, [error_code]
    call print_hex
    mov si, err
    call printString
    

    cli
    hlt

; print byte in AL as hex
print_hex:
    pusha

    mov bl, al

    mov al, bl
    shr al, 4
    call print_nibble

    mov al, bl
    and al, 0x0f
    call print_nibble

    popa
    ret

; print low nibble in AL
print_nibble:
    cmp al, 9
    jbe .digit

    add al, 'A' - 10
    jmp .print

.digit:
    add al, '0'

.print:
    mov ah, 0x0e
    int 0x10
    ret

curTicks dd 0
seconds db 10

bootDrive db 0
error_code db 0

debug db "here",0

loadMsg db "[1] boot from current device",0x0d , 0x0a, 0
installMsg db "[2] install OS on other device",0x0d , 0x0a, 0

booting db "booting...",0
loading2nd db "reading 2nd stage bootloader...",0
loadingInstaller db "reading installer...", 0


success db "success",0x0d , 0x0a, 0
err db "error", 0x0d , 0x0a, 0

times 510-($-$$) db 0
dw 0xaa55

;cat build/kernel.map
;ndisasm -b 16 -o 0x7C00 build/os.img
;qemu-system-i386 -drive format=raw,file=build/os.img
;ndisasm -b 16 build/os.img 
;dd if=//home/axe/gitProjects/HuesOS/HuesOS32Bit/build/os.img of=/dev/sda bs=4M status=progress conv=fsync