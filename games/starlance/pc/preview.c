/* PC 預覽：用跟實機同一份 scene_render()，一條一條畫成 320×240，存 PNG。
 *
 *   sh pc/build.sh
 *   build_pc/preview out.png [按鍵序列]
 *
 * 每個字元模擬 10 幀：L R U D 按住方向（同時一直開火），A 開火，B 炸彈，
 * S START，. 什麼都不按，數字 n = 跳過 n*100 幀（邊開火邊上下閃）。
 * 測試用：#n 從第 n 關開始，X 直接進魔王戰，P 火力 +1，I 無敵（不會死），f 前進 1 幀。
 * 先把畫面填滿洋紅色：render 沒畫到的像素在實機會是上一條的殘影。
 */
#include <stdio.h>
#include "gfx.h"
#include "buttons.h"
#include "scene.h"
#include "png.h"

static uint16_t screen[RD_GFX_W * RD_GFX_H];
static scene sc;
static int god;

static void run(int frames, uint8_t held, uint8_t fired)
{
    for (int f = 0; f < frames; f++) {
        if (god) { sc.invuln = 2; sc.lives = 3; }
        scene_update(&sc, held, f == 0 ? fired : 0);
        if (sc.state == ST_OVER) return;
    }
}

int main(int argc, char **argv)
{
    const char *out = argc > 1 ? argv[1] : "preview.png";
    const char *keys = argc > 2 ? argv[2] : "";

    scene_init(&sc);
    for (const char *k = keys; *k; k++) {
        switch (*k) {
        case 'L': run(10, RD_BTN_LEFT | RD_BTN_A, 0);  break;
        case 'R': run(10, RD_BTN_RIGHT | RD_BTN_A, 0); break;
        case 'U': run(10, RD_BTN_UP | RD_BTN_A, 0);    break;
        case 'D': run(10, RD_BTN_DOWN | RD_BTN_A, 0);  break;
        case 'A': run(10, RD_BTN_A, 0);                break;
        case 'B': run(10, RD_BTN_A, RD_BTN_B);         break;
        case 'S': run(1, 0, RD_BTN_START);             break;
        case '.': run(10, 0, 0);                       break;
        case 'f': run(1, RD_BTN_A, 0);                 break;
        case 'X': sc.t = STAGE_LEN - 1;                break;
        case 'P': if (sc.power < 3) sc.power++;        break;
        case 'I': god = 1;                             break;
        case '#': if (k[1]) { scene_debug(&sc, k[1] - '0', 0); k++; } break;
        default:
            if (*k >= '1' && *k <= '9')
                for (int i = 0; i < (*k - '0') * 10; i++)
                    run(10, RD_BTN_A | ((i / 4) & 1 ? RD_BTN_UP : RD_BTN_DOWN), 0);
        }
    }

    for (int i = 0; i < RD_GFX_W * RD_GFX_H; i++) screen[i] = 0xF81F;
    for (int y = 0; y < RD_GFX_H; y += RD_STRIP_H)
        scene_render(y, RD_STRIP_H, screen + y * RD_GFX_W, &sc);

    if (rd_png_write_rgb565(out, screen, RD_GFX_W, RD_GFX_H)) {
        fprintf(stderr, "cannot write %s\n", out);
        return 1;
    }
    printf("%s  state=%d stage=%d t=%d boss=%d score=%lu lives=%d power=%d bombs=%d\n",
           out, sc.state, sc.stage, sc.t, sc.boss_on, (unsigned long)sc.score, sc.lives, sc.power, sc.bombs);
    return 0;
}
