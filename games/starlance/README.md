# STAR LANCE

| 開機畫面 | 遊戲畫面 |
| :---: | :---: |
| ![STAR LANCE 開機畫面](docs/title.png) | ![STAR LANCE 遊戲畫面](docs/screenshot.png) |

RP2040 復古掌機的橫向捲軸太空射擊：駕駛戰機穿越小行星帶、洞窟與要塞，撿 P 強化火力，打倒每關盡頭的魔王艦。玩法致敬 80 年代橫向射擊遊戲。

| 按鍵 | 作用 |
| :--- | :--- |
| 方向鍵 | 移動 |
| A | 射擊（按住連射） |
| B | 炸彈：清掉全畫面敵彈並重創所有敵人 |
| START | 開始遊戲 |

- **三種地形輪流**：小行星帶（只有地面）、水晶洞窟、鋼鐵要塞，天花板與地面越來越窄，撞到地形就墜毀。
- **敵人**：正弦／俯衝飛碟編隊、會停下瞄準再衝刺的鏢機、隕石、黏在地形上的砲台。
- **火力 4 級**：撿 `P`（編隊最後一架掉落）依序得到雙發 → 斜射 → 兩架跟隨僚機；被擊落降一級並掉出一顆 `P`。`B` 補充炸彈。
- **魔王戰**：約 60 秒後出現 WARNING，魔王艦扇形彈幕＋瞄準彈，半血後叫出鏢機。打倒進下一關，關卡循環、越來越難。
- 每 50,000 分加一架。

## 怎麼玩

先照下方「硬體接腳」接好 Raspberry Pi Pico、ILI9341 SPI 螢幕、按鍵與喇叭
（BOM 與完整說明在 [rp2040-retro-handheld](https://github.com/pondahai/rp2040-retro-handheld) 的「🛠️ 硬體開源」章節）。
檔案都在 [Releases](../../releases/latest)：

- **跟著生態系**：把 `starlance.uf2` 和 `STARLANCE.RAW`（封面）放進 SD 卡，從
  [載入器](https://github.com/pondahai/rp2040-retro-loader)選單啟動。
- **單獨玩**：用 RP2040 的燒錄法 —— 按住 BOOTSEL 接上 USB，把 `starlance_standalone.uf2`
  拖進 `RPI-RP2` 磁碟。不需要載入器（會蓋掉板子上原本的韌體）。
<!-- 遊戲要讀 SD 卡上的檔案（關卡、存檔）時，在這裡補一句要放哪些檔 -->

## 硬體接腳

本遊戲用到的接腳（GPIO 編號）。定義在 SDK 的
[`board/board.h`](https://github.com/pondahai/rp2040-retro-sdk/blob/main/board/board.h)，
跟生態系其他韌體共用同一塊板子，完整接腳表見
[HARDWARE.md](https://github.com/pondahai/rp2040-retro-handheld/blob/main/docs/HARDWARE.md)。

<!-- 只列這款遊戲真的用到的；沒用 SD 卡就刪掉 SD 那幾列 -->

| 功能 | 訊號 | GPIO |
| :--- | :--- | ---: |
| 螢幕 ILI9341（spi0） | SCK | 18 |
| | MOSI | 19 |
| | CS | 17 |
| | D/C | 20 |
| | RST | 21 |
| | 背光 BL | 22 |
| 按鍵（接 GND，內部上拉） | 上 / 下 / 左 / 右 | 9 / 5 / 8 / 6 |
| | A / B | 2 / 3 |
| | START / SELECT | 4 / 28 |
| 音效（PWM → RC 低通 → PAM8403） | AUDIO | 7 |
| SD 卡（spi1） | SCK / MOSI / MISO / CS | 10 / 11 / 12 / 13 |

## 自己編譯

需要 pico-sdk 2.2.0 與 ARM GCC 14.2，步驟見 SDK 的
[GETTING-STARTED.md](https://github.com/pondahai/rp2040-retro-sdk/blob/main/docs/GETTING-STARTED.md)。

```bash
git clone --recursive <這個 repo 的網址>
cd <repo 資料夾>
source sdk/tools/env.sh
cmake -S . -B build_offset -G Ninja -DLOADER_OFFSET_BUILD=ON
ninja -C build_offset            # 產出 starlance.uf2 與 starlance_standalone.uf2
```

在電腦上預覽：`sh pc/build.sh && build_pc/preview out.png`

## 生態系

STARLANCE 是 [rp2040-retro-handheld](https://github.com/pondahai/rp2040-retro-handheld)
生態系裡的一款遊戲：同一塊硬體（RP2040 + ILI9341 320×240 螢幕 + 8 顆按鍵），
燒不同的 `.uf2` 就變成不同的機器。用 [rp2040-retro-sdk](https://github.com/pondahai/rp2040-retro-sdk) 撰寫。

## 授權

MIT
