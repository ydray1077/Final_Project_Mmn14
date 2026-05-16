VERYLONGVALUETHATISWAYBEYOND31CHARACTERS: stop ; Error: Label is too long
MYLAB: inc r1
MYLAB: dec r2             ; Error: Duplicate label definition
.extern EXT
.entry EXT                ; Error: Symbol cannot be both extern and entry
.entry UNDEFINED          ; Error: entry symbol is not defined in the file