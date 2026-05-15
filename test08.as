        mov #1, r1
        mov #0, r2
LOOP:   add r1, r2
        bne %LOOP
        stop
