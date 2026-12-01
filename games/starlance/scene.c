/* STAR LANCE —— 規則與畫面。純 C，只用 lib/。 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "scene.h"
#include "buttons.h"

#define SPD       1.5f          /* 捲動速度（像素/幀） */
#define PSPD      2.8f
#define KEY       0xF81Fu       /* 圖素透明色（洋紅） */
#define PLAY_TOP  HUD_H
#define PLAY_BOT  RD_GFX_H

enum { E_WAVE, E_DART, E_ROCK, E_TURRET, E_TURRET_C, E_BOSS };
enum { I_POW, I_BOMB };

#define C_HUD    RD_RGB565(14, 14, 30)
#define C_TEXT   RD_RGB565(220, 226, 240)
#define C_DIM    RD_RGB565(120, 130, 170)
#define C_YEL    RD_RGB565(255, 220, 40)
#define C_ORG    RD_RGB565(255, 140, 20)
#define C_RED    RD_RGB565(230, 50, 40)
#define C_CYAN   RD_RGB565(90, 230, 255)
#define C_PINK   RD_RGB565(255, 90, 200)

/* ---------------- 圖素：ASCII → RGB565 ---------------- */

typedef struct { char ch; uint16_t c; } pal;

static const pal PAL[] = {
    {'G', RD_RGB565(200, 210, 224)}, {'d', RD_RGB565(110, 118, 140)},
    {'w', RD_RGB565(255, 255, 255)}, {'c', RD_RGB565(80, 200, 255)},
    {'o', RD_RGB565(255, 150, 30)},  {'y', RD_RGB565(255, 230, 80)},
    {'r', RD_RGB565(150, 30, 40)},   {'R', RD_RGB565(230, 60, 60)},
    {'k', RD_RGB565(60, 60, 80)},    {'p', RD_RGB565(110, 40, 160)},
    {'P', RD_RGB565(180, 90, 240)},  {'a', RD_RGB565(90, 70, 60)},
    {'A', RD_RGB565(150, 120, 96)},  {'m', RD_RGB565(40, 110, 70)},
    {'M', RD_RGB565(80, 180, 110)},  {'g', RD_RGB565(120, 255, 140)},
};

static uint16_t pcol(char ch)
{
    for (unsigned i = 0; i < sizeof PAL / sizeof PAL[0]; i++)
        if (PAL[i].ch == ch) return PAL[i].c;
    return KEY;
}

static void build(uint16_t *dst, const char *const *art, int w, int h, int flip_v)
{
    for (int y = 0; y < h; y++) {
        const char *row = art[flip_v ? h - 1 - y : y];
        int len = (int)strlen(row);
        for (int x = 0; x < w; x++)
            dst[y * w + x] = x < len ? pcol(row[x]) : KEY;
    }
}

#define SHIP_W 20
#define SHIP_H 11
static const char *const ART_SHIP[SHIP_H] = {
    "....dd..............",
    "....dGd.............",
    "....dGGd............",
    "..ddGGGGddd.........",
    "yoddGGGGGGGGGGd.....",
    "yoGGGGGcccGGGGGGGGw.",
    "yoddGGGGGGGGGGd.....",
    "..ddGGGGddd.........",
    "....dGGd............",
    "....dGd.............",
    "....dd..............",
};

#define SAUC_W 14
#define SAUC_H 8
static const char *const ART_SAUC[SAUC_H] = {
    ".....cccc.....",
    "....cwccc.....",
    "..rrRRRRRRrr..",
    ".rRRwwRRwwRRr.",
    "rRRRRRRRRRRRRr",
    ".kkkkkkkkkkkk.",
    "..y..y..y..y..",
    "..............",
};

#define DART_W 16
#define DART_H 7
static const char *const ART_DART[DART_H] = {
    "..........pp....",
    "......ppppPPoo..",
    "..ppppPPPPPPpp..",
    "wPPPPcPPPPPPPPpy",
    "..ppppPPPPPPpp..",
    "......ppppPPoo..",
    "..........pp....",
};

#define ROCK_W 16
#define ROCK_H 12
static const char *const ART_ROCK[ROCK_H] = {
    ".....aaaaa......",
    "...aaAAAAAaa....",
    "..aAAAAaAAAAa...",
    ".aAAaAAAAAAAAa..",
    ".aAAAAAAAaAAAa..",
    "aAAAAAAAAAAAAAa.",
    "aAAAaAAAAAAAAAa.",
    "aAAAAAAAAAaAAAa.",
    ".aAAAAAAAAAAAa..",
    ".aAAAAaAAAAAa...",
    "..aaAAAAAAaa....",
    "....aaaaaa......",
};

#define TUR_W 12
#define TUR_H 7
static const char *const ART_TUR[TUR_H] = {
    ".....kk.....",
    ".....kk.....",
    "...mmmmmm...",
    "..mMMgMMMm..",
    ".mMMMMMMMMm.",
    "mMMMMMMMMMMm",
    "kkkkkkkkkkkk",
};

static uint16_t SPR_SHIP[SHIP_W * SHIP_H], SPR_SAUC[SAUC_W * SAUC_H],
                SPR_DART[DART_W * DART_H], SPR_ROCK[ROCK_W * ROCK_H],
                SPR_TUR[TUR_W * TUR_H], SPR_TURC[TUR_W * TUR_H];
static int sprites_built;

