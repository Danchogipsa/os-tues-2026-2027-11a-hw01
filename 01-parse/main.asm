
default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
    xor rbx, rbx

.next_digit:
    movzx eax, byte [rsi]
    test al, al
    jz .done

    sub al, '0'
    imul rbx, rbx, 10
    movzx rax, al
    add rbx, rax

    inc rsi
    jmp .next_digit

.done:
    ret

print:
    mov r8, rbx
    lea r9, [buffer + 20]
    xor r10d, r10d

.convert:
    mov rax, r8
    xor edx, edx
    mov ecx, 10
    div rcx

    add dl, '0'
    dec r9
    mov [r9], dl

    inc r10
    mov r8, rax

    test r8, r8
    jnz .convert

    mov eax, 1
    mov edi, 1
    mov rsi, r9
    mov edx, r10d
    syscall

    ret

_start:
    mov rsi, number
    call parse
    inc rbx
    call print

    mov eax, 60
    xor edi, edi
    syscall
