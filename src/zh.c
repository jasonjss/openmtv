/* Traditional Chinese (UTF-8) text rendering on the 4x hr-pixel layer
 * and external translation loader for OpenMTV.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "hr.h"
#include "zh.h"

int g_lang_zh = 0;

extern const uint32_t zh_font_count;
extern const uint32_t zh_font_cps[];
extern const uint8_t zh_font_bmp[][72];

int zh_utf8_next(const u8 *s, u32 *cp) {
    u8 c = s[0];
    if (c < 0x80) {
        *cp = c;
        return 1;
    }
    if (c >= 0xC2 && (c & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
        *cp = ((u32)(c & 0x1F) << 6) | (u32)(s[1] & 0x3F);
        return 2;
    }
    if ((c & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) {
        *cp = ((u32)(c & 0x0F) << 12) | ((u32)(s[1] & 0x3F) << 6) | (u32)(s[2] & 0x3F);
        return 3;
    }
    if ((c & 0xF8) == 0xF0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80 && (s[3] & 0xC0) == 0x80) {
        *cp = ((u32)(c & 0x07) << 18) | ((u32)(s[1] & 0x3F) << 12) | ((u32)(s[2] & 0x3F) << 6) | (u32)(s[3] & 0x3F);
        return 4;
    }
    *cp = c;
    return 1;
}

int zh_utf8_next_far(u32 fp, u16 idx, u32 *cp) {
    u8 buf[4];
    buf[0] = FP8(fp, idx);
    if (buf[0] < 0x80) {
        *cp = buf[0];
        return 1;
    }
    buf[1] = FP8(fp, (u16)(idx + 1));
    buf[2] = buf[1] ? FP8(fp, (u16)(idx + 2)) : 0;
    buf[3] = buf[2] ? FP8(fp, (u16)(idx + 3)) : 0;
    return zh_utf8_next(buf, cp);
}

static const u8 *zh_find_glyph(u32 cp) {
    u32 lo = 0, hi = zh_font_count;
    while (lo < hi) {
        u32 mid = lo + (hi - lo) / 2;
        u32 v = zh_font_cps[mid];
        if (v == cp) return zh_font_bmp[mid];
        if (v < cp) lo = mid + 1;
        else hi = mid;
    }
    return NULL;
}

int zh_has_glyph(u32 cp) {
    return cp >= 0x80 && zh_find_glyph(cp) != NULL;
}

/* Inspect the current 8px bitmap font ('A' or '0') to pick its foreground palette index. */
u8 zh_detect_font_color(void) {
    u32 font_ptr = g_font ? g_room_gfx2 : g_font_2;
    u16 fseg = FPSEG(font_ptr), foff = FPOFF(font_ptr);
    u8 ch = g_font_map('A') ? 'A' : (g_font_map('0') ? '0' : 0);
    if (!ch) return 15;
    /* In text_draw_2: header = font_ptr + (glyph_idx << 3) - 6; pixel data starts at header + 8 = +2 */
    u16 g_hdr = (u16)(foff + (g_font_map(ch) << 3) + 0xFFFA);
    u16 p_off = rw(fseg, (u16)(g_hdr + 4));
    u16 p_seg = rw(fseg, (u16)(g_hdr + 6));
    if (!p_seg && !p_off) return 15;
    u32 counts[256] = {0};
    for (int i = 0; i < 64; i++) {
        u8 v = rb(p_seg, (u16)(p_off + i));
        if (v) counts[v]++;
    }
    u8 best = 15;
    u32 best_cnt = 0;
    for (int i = 1; i < 256; i++) {
        if (counts[i] > best_cnt) {
            best_cnt = counts[i];
            best = (u8)i;
        }
    }
    return best;
}

/* Draw a 24x24 Traditional Chinese glyph at original pixel (x, y) into dst_bmp.
 * Occupies 6x8 original pixels = 24x32 sub-pixels on the 4x hr-pixel layer.
 */