static void build_sprites(void)
{
    if (sprites_built) return;
    build(SPR_SHIP, ART_SHIP, SHIP_W, SHIP_H, 0);
    build(SPR_SAUC, ART_SAUC, SAUC_W, SAUC_H, 0);
    build(SPR_DART, ART_DART, DART_W, DART_H, 0);
    build(SPR_ROCK, ART_ROCK, ROCK_W, ROCK_H, 0);
    build(SPR_TUR,  ART_TUR,  TUR_W,  TUR_H,  0);
    build(SPR_TURC, ART_TUR,  TUR_W,  TUR_H,  1);
    sprites_built = 1;
}

/* ---------------- 小工具 ---------------- */

static int rndi(scene *s, int n)
{
    s->rng ^= s->rng << 13; s->rng ^= s->rng >> 17; s->rng ^= s->rng << 5;
    return n > 0 ? (int)(s->rng % (uint32_t)n) : 0;
}

static float clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ---------------- 地形 ---------------- */

/* 每關的天花板／地面最大高度 */
static void stage_amp(int stage, int *top, int *bot)
{
    switch ((stage - 1) % 3) {
    case 0:  *top = 0;  *bot = 34; break;      /* 小行星帶：只有地面 */
    case 1:  *top = 36; *bot = 40; break;      /* 洞窟 */
    default: *top = 50; *bot = 50; break;      /* 要塞 */
    }
    if (stage > 3) { *top += 6; *bot += 6; }
}

static int terrain_h(const scene *s, int wx, int which)
{
    int at, ab;
    stage_amp(s->stage, &at, &ab);
    int amp = which ? ab : at;
    if (amp == 0) return 0;
    float rel = (float)wx - s->x0;
    float end = STAGE_LEN * SPD;
    float ramp = clampf((rel - 300.0f) / 400.0f, 0, 1) * clampf((end + 80.0f - rel) / 300.0f, 0, 1);
    if (s->boss_on) ramp = rel > end ? 0 : ramp;
    if (ramp <= 0) return 0;
    int seg = wx >> 3;
    float ph = (float)s->stage * 1.7f + (which ? 3.1f : 0.0f);
    float n = 0.5f + 0.5f * (0.6f * sinf(seg * 0.11f + ph) + 0.4f * sinf(seg * 0.27f + ph * 2));
    int h = (int)(6 + (amp - 6) * n * ramp);
    if (ramp < 0.05f) h = 0;
    return h & ~1;
}

int terrain_top(const scene *s, int wx) { return terrain_h(s, wx, 0); }
int terrain_bot(const scene *s, int wx) { return terrain_h(s, wx, 1); }

static int hits_terrain(const scene *s, float x, float y)
{
    int wx = (int)(s->scroll + x);
    return y < PLAY_TOP + terrain_top(s, wx) || y >= PLAY_BOT - terrain_bot(s, wx);
}

/* ---------------- 物件 ---------------- */

static enemy *spawn(scene *s, int type, float x, float y)
{
    for (int i = 0; i < MAX_EN; i++) {
        enemy *e = &s->en[i];
        if (e->on) continue;
        memset(e, 0, sizeof *e);
        e->on = 1; e->type = (uint8_t)type; e->x = x; e->y = e->by = y;
        static const int16_t HP[] = { 1, 3, 6, 4, 4, 1 };
        e->hp = HP[type] + (type != E_BOSS && s->stage > 3 ? 1 : 0);
        return e;
    }
    return NULL;
}

static void eshot(scene *s, float x, float y, float vx, float vy)
{
    for (int i = 0; i < MAX_EB; i++) {
        bullet *b = &s->eb[i];
        if (b->on) continue;
        b->on = 1; b->x = x; b->y = y; b->vx = vx; b->vy = vy;
        return;
    }
}

static float shot_speed(const scene *s) { return 2.0f + 0.3f * (float)(s->stage > 6 ? 6 : s->stage); }

static void aimed(scene *s, float x, float y, float spd, float spread)
{
    float dx = s->px - x, dy = s->py - y;
    float a = atan2f(dy, dx) + spread;
    eshot(s, x, y, cosf(a) * spd, sinf(a) * spd);
}

static void boom(scene *s, int x, int y, int size)
{
    for (int i = 0; i < MAX_FX; i++) {
        effect *f = &s->fx[i];
        if (f->on) continue;
        f->on = 1; f->x = (int16_t)x; f->y = (int16_t)y; f->t = 0; f->size = (int16_t)size;
        return;
    }
}

static void add_item(scene *s, float x, float y, int kind)
{
    for (int i = 0; i < MAX_IT; i++) {
        item *it = &s->it[i];
        if (it->on) continue;
        it->on = 1; it->x = x; it->y = y; it->t = 0; it->kind = (uint8_t)kind;
        return;
    }
}

static void pshot(scene *s, float x, float y, float vx, float vy, int kind)
{
    for (int i = 0; i < MAX_PB; i++) {
        bullet *b = &s->pb[i];
        if (b->on) continue;
        b->on = 1; b->x = x; b->y = y; b->vx = vx; b->vy = vy; b->kind = (uint8_t)kind;
        return;
    }
}

/* 半寬、半高 */
static void ehalf(const enemy *e, float *hw, float *hh)
{
    switch (e->type) {
    case E_WAVE:   *hw = 6; *hh = 3; break;
    case E_DART:   *hw = 7; *hh = 3; break;
    case E_ROCK:   *hw = 7; *hh = 5; break;
    case E_BOSS:   *hw = 22; *hh = 18; break;
    default:       *hw = 6; *hh = 3; break;
    }
}

/* ---------------- 狀態切換 ---------------- */

