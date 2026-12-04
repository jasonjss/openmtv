#ifndef MTV_ZH_H
#define MTV_ZH_H

#include "dec.h"

extern int g_lang_zh;   /* 1 when Traditional Chinese UI/text mode is active */

int zh_utf8_next(const u8 *s, u32 *cp);
int zh_utf8_next_far(u32 fp, u16 idx, u32 *cp);
int zh_has_glyph(u32 cp);
u8 zh_detect_font_color(void);
void zh_draw_glyph(u32 cp, u32 dst_bmp, int x, int y, u8 fg_col);
void zh_load_texts(void);
u32 zh_register_str(const char *s);

#endif
