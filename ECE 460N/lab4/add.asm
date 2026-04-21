.ORIG x3000
;R6 = 1 = m[x4000]
AND R6, R6, #0
ADD R6, R6, #1
LEA R0, ADR1
LDW R1, R0, #0
STW R6, R1, #0
AND R4, R4, #0 ;clears out accumlator early
LEA R0, ADR2
LDW R1, R0, #0
ADD R6, R6, #5
ADD R6, R6, #14 ;lc3b 5-bit restriction with add

SUM_LP LDB R3, R1, #0
ADD R4, R4, R3
ADD R1, R1, #1
ADD R6, R6, #-1
BRZP SUM_LP

LEA R7, ADR3 ;store result to xC014
LDW R0, R7, #0
STW R4, R0, #0

AND R0, R0, #0 ;trigger protection exception
STW R7, R0, #0

;unaligned access 
;ADD R0, R0, #3
;STW R4, R0, #0

HALT

ADR1 .FILL x4000
ADR2 .FILL xC000
ADR3 .FILL xC014

.END