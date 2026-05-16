mov:    add r1, r2        ; Error: Label name is an instruction
r3:     .data 10          ; Error: Label name is a register
.data:  .string "err"     ; Error: Label name is a directive
mcro stop                 ; Error: Macro name is a reserved word