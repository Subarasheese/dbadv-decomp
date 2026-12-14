/* func_08115AA0: SoftReset from the BIOS-call library: clears IME, sets sp and issues svc 1 and svc 0; setting sp cannot be represented as C.
 * Generated from the ROM by tools/asm_unit.py. */

asm(
    "	.text\n"
    "	.align 2, 0\n"
    "	.syntax unified\n"
    "	.thumb\n"
    "	.thumb_func\n"
    "	.global func_08115AA0\n"
    "	.type func_08115AA0, %function\n"
    "func_08115AA0:\n"
    "	ldr r3, L_08115AB0\n"
    "	movs r2, #0x0\n"
    "	strb r2, [r3]\n"
    "	ldr r1, L_08115AB4\n"
    "	mov sp, r1\n"
    "	svc #0x1\n"
    "	svc #0x0\n"
    "	movs r0, r0\n"
    "L_08115AB0:\n"
    "	.4byte 0x04000208\n"
    "L_08115AB4:\n"
    "	.4byte 0x03007F00\n"
    "	.size func_08115AA0, .-func_08115AA0\n"
    "	.syntax divided\n"
);
