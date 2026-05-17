.extern EXT1
.extern EXT2
.entry OPEN
.entry DATA1
OPEN:          lea    DATA1, r5
               mov    EXT1, r0
               cmp    EXT1, EXT2
               add    r0, DATA1
               bne    %OPEN
               jsr    EXT2
               prn    DATA1
               stop
DATA1:         .data 0, 2047, -2048
MSG:           .string "!"
