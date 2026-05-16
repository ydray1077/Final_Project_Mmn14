MAIN:   mov #0, r1
LOOP:   inc r1
        cmp r1, #5
        bne %LOOP
        stop