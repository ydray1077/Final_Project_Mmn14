.entry EXT
.extern EXT
.entry MISSING
.extern OUTSIDE
START:         mov    #1, r1
START:         add    r1, r2
add:           stop
1BAD:          stop
               jmp    %OUTSIDE
               bne    %DATA
               mov    UNDEF, r3
DATA:          .data  7
