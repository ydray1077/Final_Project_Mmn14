        .extern EXTFUNC
        .entry MAIN
MAIN:   mov #1, r1
        jsr EXTFUNC
        stop
