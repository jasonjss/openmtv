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
u32 zh_register_db_str(const char *s);
const char *zh_db_film(u16 id, int idx);
const char *zh_db_series(u16 id, int idx);
const char *zh_db_script(u16 id, int idx);
const char *zh_db_ad(u16 id, int idx);
const char *zh_db_news_node(u16 id);
const char *zh_db_news_topic(u16 id, int idx);

#endif
