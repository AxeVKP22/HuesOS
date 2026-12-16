bits 16
[org 0x7e00]

start:

    mov si, load
    call printString
    mov si, dap
    mov ah, 42h
    int 13h
    jc disk_error
    mov si, success
    call printString

    call getVbeInfo
    call getVbeModes
    call vbeSetMode

    mov si, newLine
    call printString
    mov si , protected
    call printString
    ;enbale protected mdoe
    cli
    in al, 0x92
    and al, 0xFE
    or al, 2
    out 0x92, al 

    lgdt [gdtDescriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp 0x08:protectedMode


getVbeInfo:
    mov si, vbe
    call printString
    mov ax, 0x4F00
    mov di, vbeInfo
    mov dword [vbeInfo], 0x32454256
    int 0x10

    cmp ax, 0x004F
    jne .failed

    mov si, success
    call printString
    ret

.failed:
    mov si, err
    call printString
    ret

getVbeModes:
    push ds
    push es

    xor ax, ax
    mov es, ax

    mov si, vbeInfo + 0x0E

    mov ax, [es:si]
    mov bx, [es:si + 2]

    mov ds, bx
    mov si, ax

.nextMode:
    mov cx, [ds:si]

    cmp cx, 0xFFFF
    je .done

    push ds
    push si
    push cx

    mov ax, 0x4F01
    mov di, vbeModes
    int 0x10

    cmp ax, 0x004F
    jne .reject

    cmp byte [es:vbeModes + 0x19], 32
    jne .reject

    cmp byte [es:vbeModes + 0x1B], 6
    jne .reject

    test word [es:vbeModes], 0x0080
    jz .reject

    mov [usingMode], cx
    pop cx
    pop si
    pop ds
    mov al, [usingMode+1]
    call print_hex
    mov al, [usingMode]
    call print_hex
    jmp .done

.reject:
    pop cx
    pop si
    pop ds

    add si, 2
    jmp .nextMode

.done:
    pop es
    pop ds
    ret

vbeSetMode:
    mov ax, 0x4F02
    mov bx, [usingMode]
    int 0x10

    cmp ax, 0x004F
    jne .failed
    ret
.failed:
    mov si, err
    call printString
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

vbe db "getting vbe info...", 0
load db "reading kernel...", 0
protected db "entering protected mode...", 0

space db " ", 0
newLine db 0x0d, 0x0a, 0

err db "error",0x0d , 0x0a, 0
success db "success",0x0d , 0x0a, 0

error_code db 0

usingMode dw 0xFFFF

vbeInfo equ 0x5000
vbeModes equ 0x5200

dap:
    db 0x10
    db 0x00
    dw 9 ;n of sectrors

    dw 0x8000
    dw 0x0000

    dq 0x0000000000000003 ;lba 2



;jmp to kerne;
bits 32
protectedMode:
    cld

    mov ax, 0x10
    mov ds, ax
    mov es, ax  
    mov ss, ax
    mov esp, 0x90000

    mov esi, 0x8000
    mov edi, 0x100000

    mov ecx, 6144/4
    rep movsd

    jmp 0x08:0x100000


gdtStart:

gdtNull:
    dq 0x0000000000000000

gdtKernelCode:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0x9a
    db 0xcf
    db 0x00

gdtKernelData:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0x92
    db 0xcf
    db 0x00

gdtUserCode:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0xfa
    db 0xcf
    db 0x00

gdtUserData:
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 0xf2
    db 0xcf
    db 0x00

gdtEnd:

gdtDescriptor:
    dw gdtEnd - gdtStart - 1
    dd gdtStart

times 1024-($-$$) db 0