static void reset_field(scene *s)
{
    memset(s->pb, 0, sizeof s->pb);
    memset(s->eb, 0, sizeof s->eb);
    memset(s->en, 0, sizeof s->en);
    memset(s->it, 0, sizeof s->it);
    s->wave_n = 0; s->spawn_t = 90; s->boss_on = 0; s->t = 0;
    s->x0 = s->scroll;
}

static void place_player(scene *s)
{
    s->px = 60; s->py = 128;
    for (int i = 0; i < HIST; i++) { s->hx[i] = (int16_t)s->px; s->hy[i] = (int16_t)s->py; }
    s->hi = 0;
}

static void start_game(scene *s)
{
    s->state = ST_PLAY; s->stage = 1; s->score = 0;
    s->lives = 3; s->bombs = 2; s->power = 0; s->invuln = 90; s->dead_t = 0;
    reset_field(s);
    place_player(s);
}

void scene_init(scene *s)
{
    uint32_t hs = s->hiscore;
    memset(s, 0, sizeof *s);
    build_sprites();
    s->hiscore = hs ? hs : 20000;
    s->rng = 0x2545F491u;
    s->state = ST_TITLE; s->stage = 1;
    for (int i = 0; i < MAX_STAR; i++) {
        s->st[i].x = (int16_t)rndi(s, RD_GFX_W);
        s->st[i].y = (int16_t)(PLAY_TOP + rndi(s, PLAY_BOT - PLAY_TOP));
        s->st[i].layer = (uint8_t)(i % 3);
    }
}

void scene_debug(scene *s, int stage, int boss)
{
    start_game(s);
    s->stage = stage < 1 ? 1 : stage;
    reset_field(s);
    if (boss) s->t = STAGE_LEN;
}

/* ---------------- 更新 ---------------- */

static void kill_player(scene *s)
{
    if (s->invuln || s->dead_t) return;
    boom(s, (int)s->px, (int)s->py, 18);
    boom(s, (int)s->px - 8, (int)s->py + 4, 10);
    s->dead_t = 50;
    s->sfx |= SFX_DIE;
    if (s->power > 0) {                 /* 掉一級，掉出一顆 P 讓人撿回來 */
        s->power--;
        add_item(s, s->px + 30, s->py, I_POW);
    }
}

static void score_add(scene *s, uint32_t n)
{
    uint32_t before = s->score / 50000;
    s->score += n;
    if (s->score / 50000 > before && s->lives < 9) { s->lives++; s->sfx |= SFX_ITEM; }
    if (s->score > s->hiscore) s->hiscore = s->score;
}

static void enemy_die(scene *s, enemy *e)
{
    static const uint16_t PTS[] = { 100, 300, 200, 250, 250, 0 };
    e->on = 0;
    score_add(s, PTS[e->type]);
    boom(s, (int)e->x, (int)e->y, e->type == E_ROCK ? 14 : 10);
    s->sfx |= SFX_BOOM;
    if (e->drop) add_item(s, e->x, e->y, (e->drop == 2) ? I_BOMB : I_POW);
}

static void boss_die(scene *s, enemy *e)
{
    e->on = 0;
    s->bx = e->x; s->by = e->y;
    score_add(s, 5000u * (uint32_t)s->stage);
    memset(s->eb, 0, sizeof s->eb);
    for (int i = 0; i < MAX_EN; i++) if (s->en[i].on) enemy_die(s, &s->en[i]);
    s->state = ST_CLEAR; s->timer = 0;
    s->sfx |= SFX_BIG;
}

static void director(scene *s)
{
    if (s->boss_on) return;

    if (s->t == STAGE_LEN) {                        /* 魔王出場 */
        enemy *e = spawn(s, E_BOSS, 380, 128);
        if (e) e->hp = (int16_t)(160 + 60 * s->stage);
        s->boss_on = 1;
        s->sfx |= SFX_ALARM;
        return;
    }
    if (s->t > STAGE_LEN - 120) return;             /* 魔王前清場 */

    /* 編隊陸續進場 */
    if (s->wave_n > 0 && --s->wave_t <= 0) {
        enemy *e = spawn(s, E_WAVE, 336, (float)s->wave_y);
        if (e) {
            e->vx = s->wave_kind ? 2.6f : 2.0f;
            e->t = (int16_t)(s->wave_kind * 1000);  /* t >= 1000 表示俯衝型 */
            e->drop = (s->wave_n == 1) ? 1 : 0;
        }
        s->wave_n--; s->wave_t = 9;
    }

    if (--s->spawn_t > 0) return;
    int busy = 70 - s->stage * 6;
    s->spawn_t = busy < 32 ? 32 : busy;

    int bot = terrain_bot(s, (int)s->scroll + 330);
    int top = terrain_top(s, (int)s->scroll + 330);
    int lo = PLAY_TOP + top + 20, hi = PLAY_BOT - bot - 20;
    int r = rndi(s, 10);

    if (r < 4 && s->wave_n == 0) {
        s->wave_n = 5; s->wave_t = 0;
        s->wave_kind = rndi(s, 2);
        int m = 34;
        s->wave_y = lo + m + rndi(s, (hi - lo - 2 * m) > 1 ? hi - lo - 2 * m : 1);
    } else if (r < 6) {
        int n = 1 + (s->stage > 1) + rndi(s, 2);
        for (int i = 0; i < n; i++) {
            enemy *e = spawn(s, E_DART, 340 + i * 24, (float)(lo + rndi(s, hi - lo)));
            if (e) e->vx = 4.0f;
        }
    } else if (r < 8 && (bot >= 10 || top >= 10)) {
        int ceil = top >= 10 && (bot < 10 || rndi(s, 2));
        int wx = (int)s->scroll + 330;
        float y = ceil ? (float)(PLAY_TOP + terrain_top(s, wx) + TUR_H / 2)
                       : (float)(PLAY_BOT - terrain_bot(s, wx) - TUR_H / 2 - 1);
        enemy *e = spawn(s, ceil ? E_TURRET_C : E_TURRET, 330, y);
        if (e) { e->t = (int16_t)rndi(s, 40); e->drop = rndi(s, 4) == 0 ? 2 : 0; }
    } else {
        int n = 1 + rndi(s, 2);
        for (int i = 0; i < n; i++) {
            enemy *e = spawn(s, E_ROCK, 340 + i * 40, (float)(lo + rndi(s, hi - lo)));
            if (e) { e->vx = 1.0f + rndi(s, 10) * 0.08f; e->vy = (rndi(s, 21) - 10) * 0.05f; }
        }
    }
}

