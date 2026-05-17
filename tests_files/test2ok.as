.entry START
.entry NUMS
mcro ONE_OPS
               clr    r0
               not    VALUE
               inc    r7
               dec    VALUE
               red    r2
               prn    r2
mcroend
START:         mov    #7, r0
               cmp    r0, r1
               add    NUMS, r3
               sub    #-2, VALUE
               lea    TEXT, r4
               ONE_OPS
               jsr    SUBR
               bne    %END
               jmp    END
SUBR:          prn    #65
               rts
END:           stop
VALUE:         .data 5
NUMS:          .data 1, -1, +12
TEXT:          .string "Az"
