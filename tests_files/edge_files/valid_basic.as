; basic instructions test
MAIN:   mov #5, r1
        add r1, LIST
        cmp r1, #10
        stop
LIST:   .data 10, -20, 30