static void enemy_update(scene *s, enemy *e)
{
    e->t++;
    switch (e->type) {
    case E_WAVE:
        e->x -= e->vx;
        if (e->t < 1000) {
            e->y = e->by + sinf(e->t * 0.07f) * 30.0f;
        } else if (e->x < 220) {                    /* 俯衝：轉向玩家 */
            e->y += clampf(s->py - e->y, -1.8f, 1.8f);
        }
        if ((e->t % 1000) == 60 && s->stage > 1 && rndi(s, 3) == 0) aimed(s, e->x, e->y, shot_speed(s), 0);
        break;
    case E_DART:
        if (e->t < 40) {                            /* 衝進來、減速 */
            e->x -= e->vx; e->vx *= 0.93f;
            e->y += clampf(s->py - e->y, -0.8f, 0.8f);
        } else if (e->t == 40) {
            aimed(s, e->x, e->y, shot_speed(s) + 0.5f, 0);
            if (s->stage > 2) { aimed(s, e->x, e->y, shot_speed(s), 0.25f); aimed(s, e->x, e->y, shot_speed(s), -0.25f); }
        } else if (e->t > 55) {
            e->vx += 0.25f; if (e->vx > 6) e->vx = 6;
            e->x -= e->vx;
        }
        break;
    case E_ROCK:
        e->x -= e->vx; e->y += e->vy;
        if (e->y < PLAY_TOP + 8 || e->y > PLAY_BOT - 8) e->vy = -e->vy;
        break;
    case E_TURRET:
    case E_TURRET_C: {
        e->x -= SPD;
        int period = 80 - s->stage * 6; if (period < 36) period = 36;
        if (e->t % period == 0 && e->x < 310 && e->x > s->px + 20)
            aimed(s, e->x, e->y + (e->type == E_TURRET ? -4 : 4), shot_speed(s), 0);
        break;
    }
    case E_BOSS: {
        float hp_full = 160.0f + 60.0f * s->stage;
        if (e->x > 260) e->x -= 1.0f;
        else e->y = 128 + sinf(e->t * 0.025f) * 62.0f;
        int fan = 70 - s->stage * 5; if (fan < 34) fan = 34;
        if (e->x <= 262) {
            if (e->t % fan == 0) {
                int n = 5 + (s->stage > 2) * 2;
                for (int i = 0; i < n; i++) {
                    float a = 3.14159f + (i - (n - 1) / 2.0f) * 0.22f;
                    eshot(s, e->x - 20, e->y, cosf(a) * shot_speed(s), sinf(a) * shot_speed(s));
                }
            }
            if (e->t % 23 == 0) {
                aimed(s, e->x - 6, e->y - 16, shot_speed(s) + 0.6f, 0);
                aimed(s, e->x - 6, e->y + 16, shot_speed(s) + 0.6f, 0);
            }
            if (e->hp < hp_full / 2 && e->t % 110 == 0) {
                enemy *d = spawn(s, E_DART, 330, PLAY_TOP + 30);
                if (d) d->vx = 4;
                d = spawn(s, E_DART, 330, PLAY_BOT - 30);
                if (d) d->vx = 4;
            }
        }
        s->bx = e->x; s->by = e->y;
        break;
    }
    }
    if (e->flash) e->flash--;
    if (e->x < -30 || e->x > 420) e->on = 0;
}

static void fire(scene *s)
{
    float x = s->px + 10, y = s->py;
    pshot(s, x, y, 9, 0, 0);
    if (s->power >= 1) { pshot(s, x - 4, y - 5, 9, 0, 0); pshot(s, x - 4, y + 5, 9, 0, 0); }
    if (s->power >= 2) { pshot(s, x - 6, y - 3, 7, -2.6f, 1); pshot(s, x - 6, y + 3, 7, 2.6f, 1); }
    if (s->power >= 3) {
        for (int k = 1; k <= 2; k++) {
            int j = (s->hi - k * 10 + HIST * 4) % HIST;
            pshot(s, s->hx[j] + 4, s->hy[j], 9, 0, 2);
        }
    }
    s->sfx |= SFX_SHOT;
}

