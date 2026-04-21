.ORIG x3000

START   ADD   R1, R2, R3      ; ADD (reg)
        ADD   R1, R1, #5      ; ADD (imm)

        AND   R4, R5, R6      ; AND (reg)
        AND   R4, R4, #0      ; AND (imm)

        XOR   R7, R1, R2      ; XOR (reg)
        XOR   R7, R7, #1      ; XOR (imm)

        LSHF  R0, R1, #2      ; left shift
        RSHFL R0, R1, #1      ; logical right shift
        RSHFA R0, R1, #1      ; arithmetic right shift

        LEA   R0, DATA        ; load address
        LDW   R1, R0, #0      ; load word
        STW   R1, R0, #1      ; store word

        LDB   R2, R0, #2      ; load byte
        STB   R2, R0, #3      ; store byte

        ADD   R1, R1, #-1
        BRp   POSITIVE        ; BRp
        BRz   ZERO            ; BRz
        BRn   NEGATIVE        ; BRn

POSITIVE BRnz  CONTINUE        ; BRnz

ZERO BRzp  CONTINUE        ; BRzp

NEGATIVE BRnp  CONTINUE        ; BRnp

CONTINUE BRnzp CONTINUE2       ; unconditional branch

CONTINUE2 JSR   SUBROUTINE 


SUBROUTINE ADD   R6, R6, #1
        JSRR  R5              ; jump to address in register
        RET

        TRAP  x25             ; HALT

DATA    .FILL x000A           ; word
        .FILL x0000
        .FILL x00FF           ; byte data
        .FILL x0000

        .END
