
; vec_fma_loop4.asm - Fused Multiply-Add loop with unroll factor 4 processing 4x4 blocks of double-precision floating
; point numbers using AVX2 instructions

;INCLUDELIB OLDNAMES

;EXTRN	__security_check_cookie:PROC

;extern "C"
;void __vectorcall vec_fma_loop4(double* a, double scalar, double* b, int n);


PUBLIC	vec_fma_loop4@@32

;	COMDAT vec_fma_loop4

_TEXT	SEGMENT
a$ = 8
scalar$ = 16
b$ = 24
n_times$ = 32

vec_fma_loop4@@32 PROC			; COMDAT

; __vectorcall convention:
;
; When any of the first four arguments in order from left to right are integer type arguments, they are passed in
; the register that corresponds to that position—RCX, RDX, R8, or R9.
;
; When any of the first six arguments in order from left to right are vector type arguments,
; they are passed by value in SSE vector registers 0 to 5 according to argument position.
;
; Floating-point and __m128 types are passed in XMM registers, and __m256 types are passed in YMM registers.
; In our case we pass a scalar (which is double-precision fp number) as the second arg, so it comes in xmm1.m128_f64[0]
;
;   arg     name    type           register          description
;   ----------------------------------------------------------------------------
;	1       a       double const*  rcx	             input vector a
;   2       scalar  double         xmm1.m128_f64[0]  scalar to multiply vector a elements by 
;	3       b       double*        r8                input/output vector b : will be updated with b[i] += a[i] * scalar
;	4       n       unsigned int   r9	             number of 4x4 blocks of doble-precision ft numbers to process (we use r9d, which is lower half of r9)
;

    test r9d, r9d
    jle	SHORT end@vec_fma_loop4

    prefetchnta [r8+1024]   ; 8192

    ; r9 (or r9d) = n
    ;mov     rax, r9        ; copy n into rax (use movsxd rax, r9d if you need sign-extension from 32-bit)
    movsxd  rax, r9d       ; sign-extend r9d into rax
    shl     rax, 7         ; rax := rax * 128 (2^7)
    add     rax, rcx       ; rax := rcx + n*128

	vbroadcastsd ymm0, xmm1     ; load and broadcast scalar double-precision floating point value (from xmm1.m128_f64[0] in our case) to a 256-bit destination operand (ymm0.m256_f64[0..3] in our case) 

next@vec_fma_loop4:

    ; Load 4x4 block of double-precision floating point values from a into ymm1, ymm2, ymm3, ymm4
    vmovupd	ymm1, YMMWORD PTR [rcx]
    vmovupd	ymm2, YMMWORD PTR [rcx+32]
    vmovupd	ymm3, YMMWORD PTR [rcx+64]
    vmovupd	ymm4, YMMWORD PTR [rcx+96]

    ; Fused Multiply-Add (FMA): calculate a[i] * scalar + b[i] and put results into ymm1, ymm2, ymm3, ymm4
    vfmadd213pd ymm1, ymm0, YMMWORD PTR [r8]
    vfmadd213pd ymm2, ymm0, YMMWORD PTR [r8+32]
    vfmadd213pd ymm3, ymm0, YMMWORD PTR [r8+64]
    vfmadd213pd ymm4, ymm0, YMMWORD PTR [r8+96]
    
    ; Store results back to vector b
    vmovupd	YMMWORD PTR [r8], ymm1
    vmovupd	YMMWORD PTR [r8+32], ymm2
    vmovupd	YMMWORD PTR [r8+64], ymm3
    vmovupd	YMMWORD PTR [r8+96], ymm4

    add rcx, 128    ; advance to the next block of 4x4 elements of a
    add r8, 128     ; advance to the next block of 4x4 elements of b

    cmp rcx, rax
    jl	SHORT next@vec_fma_loop4

end@vec_fma_loop4:

    vzeroupper
    ret	0
vec_fma_loop4@@32 ENDP
_TEXT	ENDS
END
