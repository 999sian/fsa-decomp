@ ARM7TDMI multiboot. Header data (including artwork) stays in the owner's inputs.
@ The two branches, BIOS SWI, banked stacks and explicit SPSR/CPSR operations
@ are ARM startup/exception code, not output from an ordinary C function.
.syntax unified
.cpu arm7tdmi
.arm
.section .loader,"ax"
    b boot
    .incbin "client_thread.bin", 4, 0xbc
boot:
    b unpackAndEnter
    .space 0x1c                  @ boot fields, including channel and tick

@ Separate entry; the raw +0xc0 branch skips this exchange.
bootIdExchange:
    ldr r3, io
    mov r1, #0
    strh r1, [r3, #0x10]
    mov r1, #0xc0
    lsl r1, r1, #8
    strh r1, [r3, #4]
1:  ldrh r1, [r3, #0x28]
    ands r1, r1, #8
    bne 1b
    ldr r2, codePtr
    ldr r1, [r2]
    str r1, [r3, #0x24]
    .irp flag,4,2
2:  ldrh r0, [r3, #0x10]
    and r0, r0, #7
    cmp r0, #\flag
    bne 2b
    strh r0, [r3, #0x10]
    .endr
    ldr r0, [r3, #0x20]
    cmp r0, r1
3:  bne 3b
unpackAndEnter:
    ldr r0, compressed
    ldr r1, destination
    swi 0x110000
    ldr lr, destination
    bx lr
io:          .word 0x04000130
codePtr:     .word 0x020000ac
compressed:  .word 0x02000268
destination: .word clientBase
    .space 0x100

.section .startup,"ax"
    b startClient
    .incbin "stage2.bin", 4, 0xbc
startClient:
    mov r0, #0x12
    msr cpsr_fc, r0
    ldr sp, irqStack
    mov r0, #0x1f
    msr cpsr_fc, r0
    ldr sp, sysStack
    ldr r1, irqVector
    adr r0, dispatchIrq
    str r0, [r1]
    ldr r1, entry
    mov lr, pc
    bx r1
    b startClient
sysStack: .word 0x03007e00
irqStack: .word 0x03007fa0

dispatchIrq:
    mov r3, #0x04000000
    add r3, r3, #0x200
    ldr r2, [r3]
    ldrh r1, [r3, #8]
    mrs r0, spsr
    push {r0-r3, lr}
    mov r0, #1
    strh r0, [r3, #8]
    and r1, r2, r2, lsr #16
    mov ip, #0
    @ Serial first, then VBlank, VCount, HBlank, DMA0..3 and keypad.
    .irp mask,0x80,1,4,2,0x100,0x200,0x400,0x800,0x1000
    ands r0, r1, #\mask
    bne dispatch
    add ip, ip, #4
    .endr
    ands r0, r1, #0x2000
    strbne r0, [r3, #-0x17c]
4:  bne 4b
dispatch:
    strh r0, [r3, #2]
    mov r1, #0x2080
    bic r2, r2, r0
    and r1, r1, r2
    strh r1, [r3]
    mrs r3, cpsr
    bic r3, r3, #0xdf
    orr r3, r3, #0x1f
    msr cpsr_fc, r3
    ldr r1, table
    add r1, r1, ip
    ldr r0, [r1]
    stmdb sp!, {lr}
    add lr, pc, #0
    bx r0
    ldmia sp!, {lr}
    mrs r3, cpsr
    bic r3, r3, #0xdf
    orr r3, r3, #0x92
    msr cpsr_fc, r3
    pop {r0-r3, lr}
    strh r2, [r3]
    strh r1, [r3, #8]
    msr spsr_fc, r0
    bx lr
irqVector: .word 0x03007ffc
entry:     .word clientBase + 0x20d
table:     .word irqHandlers
