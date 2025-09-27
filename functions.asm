section .data
    b1  dq 0.6;         coefficient for fi
    c1  dq 3.0
    z2  dq 1.0
    a2  dq -6.0
    b2  dq 12.0
    c2  dq -9.0
    b3  dq 3.0
    
    c1p dq 0.6;         coefficient for fip
    a2p dq 3.0
    b2p dq -12.0
    c2p dq 12.0
    a3p dq -3.0

    t3  dq 2.0;         coefficient for tests
    
section .text
global f1
global f2
global f3
global f1p
global f2p
global f3p
global test1
global test2
global test3
global test1p
global test2p
global test3p
   
f1:; 0.6x + 3
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[b1]
    fld  qword[ebp + 8]
    fmulp
    fld  qword[c1]
    faddp
    
    leave
    ret
f2:; (x - 2)^3 - 1;  ==  x^3 - 6x + 12x - 9
    push ebp
    mov  ebp, esp
    
    finit
    fld qword[z2]
    fld qword[ebp + 8]
    fld qword[ebp + 8]
    fld qword[ebp + 8]
    fmulp
    fmulp
    fmulp
    fld qword[a2]
    fld qword[ebp + 8]
    fld qword[ebp + 8]
    fmulp
    fmulp
    faddp
    fld qword[b2]
    fld qword[ebp + 8]
    fmulp
    faddp
    fld qword[c2]
    faddp
    
    leave
    ret 
f3:;  3 / x
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[b3]
    fld  qword[ebp + 8]
    fdivp
    
    leave
    ret
f1p:; 0.6
    push ebp
    mov ebp, esp
    
    finit
    fld qword[c1p]
    
    leave
    ret
f2p:; 3x^2 - 12x + 12
    push ebp
    mov  ebp, esp
    
    finit
    fld qword[a2p]
    fld qword[ebp + 8]
    fld qword[ebp + 8]
    fmulp
    fmulp
    fld qword[b2p]
    fld qword[ebp + 8]
    fmulp
    faddp
    fld qword[c2p]
    faddp
    
    leave
    ret
f3p:; -3 / x^2
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[a3p]
    fld  qword[ebp + 8]
    fsqrt
    fdivp
    
    leave
    ret

test1:; x
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[ebp + 8]
    
    leave
    ret
    
test2:; x^2
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[ebp + 8]
    fld  qword[ebp + 8]
    fmulp
    
    leave
    ret

test3:; sqrt(x)
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[ebp + 8]
    fsqrt
    
    leave
    ret
    
test1p:; 1
    push ebp
    mov  ebp, esp
    
    finit
    fld1
    
    leave
    ret

test2p:; 2x
    push ebp
    mov  ebp, esp
    
    finit
    fld  qword[t3]
    fld  qword[ebp + 8]
    fmulp
    
    leave
    ret

test3p:; 1 / (2 * sqrt(x))
    push ebp
    mov  ebp, esp
    
    finit
    fld1
    fld  qword[t3]
    fld  qword[ebp + 8]
    fsqrt
    fmulp
    fdivp
    
    leave
    ret
