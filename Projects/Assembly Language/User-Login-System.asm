.model small
.stack 100h

.data
menu db 13,10,"1. Sign Up",13,10,"2. Login",13,10,"Choice: $"
cont db 13,10,"Continue? (y/n): $"

msg_reg1 db 13,10,"Create Username: $"
msg_reg2 db 13,10,"Create Password: $"

msg_log1 db 13,10,"Login Username: $"
msg_log2 db 13,10,"Login Password: $"

success db 13,10,"Login Successful! $"
fail db 13,10,"Login Failed! $"
saved db 13,10,"User Registered Successfully! $"

reg_user db 20 dup('$')
reg_pass db 20 dup('$')
log_user db 20 dup('$')
log_pass db 20 dup('$')

filename db "users.dat",0
filehandle dw ?

.code
main proc
    mov ax,@data
    mov ds,ax

; ===== LOAD DATA FROM FILE IF EXISTS =====
    lea dx,filename
    mov ax,3D00h
    int 21h
    jc no_file

    mov filehandle,ax

    mov bx,filehandle
    lea dx,reg_user
    mov cx,20
    mov ah,3Fh
    int 21h

    mov bx,filehandle
    lea dx,reg_pass
    mov cx,20
    mov ah,3Fh
    int 21h

    mov ah,3Eh
    mov bx,filehandle
    int 21h

no_file:

; ================= MENU =================
start_menu:
    lea dx,menu
    mov ah,09h
    int 21h

    mov ah,01h
    int 21h
    cmp al,'1'
    je go_register
    cmp al,'2'
    je go_login
    jmp start_menu

go_register: jmp register
go_login:    jmp login

; ================= REGISTER =================
register:
    lea dx,msg_reg1
    mov ah,09h
    int 21h

    lea si,reg_user
ru_loop:
    mov ah,01h
    int 21h
    cmp al,13
    je ru_done
    mov [si],al
    inc si
    jmp ru_loop
ru_done:
    mov byte ptr [si],'$'

    lea dx,msg_reg2
    mov ah,09h
    int 21h

    lea si,reg_pass
rp_loop:
    mov ah,01h
    int 21h
    cmp al,13
    je rp_done
    mov [si],al
    inc si
    jmp rp_loop
rp_done:
    mov byte ptr [si],'$'

; ===== SAVE DATA TO FILE =====
    lea dx,filename
    mov cx,0
    mov ah,3Ch
    int 21h
    mov filehandle,ax

    mov bx,filehandle
    lea dx,reg_user
    mov cx,20
    mov ah,40h
    int 21h

    mov bx,filehandle
    lea dx,reg_pass
    mov cx,20
    mov ah,40h
    int 21h

    mov ah,3Eh
    mov bx,filehandle
    int 21h

    lea dx,saved
    mov ah,09h
    int 21h
    jmp ask_continue

; ================= LOGIN =================
login:
    lea dx,msg_log1
    mov ah,09h
    int 21h

    lea si,log_user
lu_loop:
    mov ah,01h
    int 21h
    cmp al,13
    je lu_done
    mov [si],al
    inc si
    jmp lu_loop
lu_done:
    mov byte ptr [si],'$'

    lea dx,msg_log2
    mov ah,09h
    int 21h

    lea si,log_pass
lp_loop:
    mov ah,01h
    int 21h
    cmp al,13
    je lp_done
    mov [si],al
    inc si
    jmp lp_loop
lp_done:
    mov byte ptr [si],'$'

    lea si,reg_user
    lea di,log_user
    call compare
    cmp al,0
    jne login_fail_long

    lea si,reg_pass
    lea di,log_pass
    call compare
    cmp al,0
    jne login_fail_long

    lea dx,success
    mov ah,09h
    int 21h
    jmp ask_continue

login_fail_long:
    jmp login_fail

login_fail:
    lea dx,fail
    mov ah,09h
    int 21h

; ================= CONTINUE =================
ask_continue:
    lea dx,cont
    mov ah,09h
    int 21h

    mov ah,01h
    int 21h
    cmp al,'y'
    je cont_yes
    cmp al,'Y'
    je cont_yes
    jmp exit_program

cont_yes:
    jmp start_menu

exit_program:
    mov ah,4Ch
    int 21h

main endp

; ===== STRING COMPARE PROCEDURE =====
compare proc
next_char:
    mov al,[si]
    mov bl,[di]
    cmp al,bl
    jne not_equal
    cmp al,'$'
    je equal
    inc si
    inc di
    jmp next_char
equal:
    mov al,0
    ret
not_equal:
    mov al,1
    ret
compare endp

end main