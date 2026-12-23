bits 16
[org 0x7c00]

start:
    mov [bootDrive], dl

    mov ah, 0x08
    xor di, di
    mov es, di
    int 0x13

    mov [driveCount], dl

    mov al, [driveCount]
    call print_hex

    cli
    hlt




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

err db "err", 0
error_code db 0
bootDrive db 0

driveCount db 0

times 512-($-$$) db 0