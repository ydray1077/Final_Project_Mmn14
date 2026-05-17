BADOP:         mov    #1 #2
unknown        r1, r2
               cmp    r1
               lea    #5, r1
               red    #3
               stop   r1
DATA:          .data  5,,6
STR:           .string hello
