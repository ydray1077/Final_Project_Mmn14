lea #5, r1                ; Error: lea accepts only a label as source
jmp #100                  ; Error: jmp does not accept immediate addressing
stop r1                   ; Error: stop does not accept operands
.extern EXT
jsr %EXT                  ; Error: Relative addressing to an external symbol is forbidden