void zh_draw_glyph(u32 cp, u32 dst_bmp, int x, int y, u8 fg_col) {
    const u8 *bmp = zh_find_glyph(cp);
    if (!bmp) return;

    u16 bseg = FPSEG(dst_bmp), boff = FPOFF(dst_bmp);
    u16 w8 = rw(bseg, boff);
    u16 h = rw(bseg, (u16)(boff + 2));
    u16 p_off = rw(bseg, (u16)(boff + 4));
    u16 p_seg = rw(bseg, (u16)(boff + 6));
    int w = (int)(w8 << 3);
    int stride = w;

    for (int py = 0; py < 8; py++) {
        int dy = y + py;
        if (dy < 0 || dy >= (int)h) continue;
        for (int px = 0; px < 6; px++) {
            int dx = x + px;
            if (dx < 0 || dx >= w) continue;
            u16 doff = (u16)(p_off + dy * stride + dx);
            if (!hr_on) {
                /* Fallback on non-HR mode: coarse 1x pixel sampling */
                int gy = py * 3;
                int gx = px * 4;
                int hit = 0;
                for (int r = 0; r < 3 && !hit; r++) {
                    const u8 *rowp = bmp + (gy + r) * 3;
                    for (int c = 0; c < 4; c++) {
                        int cx = gx + c;
                        if (rowp[cx >> 3] & (0x80 >> (cx & 7))) { hit = 1; break; }
                    }
                }
                if (hit) wb(p_seg, doff, fg_col);
                continue;
            }

            HrCell s;
            memset(&s, 0, sizeof s);
            for (int r = 0; r < 4; r++) {
                int sy = py * 4 + r - 3; /* center 24px height inside 32 sub-pixel height (rows 3..26) */
                if (sy < 0 || sy >= 24) continue;
                const u8 *rowp = bmp + sy * 3;
                for (int q = 0; q < 4; q++) {
                    int sx = px * 4 + q;
                    if (sx >= 24) continue;
                    if (rowp[sx >> 3] & (0x80 >> (sx & 7))) {
                        int idx = 4 * r + q;
                        s.px[idx] = fg_col;
                        s.mask |= (u16)(1u << idx);
                    }
                }
            }
            if (!s.mask) continue;

            u8 old = rb(p_seg, doff);
            u32 lin_d = lin(p_seg, doff);
            if (old == 0) {
                wb(p_seg, doff, fg_col);
                hr_compose(lin_d, &s, fg_col, 0);
            } else {
                hr_compose(lin_d, &s, old, old);
            }
        }
    }
}

/* ---- External Traditional Chinese text table loader ---- */
#define ZH_POOL_SIZE 65000
static u8 zh_pool[ZH_POOL_SIZE];
static u16 zh_pool_used = 0;
static u32 zh_pool_fp = 0;

u32 zh_register_str(const char *s) {
    if (!zh_pool_fp) zh_pool_fp = host_handle(zh_pool, sizeof zh_pool);
    size_t len = strlen(s) + 1;
    if (zh_pool_used + len > sizeof zh_pool) return 0;
    u32 fp = MK32(FPSEG(zh_pool_fp), (u16)(FPOFF(zh_pool_fp) + zh_pool_used));
    memcpy(zh_pool + zh_pool_used, s, len);
    zh_pool_used += (u16)len;
    return fp;
}

static FILE *open_zh_file(const char *name) {
    const char *dirs[] = { ".", "run", "runtime", "../runtime", NULL };
    char path[512];
    for (int i = 0; dirs[i]; i++) {
        snprintf(path, sizeof path, "%s/%s", dirs[i], name);
        FILE *f = fopen(path, "rb");
        if (f) return f;
    }
    return NULL;
}

void zh_load_texts(void) {
    if (!g_lang_zh) return;
    FILE *f = open_zh_file("zh_texts.txt");
    if (!f) {
        fprintf(stderr, "[zh] zh_texts.txt not found; using English texts\n");
        return;
    }
    char line[2048];
    int count = 0;
    while (fgets(line, sizeof line, f)) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) line[--len] = 0;
        if (!line[0] || line[0] == '#') continue;
        char *tab = strchr(line, '\t');
        if (!tab) continue;
        *tab = 0;
        int id = atoi(line);
        if (id < 1 || id >= 430) continue;
        const char *txt = tab + 1;
        u32 fp = zh_register_str(txt);
        if (fp) {
            g_text(id) = fp;
            count++;
        }
    }
    fclose(f);
    fprintf(stderr, "[zh] loaded %d Traditional Chinese UI texts\n", count);

    FILE *db = open_zh_file("zh_db.txt");
    if (db) {
        extern void zh_load_db_file(FILE *f);
        zh_load_db_file(db);
        fclose(db);
    }
}

/* ---- External Traditional Chinese database translation table ---- */
#define ZH_DB_FILMS_MAX   256
#define ZH_DB_SERIES_MAX  64
#define ZH_DB_SCRIPTS_MAX 64
#define ZH_DB_ADS_MAX     64
#define ZH_DB_NODES_MAX   416
#define ZH_DB_TOPICS_MAX  64