static void play_update(scene *s, uint8_t held, uint8_t fired)
{
    s->t++;
    s->scroll += SPD;

    /* ---- 玩家 ---- */
    if (s->dead_t) {
        if (--s->dead_t == 0) {
            if (s->lives <= 1) {
                s->lives = 0; s->state = ST_OVER; s->timer = 0; s->sfx |= SFX_OVER;
                return;
            }
            s->lives--;
            place_player(s);
            s->invuln = 100;
            memset(s->eb, 0, sizeof s->eb);
        }
    } else {
        float ox = s->px, oy = s->py;
        if (held & RD_BTN_LEFT)  s->px -= PSPD;
        if (held & RD_BTN_RIGHT) s->px += PSPD;
        if (held & RD_BTN_UP)    s->py -= PSPD;
        if (held & RD_BTN_DOWN)  s->py += PSPD;
        s->px = clampf(s->px, 12, RD_GFX_W - 24);
        s->py = clampf(s->py, PLAY_TOP + 6, PLAY_BOT - 6);
        if (s->px != ox || s->py != oy) {           /* 僚機只在移動時跟上 */
            s->hi = (s->hi + 1) % HIST;
            s->hx[s->hi] = (int16_t)s->px; s->hy[s->hi] = (int16_t)s->py;
        }
        if (s->invuln) s->invuln--;
        if (s->cool) s->cool--;
        if ((held & RD_BTN_A) && s->cool == 0) { fire(s); s->cool = 5; }
        if ((fired & RD_BTN_B) && s->bombs > 0) {
            s->bombs--; s->bomb_fx = 14; s->sfx |= SFX_BOMB;
            memset(s->eb, 0, sizeof s->eb);
            for (int i = 0; i < MAX_EN; i++) {
                enemy *e = &s->en[i];
                if (!e->on || e->x > RD_GFX_W + 10) continue;
                e->hp -= e->type == E_BOSS ? 30 : 20;
                if (e->hp <= 0) { if (e->type == E_BOSS) boss_die(s, e); else enemy_die(s, e); }
                if (s->state != ST_PLAY) return;
            }
        }
        if (hits_terrain(s, s->px + 6, s->py) || hits_terrain(s, s->px - 6, s->py - 3) ||
            hits_terrain(s, s->px - 6, s->py + 3))
            { s->invuln = 0; kill_player(s); }
    }
    if (s->bomb_fx) s->bomb_fx--;

    director(s);

    /* ---- 玩家子彈 ---- */
    for (int i = 0; i < MAX_PB; i++) {
        bullet *b = &s->pb[i];
        if (!b->on) continue;
        b->x += b->vx; b->y += b->vy;
        if (b->x > RD_GFX_W + 8 || b->y < PLAY_TOP || b->y > PLAY_BOT || hits_terrain(s, b->x, b->y)) { b->on = 0; continue; }
        for (int j = 0; j < MAX_EN; j++) {
            enemy *e = &s->en[j];
            if (!e->on) continue;
            float hw, hh; ehalf(e, &hw, &hh);
            if (fabsf(b->x - e->x) > hw + 4 || fabsf(b->y - e->y) > hh + 1) continue;
            b->on = 0;
            e->hp--; e->flash = 2;
            s->sfx |= SFX_HIT;
            if (e->hp <= 0) {
                if (e->type == E_BOSS) { boss_die(s, e); return; }
                enemy_die(s, e);
            }
            break;
        }
    }

    /* ---- 敵人 ---- */
    for (int i = 0; i < MAX_EN; i++) {
        enemy *e = &s->en[i];
        if (!e->on) continue;
        enemy_update(s, e);
        if (!e->on || s->dead_t || s->invuln) continue;
        float hw, hh; ehalf(e, &hw, &hh);
        if (fabsf(s->px - e->x) < hw + 6 && fabsf(s->py - e->y) < hh + 3) {
            kill_player(s);
            if (e->type != E_BOSS) enemy_die(s, e);
        }
    }

    /* ---- 敵彈 ---- */
    for (int i = 0; i < MAX_EB; i++) {
        bullet *b = &s->eb[i];
        if (!b->on) continue;
        b->x += b->vx; b->y += b->vy;
        if (b->x < -4 || b->x > RD_GFX_W + 4 || b->y < PLAY_TOP || b->y > PLAY_BOT) { b->on = 0; continue; }
        if (!s->dead_t && !s->invuln && fabsf(b->x - s->px) < 5 && fabsf(b->y - s->py) < 3) {
            b->on = 0; kill_player(s);
        }
    }

    /* ---- 道具 ---- */
    for (int i = 0; i < MAX_IT; i++) {
        item *it = &s->it[i];
        if (!it->on) continue;
        it->t++;
        it->x -= 0.8f;
        it->y += sinf(it->t * 0.1f) * 0.6f;
        if (it->x < -10) { it->on = 0; continue; }
        if (!s->dead_t && fabsf(it->x - s->px) < 13 && fabsf(it->y - s->py) < 10) {
            it->on = 0; s->sfx |= SFX_ITEM;
            if (it->kind == I_BOMB) { if (s->bombs < 5) s->bombs++; else score_add(s, 1000); }
            else if (s->power < 3) s->power++;
            else score_add(s, 1000);
        }
    }
}

