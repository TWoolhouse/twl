TITLE _tw_coro

.CODE

; _tw_coro_reg* __tw_coro_scheduler_now_reg(void);
EXTERN __tw_coro_scheduler_now_reg : PROC
; _tw_coro_reg* __tw_coro_scheduler_pick_reg(void);
EXTERN __tw_coro_scheduler_pick_reg : PROC

; void tw_coro_yield(void);
tw_coro_yield PROC PUBLIC
	call __tw_coro_scheduler_now_reg
	; rax now has the address of the current coroutine's register set.
	call __tw_coro_reg_save
	call __tw_coro_scheduler_pick_reg
	; rax now has the address of the nexts coroutine's register set.
	call __tw_coro_reg_load
	ret
tw_coro_yield ENDP

; void __tw_coro_resume(__tw_coro_reg* rcx);
__tw_coro_resume PROC PUBLIC
	mov rax, rcx
	call __tw_coro_reg_load
	ret

__tw_coro_resume ENDP

; void __tw_coro_reg_save(__tw_coro_reg* rax);
__tw_coro_reg_save PROC
	mov [rax],    rsp
	mov [rax+8],  rbp
	; mov [rax+16], rcx ; needed for arg passing; No reason to save it.
	mov [rax+24], rbx
	mov [rax+32], rsi
	mov [rax+40], rdi
	mov [rax+48], r15
	mov [rax+56], r14
	mov [rax+64], r13
	mov [rax+72], r12

	; TODO: ymm0?
	; Feature testing AVX.
	movdqa [rax+80],  xmm6
	movdqa [rax+96],  xmm7
	movdqa [rax+112], xmm8
	movdqa [rax+128], xmm9
	movdqa [rax+144], xmm10
	movdqa [rax+160], xmm11
	movdqa [rax+192], xmm12
	movdqa [rax+208], xmm13
	movdqa [rax+224], xmm14
	movdqa [rax+240], xmm15

	ret

__tw_coro_reg_save ENDP

; void __tw_coro_reg_load(__tw_coro_reg* rax);
__tw_coro_reg_load PROC
	mov rsp, [rax]
	mov rbp, [rax+8]
	mov rcx, [rax+16] ; needed for arg passing when bootstrapping a coroutine
	mov rbx, [rax+24]
	mov rsi, [rax+32]
	mov rdi, [rax+40]
	mov r15, [rax+48]
	mov r14, [rax+56]
	mov r13, [rax+64]
	mov r12, [rax+72]

	movdqa xmm6,  [rax+80]
	movdqa xmm7,  [rax+96]
	movdqa xmm8,  [rax+112]
	movdqa xmm9,  [rax+128]
	movdqa xmm10, [rax+144]
	movdqa xmm11, [rax+160]
	movdqa xmm12, [rax+192]
	movdqa xmm13, [rax+208]
	movdqa xmm14, [rax+224]
	movdqa xmm15, [rax+240]
	ret

__tw_coro_reg_load ENDP

END