static char *zh_films[ZH_DB_FILMS_MAX][2];
static char *zh_series[ZH_DB_SERIES_MAX][22];
static char *zh_scripts[ZH_DB_SCRIPTS_MAX][16];
static char *zh_ads[ZH_DB_ADS_MAX][2];
static char *zh_news_nodes[ZH_DB_NODES_MAX];
static char *zh_news_topics[ZH_DB_TOPICS_MAX][10];

#define ZH_DB_POOL_SIZE 65000
static u8 zh_db_pool[ZH_DB_POOL_SIZE];
static u16 zh_db_pool_used = 0;
static u32 zh_db_pool_fp = 0;

u32 zh_register_db_str(const char *s) {
    if (!s) return 0;
    if (!zh_db_pool_fp) zh_db_pool_fp = host_handle(zh_db_pool, sizeof zh_db_pool);
    size_t len = strlen(s) + 1;
    if (zh_db_pool_used + len > sizeof zh_db_pool) return 0;
    u32 fp = MK32(FPSEG(zh_db_pool_fp), (u16)(FPOFF(zh_db_pool_fp) + zh_db_pool_used));
    memcpy(zh_db_pool + zh_db_pool_used, s, len);
    zh_db_pool_used += (u16)len;
    return fp;
}

static char *zh_strdup(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = (char *)malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

void zh_load_db_file(FILE *f) {
    char line[4096];
    int count = 0;
    while (fgets(line, sizeof line, f)) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) line[--len] = 0;
        if (!line[0] || line[0] == '#') continue;
        char *t1 = strchr(line, '\t');
        if (!t1) continue;
        *t1 = 0;
        char *t2 = strchr(t1 + 1, '\t');
        if (!t2) continue;
        *t2 = 0;
        char *t3 = strchr(t2 + 1, '\t');
        if (!t3) continue;
        *t3 = 0;
        char kind = line[0];
        int id = atoi(t1 + 1);
        int idx = atoi(t2 + 1);
        const char *txt = t3 + 1;
        if (!txt[0]) continue;
        if (kind == 'F' && id >= 1 && id < ZH_DB_FILMS_MAX && idx >= 0 && idx < 2) {
            zh_films[id][idx] = zh_strdup(txt);
            count++;
        } else if (kind == 'S' && id >= 1 && id < ZH_DB_SERIES_MAX && idx >= 0 && idx < 22) {
            zh_series[id][idx] = zh_strdup(txt);
            count++;
        } else if (kind == 'P' && id >= 1 && id < ZH_DB_SCRIPTS_MAX && idx >= 0 && idx < 16) {
            zh_scripts[id][idx] = zh_strdup(txt);
            count++;
        } else if (kind == 'A' && id >= 1 && id < ZH_DB_ADS_MAX && idx >= 0 && idx < 2) {
            zh_ads[id][idx] = zh_strdup(txt);
            count++;
        } else if (kind == 'N' && id >= 1 && id < ZH_DB_NODES_MAX) {
            zh_news_nodes[id] = zh_strdup(txt);
            count++;
        } else if (kind == 'T' && id >= 1 && id < ZH_DB_TOPICS_MAX && idx >= 0 && idx < 10) {
            zh_news_topics[id][idx] = zh_strdup(txt);
            count++;
        }
    }
    fprintf(stderr, "[zh] loaded %d Traditional Chinese database texts\n", count);
}

const char *zh_db_film(u16 id, int idx) {
    return (id < ZH_DB_FILMS_MAX && idx >= 0 && idx < 2) ? zh_films[id][idx] : NULL;
}
const char *zh_db_series(u16 id, int idx) {
    return (id < ZH_DB_SERIES_MAX && idx >= 0 && idx < 22) ? zh_series[id][idx] : NULL;
}
const char *zh_db_script(u16 id, int idx) {
    return (id < ZH_DB_SCRIPTS_MAX && idx >= 0 && idx < 16) ? zh_scripts[id][idx] : NULL;
}
const char *zh_db_ad(u16 id, int idx) {
    return (id < ZH_DB_ADS_MAX && idx >= 0 && idx < 2) ? zh_ads[id][idx] : NULL;
}
const char *zh_db_news_node(u16 id) {
    return (id < ZH_DB_NODES_MAX) ? zh_news_nodes[id] : NULL;
}
const char *zh_db_news_topic(u16 id, int idx) {
    return (id < ZH_DB_TOPICS_MAX && idx >= 0 && idx < 10) ? zh_news_topics[id][idx] : NULL;
}