void scene_update(scene *s, uint8_t held, uint8_t fired)
{
    s->sfx = 0;

    /* 星空一直在動 */
    for (int i = 0; i < MAX_STAR; i++) {
        star *st = &s->st[i];
        st->x = (int16_t)(st->x - 1 - st->layer);
        if (st->x < 0) { st->x += RD_GFX_W; st->y = (int16_t)(PLAY_TOP + rndi(s, PLAY_BOT - PLAY_TOP)); }
    }
    for (int i = 0; i < MAX_FX; i++) {
        effect *f = &s->fx[i];
        if (!f->on) continue;
        if (s->state == ST_PLAY) f->x = (int16_t)(f->x - 1);
        if (++f->t > 16) f->on = 0;
    }

    switch (s->state) {
    case ST_TITLE:
        s->timer++;
        if (fired & (RD_BTN_START | RD_BTN_A)) start_game(s);
        break;
    case ST_PLAY:
        play_update(s, held, fired);
        break;
    case ST_CLEAR:
        s->timer++;
        s->scroll += SPD;
        if (s->timer < 70 && s->timer % 5 == 0) {
            boom(s, (int)s->bx - 24 + rndi(s, 48), (int)s->by - 20 + rndi(s, 40), 10 + rndi(s, 10));
            s->sfx |= SFX_BOOM;
        }
        if (s->timer == 80) s->sfx |= SFX_CLEAR;
        if (!s->dead_t) {                           /* 讓玩家還能動 */
            if (held & RD_BTN_LEFT)  s->px -= PSPD;
            if (held & RD_BTN_RIGHT) s->px += PSPD;
            if (held & RD_BTN_UP)    s->py -= PSPD;
            if (held & RD_BTN_DOWN)  s->py += PSPD;
            s->px = clampf(s->px, 12, RD_GFX_W - 24);
            s->py = clampf(s->py, PLAY_TOP + 6, PLAY_BOT - 6);
        }
        if (s->timer > 200) {
            s->stage++;
            s->state = ST_PLAY;
            reset_field(s);
            if (s->dead_t) { s->dead_t = 1; }
        }
        break;
    case ST_OVER:
        s->timer++;
        if (s->timer > 60 && (fired & (RD_BTN_START | RD_BTN_A))) {
            uint32_t hs = s->hiscore;
            scene_init(s); s->hiscore = hs;
        }
        break;
    }
}

/* ---------------- 畫面 ---------------- */

static const uint16_t BG[3]   = { RD_RGB565(4, 4, 16), RD_RGB565(10, 4, 18), RD_RGB565(2, 10, 16) };
static const uint16_t ROCK[3] = { RD_RGB565(110, 80, 60), RD_RGB565(60, 110, 100), RD_RGB565(96, 70, 130) };
static const uint16_t ROCKL[3]= { RD_RGB565(180, 140, 100), RD_RGB565(110, 190, 170), RD_RGB565(170, 130, 220) };
static const uint16_t ROCKD[3]= { RD_RGB565(70, 50, 40), RD_RGB565(36, 70, 64), RD_RGB565(60, 44, 84) };

static void draw_terrain(const rd_strip *st, const scene *s)
{
    int k = (s->stage - 1) % 3;
    int sc = (int)s->scroll;
    int off = sc & 7;
    for (int c = 0; c <= RD_GFX_W / 8 + 1; c++) {
        int x = c * 8 - off;
        int wx = (sc & ~7) + c * 8;
        int t = terrain_top(s, wx), b = terrain_bot(s, wx);
        if (t > 0) {
            rd_rect(st, x, PLAY_TOP, 8, t, ROCK[k]);
            rd_rect(st, x, PLAY_TOP + t - 2, 8, 2, ROCKL[k]);
            if (((wx >> 3) * 7) % 5 == 0 && t > 10) rd_rect(st, x + 2, PLAY_TOP + t / 2, 3, 3, ROCKD[k]);
        }
        if (b > 0) {
            rd_rect(st, x, PLAY_BOT - b, 8, b, ROCK[k]);
            rd_rect(st, x, PLAY_BOT - b, 8, 2, ROCKL[k]);
            if (((wx >> 3) * 7) % 5 == 1 && b > 10) rd_rect(st, x + 3, PLAY_BOT - b / 2, 3, 3, ROCKD[k]);
        }
    }
}

static void draw_boss(const rd_strip *st, const scene *s, const enemy *e)
{
    int x = (int)e->x, y = (int)e->y;
    uint16_t hull = e->flash ? RD_RGB565(255, 255, 255) : RD_RGB565(90, 96, 120);
    uint16_t hullL = RD_RGB565(150, 156, 180), hullD = RD_RGB565(50, 52, 70);
    /* 上下炮塔臂 */
    rd_rect(st, x - 10, y - 26, 30, 8, hullD);
    rd_rect(st, x - 10, y + 18, 30, 8, hullD);
    rd_rect(st, x - 22, y - 24, 12, 4, RD_RGB565(200, 60, 60));
    rd_rect(st, x - 22, y + 20, 12, 4, RD_RGB565(200, 60, 60));
    /* 船身：往左收尖 */
    rd_rect(st, x - 8, y - 18, 32, 36, hull);
    rd_rect(st, x - 16, y - 12, 8, 24, hull);
    rd_rect(st, x - 22, y - 6, 6, 12, hull);
    rd_rect(st, x - 8, y - 18, 32, 2, hullL);
    rd_rect(st, x - 8, y + 16, 32, 2, hullD);
    for (int i = 0; i < 3; i++) rd_rect(st, x + 2 + i * 7, y - 14, 2, 28, hullD);
    /* 推進器 */
    uint16_t fl = (s->t & 2) ? C_YEL : C_ORG;
    rd_rect(st, x + 24, y - 12, 6, 6, fl);
    rd_rect(st, x + 24, y + 6, 6, 6, fl);
    /* 核心 */
    uint16_t core = (e->t & 8) ? RD_RGB565(255, 80, 60) : RD_RGB565(255, 200, 60);
    rd_rect(st, x - 14, y - 4, 10, 8, core);
    rd_rect(st, x - 12, y - 2, 4, 4, RD_WHITE);
    /* 血條 */
    float full = 160.0f + 60.0f * s->stage;
    int w = (int)(100 * e->hp / full);
    rd_rect(st, 110, PLAY_BOT - 6, 102, 4, RD_RGB565(60, 20, 20));
    rd_rect(st, 111, PLAY_BOT - 5, w < 0 ? 0 : w, 2, C_RED);
}

