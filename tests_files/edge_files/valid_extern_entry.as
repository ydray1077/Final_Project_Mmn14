.extern EXTLABEL
.entry START
START:  mov #10, EXTLABEL
        add EXTLABEL, r1
        stop