; This file tests macro definition with a reserved register name

MAIN: add r1, r2

mcro r3
    inc r4
    dec r5
mcroend

      r3
END: stop