static void draw_ship(const rd_strip *st, int x, int y)
{
    rd_blit(st, x - SHIP_W / 2, y - SHIP_H / 2, SHIP_W, SHIP_H, SPR_SHIP, KEY);
}

static void draw_hud(const rd_strip *st, const scene *s)
{
    char buf[48];
    rd_rect(st, 0, 0, RD_GFX_W, HUD_H, C_HUD);
    rd_rect(st, 0, HUD_H - 1, RD_GFX_W, 1, RD_RGB565(50, 60, 110));
    snprintf(buf, sizeof buf, "%07lu", (unsigned long)s->score);
    rd_text(st, 4, 4, buf, C_TEXT, RD_NOKEY, 1);
    snprintf(buf, sizeof buf, "HI %07lu", (unsigned long)s->hiscore);
    rd_text(st, 70, 4, buf, C_DIM, RD_NOKEY, 1);
    /* 殘機 */
    rd_rect(st, 166, 6, 7, 4, RD_RGB565(200, 210, 224));
    rd_rect(st, 173, 7, 3, 2, C_CYAN);
    snprintf(buf, sizeof buf, "%d", s->lives);
    rd_text(st, 178, 4, buf, C_TEXT, RD_NOKEY, 1);
    /* 炸彈 */
    rd_rect(st, 194, 5, 6, 6, C_ORG);
    snprintf(buf, sizeof buf, "%d", s->bombs);
    rd_text(st, 202, 4, buf, C_TEXT, RD_NOKEY, 1);
    /* 火力 */
    for (int i = 0; i < 3; i++)
        rd_rect(st, 216 + i * 6, 5, 4, 6, i < s->power ? C_CYAN : RD_RGB565(40, 50, 80));
    snprintf(buf, sizeof buf, "STAGE %d", s->stage);
    rd_text(st, 254, 4, buf, C_YEL, RD_NOKEY, 1);
}

static void text_center(const rd_strip *st, int y, const char *str, uint16_t c, int scale)
{
    int w = (int)strlen(str) * 8 * scale;
    rd_text(st, (RD_GFX_W - w) / 2 + 2, y + 2, str, RD_BLACK, RD_NOKEY, scale);
    rd_text(st, (RD_GFX_W - w) / 2, y, str, c, RD_NOKEY, scale);
}

