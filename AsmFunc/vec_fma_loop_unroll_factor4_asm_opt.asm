
; vec_fma_loop.asm
include listing.inc

INCLUDELIB OLDNAMES

EXTRN	__security_check_cookie:PROC

PUBLIC	vec_fma_loop_unroll_factor4_asm@@32

;	COMDAT vec_fma_loop_unroll_factor4_asm

_TEXT	SEGMENT
a$ = 8
scalar$ = 16
b$ = 24
n_times$ = 32

vec_fma_loop_unroll_factor4_asm@@32 PROC			; COMDAT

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
;	4       n       int            r9	             number of 4x4 blocks of doble-precision ft numbers to process (we use r9d, which is lower half of r9)
;

    prefetchnta [r8+20480]

    xor r10d, r10d                      ; 0 => r10d

	vbroadcastsd ymm0, xmm1	; load and broadcast scalar double-precision floating point value (from xmm1.m128_f64[0] in our case) to a 256-bit destination operand (ymm0.m256_f64[0..3] in our case) 

    test r9d, r9d
    jle	SHORT $LN11@vec_fma_lo      ; jump to the end of loop

    ; r9 (or r9d) = n
    mov     rax, r9        ; copy n into rax (use movsxd rax, r9d if you need sign-extension from 32-bit)
    shl     rax, 7         ; rax := rax * 128 (2^7)
    add     rax, rcx       ; rax := rcx + n*128

$LL4@vec_fma_lo:                    ; next iteration label

    ; Load 4x4 block of double-precision floating point values from a
    vmovupd	ymm1, YMMWORD PTR [rcx]
    vmovupd	ymm2, YMMWORD PTR [rcx+32]
    vmovupd	ymm3, YMMWORD PTR [rcx+64]
    vmovupd	ymm4, YMMWORD PTR [rcx+96]

    ; Fused Multiply-Add (FMA) operations: calculate a[i] * scalar + b[i] and put results into ymm1, ymm2, ymm3, ymm4
    vfmadd213pd ymm1, ymm0, YMMWORD PTR [r8]
    vfmadd213pd ymm2, ymm0, YMMWORD PTR [r8+32]
    vfmadd213pd ymm3, ymm0, YMMWORD PTR [r8+64]
    vfmadd213pd ymm4, ymm0, YMMWORD PTR [r8+96]
    
    ; Store results back to vector b
    vmovupd	YMMWORD PTR [r8], ymm1
    vmovupd	YMMWORD PTR [r8+32], ymm2
    vmovupd	YMMWORD PTR [r8+64], ymm3
    vmovupd	YMMWORD PTR [r8+96], ymm4

    add r10d, 1
    add rcx, 128    ; advance to the next block of 4x4 elements of a
    add r8, 128     ; advance to the next block of 4x4 elements of b
    cmp rcx, rax
    jl	SHORT $LL4@vec_fma_lo
$LN11@vec_fma_lo:

    ;vzeroupper
    ret	0
vec_fma_loop_unroll_factor4_asm@@32 ENDP
_TEXT	ENDS
END


