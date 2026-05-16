VERYLONGVALUETHATISWAYBEYOND31CHARACTERS: stop ; שגיאה: תווית ארוכה מדי
MYLAB: inc r1
MYLAB: dec r2             ; שגיאה: הגדרת תווית כפולה
.extern EXT
.entry EXT                ; שגיאה: סמל לא יכול להיות גם extern וגם entry
.entry UNDEFINED          ; שגיאה: סמל entry לא מוגדר בקובץ