void scene_render(int y0, int h, uint16_t *buf, void *ctx)
{
    const scene *s = ctx;
    rd_strip st = { buf, y0, h };
    int k = (s->stage - 1) % 3;

    rd_fill(&st, s->bomb_fx > 8 ? RD_RGB565(200, 200, 255) : s->bomb_fx ? RD_RGB565(60, 50, 110) : BG[k]);

    /* 星空 */
    static const uint16_t SC[3] = { RD_RGB565(70, 70, 110), RD_RGB565(140, 140, 190), RD_RGB565(255, 255, 255) };
    for (int i = 0; i < MAX_STAR; i++) {
        const star *sr = &s->st[i];
        if (sr->y < y0 - 1 || sr->y >= y0 + h) continue;
        rd_rect(&st, sr->x, sr->y, sr->layer == 2 ? 2 : 1, 1, SC[sr->layer]);
    }

    if (s->state == ST_TITLE) {
        /* 標題：大字、示範戰機、提示 */
        int bob = (int)(sinf(s->timer * 0.08f) * 4);
        text_center(&st, 56, "STAR LANCE", C_CYAN, 3);
        text_center(&st, 92, "- SIDE SCROLLING SHOOTER -", C_DIM, 1);
        for (int i = 0; i < 3; i++) {
            rd_rect(&st, 40 - i * 10, 140 + bob - 1, 6 - i * 2, 3, i ? C_ORG : C_YEL);
        }
        draw_ship(&st, 60, 140 + bob);
        rd_rect(&st, 80, 139 + bob, 10, 2, C_CYAN);
        rd_rect(&st, 100, 139 + bob, 10, 2, C_CYAN);
        rd_blit(&st, 230, 132, SAUC_W, SAUC_H, SPR_SAUC, KEY);
        rd_blit(&st, 252, 146, SAUC_W, SAUC_H, SPR_SAUC, KEY);
        if ((s->timer / 16) & 1) text_center(&st, 180, "PRESS START", C_YEL, 2);
        text_center(&st, 208, "A:SHOT  B:BOMB  D-PAD:MOVE", C_TEXT, 1);
        char hb[32];
        snprintf(hb, sizeof hb, "HI-SCORE %07lu", (unsigned long)s->hiscore);
        text_center(&st, 224, hb, C_DIM, 1);
        rd_rect(&st, 0, 0, RD_GFX_W, HUD_H, C_HUD);
        return;
    }

    draw_terrain(&st, s);

    /* 道具 */
    for (int i = 0; i < MAX_IT; i++) {
        const item *it = &s->it[i];
        if (!it->on) continue;
        int x = (int)it->x - 6, y = (int)it->y - 6;
        uint16_t c = it->kind == I_BOMB ? C_ORG : RD_RGB565(40, 160, 255);
        rd_rect(&st, x, y, 12, 12, (it->t & 4) ? RD_WHITE : c);
        rd_rect(&st, x + 1, y + 1, 10, 10, c);
        rd_text(&st, x + 2, y + 2, it->kind == I_BOMB ? "B" : "P", RD_WHITE, RD_NOKEY, 1);
    }

    /* 敵人 */
    for (int i = 0; i < MAX_EN; i++) {
        const enemy *e = &s->en[i];
        if (!e->on) continue;
        int x = (int)e->x, y = (int)e->y;
        if (e->flash && e->type != E_BOSS) {
            rd_rect(&st, x - 6, y - 4, 12, 8, RD_WHITE);
            continue;
        }
        switch (e->type) {
        case E_WAVE:     rd_blit(&st, x - SAUC_W / 2, y - SAUC_H / 2, SAUC_W, SAUC_H, SPR_SAUC, KEY); break;
        case E_DART:     rd_blit(&st, x - DART_W / 2, y - DART_H / 2, DART_W, DART_H, SPR_DART, KEY); break;
        case E_ROCK:     rd_blit(&st, x - ROCK_W / 2, y - ROCK_H / 2, ROCK_W, ROCK_H, SPR_ROCK, KEY); break;
        case E_TURRET:   rd_blit(&st, x - TUR_W / 2, y - TUR_H / 2, TUR_W, TUR_H, SPR_TUR, KEY); break;
        case E_TURRET_C: rd_blit(&st, x - TUR_W / 2, y - TUR_H / 2, TUR_W, TUR_H, SPR_TURC, KEY); break;
        case E_BOSS:     draw_boss(&st, s, e); break;
        }
    }

    /* 玩家子彈 */
    for (int i = 0; i < MAX_PB; i++) {
        const bullet *b = &s->pb[i];
        if (!b->on) continue;
        if (b->kind == 1) rd_rect(&st, (int)b->x - 2, (int)b->y - 2, 4, 4, C_YEL);
        else {
            rd_rect(&st, (int)b->x - 5, (int)b->y - 1, 10, 2, b->kind == 2 ? RD_RGB565(140, 255, 140) : C_CYAN);
            rd_rect(&st, (int)b->x + 1, (int)b->y - 1, 4, 2, RD_WHITE);
        }
    }

    /* 玩家、僚機 */
    if (s->state != ST_OVER && !s->dead_t && !(s->invuln && (s->invuln & 4))) {
        int fl = (s->t & 2) ? 3 : 0;
        rd_rect(&st, (int)s->px - 13 - fl, (int)s->py - 1, 3 + fl, 3, (s->t & 2) ? C_YEL : C_ORG);
        draw_ship(&st, (int)s->px, (int)s->py);
    }
    if (s->power >= 3 && !s->dead_t && s->state != ST_OVER) {
        for (int kk = 1; kk <= 2; kk++) {
            int j = (s->hi - kk * 10 + HIST * 4) % HIST;
            int ox = s->hx[j] - 6, oy = s->hy[j];
            uint16_t c = (s->t & 4) ? RD_RGB565(255, 120, 40) : RD_RGB565(255, 200, 60);
            rd_rect(&st, ox - 3, oy - 2, 6, 4, c);
            rd_rect(&st, ox - 2, oy - 3, 4, 6, c);
            rd_rect(&st, ox - 1, oy - 1, 2, 2, RD_WHITE);
        }
    }

    /* 敵彈 */
    for (int i = 0; i < MAX_EB; i++) {
        const bullet *b = &s->eb[i];
        if (!b->on) continue;
        rd_rect(&st, (int)b->x - 2, (int)b->y - 2, 5, 5, C_PINK);
        rd_rect(&st, (int)b->x - 1, (int)b->y - 1, 3, 3, RD_WHITE);
    }

    /* 爆炸 */
    for (int i = 0; i < MAX_FX; i++) {
        const effect *f = &s->fx[i];
        if (!f->on) continue;
        int r = f->size * (4 + f->t) / 20;
        uint16_t c = f->t < 4 ? RD_WHITE : f->t < 8 ? C_YEL : f->t < 12 ? C_ORG : C_RED;
        rd_rect(&st, f->x - r, f->y - r / 2, 2 * r, r, c);
        rd_rect(&st, f->x - r / 2, f->y - r, r, 2 * r, c);
        if (f->t >= 4 && f->t < 12) rd_rect(&st, f->x - r / 3, f->y - r / 3, 2 * r / 3, 2 * r / 3, RD_WHITE);
    }

    draw_hud(&st, s);

    if (s->state == ST_PLAY && s->t < 90) {
        char b[24];
        snprintf(b, sizeof b, "STAGE %d", s->stage);
        text_center(&st, 100, b, C_YEL, 3);
        static const char *const NAME[3] = { "ASTEROID BELT", "CRYSTAL CAVERN", "IRON FORTRESS" };
        text_center(&st, 134, NAME[k], C_TEXT, 1);
    }
    if (s->state == ST_PLAY && s->boss_on && s->t < STAGE_LEN + 70 && (s->t & 8))
        text_center(&st, 110, "WARNING!", C_RED, 3);
    if (s->state == ST_CLEAR && s->timer > 80) {
        text_center(&st, 96, "STAGE CLEAR", C_YEL, 3);
        char b[32];
        snprintf(b, sizeof b, "BONUS %lu", 5000ul * (unsigned long)s->stage);
        text_center(&st, 132, b, C_TEXT, 1);
    }
    if (s->state == ST_OVER) {
        text_center(&st, 100, "GAME OVER", C_RED, 3);
        if (s->timer > 60 && ((s->timer / 16) & 1)) text_center(&st, 140, "PRESS START", C_TEXT, 1);
    }
}
