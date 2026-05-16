mcro MYMACRO
    add r1, r2
    inc r3
mcroend
START:  mov #10, r1
        MYMACRO
        stop