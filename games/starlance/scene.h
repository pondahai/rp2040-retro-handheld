/* STAR LANCE —— 橫向捲軸太空射擊。遊戲狀態、規則與畫面，純 C（PC 可編可測）。
 *
 * 實機 main.c 與 PC 預覽共用：scene_update() 每幀呼叫一次（約 30 fps），
 * scene_render() 是 rd_render_fn，一次畫一條。
 */
#ifndef SCENE_H
#define SCENE_H

#include <stdint.h>
#include "gfx.h"

enum { ST_TITLE, ST_PLAY, ST_CLEAR, ST_OVER };

/* 音效旗標：scene_update() 設，main.c 依優先序播一個 */
enum {
    SFX_SHOT  = 1u << 0, SFX_HIT  = 1u << 1, SFX_BOOM  = 1u << 2,
    SFX_ITEM  = 1u << 3, SFX_BOMB = 1u << 4, SFX_DIE   = 1u << 5,
    SFX_ALARM = 1u << 6, SFX_CLEAR = 1u << 7, SFX_OVER = 1u << 8,
    SFX_BIG   = 1u << 9,
};

#define MAX_PB    24    /* 玩家子彈 */
#define MAX_EB    40    /* 敵彈 */
#define MAX_EN    20
#define MAX_FX    20
#define MAX_IT    4
#define MAX_STAR  48
#define HIST      32    /* 僚機跟隨用的位置歷史 */

#define HUD_H     16
#define STAGE_LEN 1800  /* 幀；之後魔王出場 */

typedef struct { float x, y, vx, vy; uint8_t on, kind; } bullet;

typedef struct {
    float x, y, vx, vy, by;
    int16_t hp, t;
    uint8_t on, type, flash, drop;
} enemy;

typedef struct { int16_t x, y, t, size; uint8_t on; } effect;
typedef struct { float x, y; int16_t t; uint8_t on, kind; } item;
typedef struct { int16_t x, y; uint8_t layer; } star;

typedef struct {
    int state, stage, t, timer;
    uint32_t rng;
    uint32_t score, hiscore;
    uint16_t sfx;

    float scroll;                   /* 地形世界座標 */
    float x0;                       /* 本關開始時的 scroll */
    float bx, by;                   /* 魔王位置（爆炸演出用） */
    float px, py;
    int lives, bombs, power, invuln, cool, dead_t, bomb_fx;
    int16_t hx[HIST], hy[HIST];
    int hi;                         /* 歷史環狀索引 */

    int wave_n, wave_t, wave_y, wave_kind;  /* 正在進場的編隊 */
    int spawn_t;
    int boss_on;                    /* 1 = 魔王戰中 */

    bullet pb[MAX_PB], eb[MAX_EB];
    enemy  en[MAX_EN];
    effect fx[MAX_FX];
    item   it[MAX_IT];
    star   st[MAX_STAR];
} scene;

void scene_init(scene *s);
void scene_update(scene *s, uint8_t held, uint8_t fired);
void scene_render(int y0, int h, uint16_t *buf, void *ctx);

/* 地形：世界 x 處天花板往下、地面往上的高度（像素） */
int  terrain_top(const scene *s, int wx);
int  terrain_bot(const scene *s, int wx);

/* 測試用：直接從第 stage 關開始（boss=1 直接進魔王戰） */
void scene_debug(scene *s, int stage, int boss);

#endif
