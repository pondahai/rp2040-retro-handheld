# 硬體規格 — 共用骨架的單一事實來源

> 這份文件是**接腳定義的單一事實來源**。各韌體 repo 的 README 只列自己實際
> 用到的子集，新的接腳定義或修訂一律先改這裡。
>
> 這跟 `rp2040-retro-loader` 的 `common/boot_map.h` 是同一個模式：flash 佈局
> 已經有單一事實來源了，硬體接腳以前沒有 —— 完整的表只存在於
> `PicoApple2/README.md` 裡，其他 repo 各有一份殘缺的子集。這份文件補上這個缺口。

整個生態系的核心理念是「同一塊硬體，燒不同 `.uf2`，就變成不同的機器」。
能成立的前提就是下面這張表在所有韌體之間保持一致。

---

## 1. 完整接腳表

MCU：Raspberry Pi Pico (RP2040)，雙核 Cortex-M0+，可超頻至 ~250MHz
（PicoApple2 預設 250MHz）。

| 子系統 | 訊號 | GPIO | 備註 |
| :--- | :--- | ---: | :--- |
| **顯示器** (spi0) | SCK | 18 | ILI9341 320×240，**16 位色**（不是單色） |
| | MOSI | 19 | |
| | MISO | 16 | 多數韌體不讀顯示器，可不接 |
| | CS | 17 | |
| | DC | 20 | 命令/資料選擇；**兼鍵盤矩陣 CLOCK**（見 §2.2） |
| | RST | 21 | |
| | BL | 22 | 背光，可接 PWM 調亮度 |
| **SD 卡** (spi1) | SCK | 10 | 與顯示器分開的 bus —— 兩者可同時動作 |
| | MOSI | 11 | |
| | MISO | 12 | |
| | CS | 13 | |
| **鍵盤矩陣** | DATA | 15 | → 74HC595 SER；← 74HC165 QH（串 1kΩ，共用一腳，見 §2.2） |
| | LATCH | 14 | 595 latch，兼 165 load |
| | CLOCK | 20 | 595 與 165 共用，**與 LCD DC 共用** |
| **空出** | — | 26, 27 | 舊版鍵盤用的腳，現已空出（27 可作 ADC） |
| **遊戲按鍵** | UP / DOWN | 9 / 5 | **直接接 GPIO**，active-low、內部上拉 |
| | LEFT / RIGHT | 8 / 6 | |
| | A / B | 2 / 3 | |
| | SELECT / START | 28 / 4 | |
| **音效** | Sound Out | 7 | 1-bit PWM → RC 低通 → PAM8403 → 4Ω/8Ω 喇叭 |
| **LoRa** *(選配)* | UART | — | Meshtastic 節點，接腳依實際模組而定 |

### 兩條 SPI bus 是刻意分開的

顯示器在 **spi0**、SD 卡在 **spi1**。這表示推畫面與讀 SD 可以同時進行，
不需要共用匯流排的仲裁。寫新韌體時不要把它們併到同一條 bus 上。

---

## 2. 輸入：兩套並存

這台機器上有**兩套各自獨立的輸入裝置**，接在不同的腳位上，韌體依用途擇一
（或兩者都用）。寫新韌體前先決定要哪一套。

| | 8 鍵遊戲按鍵 | 8×8 鍵盤矩陣 |
| :--- | :--- | :--- |
| 接法 | 直接接 GPIO，active-low + 內部上拉 | 74HC595 掃描列 / 74HC165 讀回 |
| 腳位 | 2, 3, 4, 5, 6, 8, 9, 28 | 14, 15, 20（舊版：14, 15, 26, 27） |
| 讀法 | `gpio_get()` | 移位暫存器逐列掃描 |
| 誰在用 | `rp2040-retro-loader`、`rp2040-ili9341-infones`（推測 doom 亦同） | `PicoApple2`、`PicoApple2-KeyboardTester`、`rp2040-retro-dict` |
| 適合 | 遊戲、選單 | 文字輸入、終端機、中文注音 |

兩者腳位不衝突，可以同時存在於同一塊板子上。

> 📌 遊戲按鍵的定義在 `rp2040-retro-loader/loader/board.h:33-42` 與
> `rp2040-ili9341-infones/software/infones/main.cpp:99-107`，兩份數字一致。

### 2.1 8×8 鍵盤矩陣 = 64 鍵實體 QWERTY

矩陣那一套不是放大的方向鍵，而是**完整的 64 鍵鍵盤**：

- 實體佈局 5 列 × 13 格，SPACE 佔兩格 —— 恰好 64 鍵 = **8×8 矩陣**
- 74HC595 逐列拉低掃描，74HC165 讀回該列的 8 個 bit
- 佈局規律是**奇偶列交錯**：r0/r4 是數字列、r1/r5 是 QWERTY 上排、
  r2/r6 是中排、r3/r7 是下排；col 5–7 集中放修飾鍵與功能鍵

因此這台機器做文字輸入、注音中文、終端機是合理的，不必遷就遊戲手把的按鍵數。

#### ⚠️ 真值表要用實測版

**權威來源：`PicoApple2-KeyboardTester/README.md` 的「完整真值表」一節。**
那份是用檢查器在真機上跑到 `map is complete and one-to-one` 得出來的。

**不要用 `PicoApple2.ino` 的 `keymap_base`** —— 那張表有 **4 組錯位與 3 個
未定義鍵**（見 `rp2040-retro-dict/docs/PLAN.md §2.2`）。

Shift 排列是照**現代 PC 鍵盤**排的，不是 Apple II+ 的排法。鍵帽印什麼就出什麼。
這是刻意的設計，不是錯位。

#### 現成可重用的掃描邏輯

`rp2040-retro-dict/firmware/keys.c` 已經把「掃描結果 → 按鍵事件」寫成
**純 C、不碰 GPIO** 的一層：輸入是 8 個 byte 的 bit mask，輸出是事件結構。
去彈跳（30ms）、修飾鍵、連發（400ms 起跳 / 60ms 間隔）這些真正容易寫錯的
邏輯因此能在 PC 上測。新韌體直接搬這個檔案，只要自己寫「餵 74HC165 的結果
進去」那十幾行。

### 2.2 鍵盤矩陣改版接線（現行標準）

2026-10 起鍵盤矩陣改用 3 支腳，**之後所有韌體與硬體都以此為準**。

| | 舊版 | **現行** |
| :--- | :--- | :--- |
| 595 SER | GPIO 15 | GPIO 15 |
| 165 QH | GPIO 27 | **GPIO 15**，串 1kΩ |
| CLOCK（595/165 共用） | GPIO 26 | **GPIO 20**（= LCD DC） |
| LATCH | GPIO 14 | GPIO 14 |
| 空出 | — | GPIO 26、27 |

**為什麼能共用：**
- **DATA**：寫 595 時 GPIO 15 當輸出，隔著 1kΩ 蓋過 QH；讀 165 時切成輸入。
- **未接鍵盤防鬼鍵**：若未裝鍵盤模組，GPIO 15 浮接會在掃描 Row 0（末位元為 `1`）後殘留寄生電荷造成整排誤觸。建議硬體端在 GPIO 15 對 GND 加 **47 kΩ–100 kΩ** 下拉電阻；韌體端在 `KBD_SHARED_DATA=1` 時啟用 `gpio_pull_down(15)` 並在切輸入前先 `gpio_put(15, 0)` 主動放電（即使內外下拉並聯約 24 kΩ，與 1 kΩ 分壓仍有 ~3.17 V，遠高於 RP2040 的 $V_{IH}$）。
- **CLOCK = LCD DC**：ILI9341 只在 CS 為低時才於 SCK 邊緣取樣 DC。掃描前
  等 SPI 閒置、拉高 CS，DC 怎麼跳都不影響 LCD；掃完還原 DC。平常 LCD 翻 DC
  只會讓 595/165 多移幾位，但 LATCH 不動 595 輸出就不變，165 每次掃描開頭也
  會重新載入，所以無害。LATCH 閒置時停在高。

**韌體端的編譯開關**（兩個都要開，後者依賴前者）：

| 開關 | 作用 |
| :--- | :--- |
| `KBD_SHARED_DATA=1` | 165 QH 改讀 GPIO 15 |
| `KBD_CLK_ON_LCD_DC=1` | CLOCK 改用 GPIO 20；GPIO 26/27 設高阻抗 |

**鍵盤連接偵測（規劃中，待硬體改版）：**

矩陣極性為 **active-high：按下 = 1、未按 = 0**（595 被選中的列送 `1`，165 讀回 `1` 即按下、
不取反；見 `rp2040-retro-dict/RetroDict/RetroDict.ino` 的 `scanMatrix()`，`keys.h` 亦註明
「bit c = 1 表示被按住」）。所以防鬼鍵的下拉讓「未接鍵盤」讀成全 0，
和「有接、沒人按」無法區分，純軟體判斷不了。改版做法：**鍵盤模組上的 74HC165 第 10 腳（SER）接 VCC**，
讀「第 9 位元」判斷。

- 原理：SH/LD 拉低載入後 QH 直接是 H；每個 CLOCK 依序移出 G…A；
  **第 8 個 CLOCK 之後 QH = SER**。SER 接 VCC → 有接鍵盤必讀 `1`；
  未接時 GPIO 15 由下拉＋主動放電固定為 `0`。與按鍵狀態、極性皆無關。
  （1 kΩ 與 47 kΩ 分壓約 3.2 V，仍高於 $V_{IH}$。）
- 前提 1：**165 必須在鍵盤模組上**（拔掉模組 = 165 一起消失）。若 165 在主板上，
  SER 永遠是 1，此法無效。
- 前提 2：**只有一顆 165**，SER 原本未使用（未串接）。
- 韌體：讀完 8 位元後**再讀一次**（`shiftInSlow()` 是「先讀再打時脈」，
  第 8 拍打完後 QH 已是 SER，直接讀即可），期間不可重新載入（SH/LD）。
  595 會跟著多移一位，與讀取期間原本的 8 拍同性質；LATCH 不動則輸出不變，
  若韌體對 595 位數有假設需一併調整。
- 偵測頻率：開機一次，或每數百 ms 一次即可，不必每次掃描都做。
- 狀態：硬體尚未改版；改版後再補韌體開關與驗證結果。

各韌體支援狀況（2026-11-14）：

| 韌體 | 支援現行接線 | 開關預設 | 實機驗證 |
| :--- | :-: | :-: | :-: |
| rp2040-retro-dict | ✅ | 1（現行） | ✅ |
| rp2040-retro-sdr | ✅ | 1（現行，另含 `ADC_ON_GP27=1`） | ✅ |
| rp2040-retro-editor | ✅ | ON（現行） | ✅ |
| PicoApple2 | ✅ | 1（現行） | ✅ |
| PicoApple2-KeyboardTester | ✅ | 1（現行） | ✅ |
| pico_keyboard、pico_keyboard_ime_terminal | ❌ 寫死 CLOCK 26 / DATA_IN 27 | — | — |

---

## 3. 電源路徑與電量量測

> 出處：KiCad 線路圖 `mca_game_console/v3_7_2_folding_keyboard.kicad_sch`
> （2026-12-05 以 `kicad-cli` 匯出 netlist 追線）。

### 3.1 電源路徑

```
USB VBUS ──┬── U6 MCP73831 (VDD) ── VBAT ──┬── +BATT（BT1/BT2，1S 鋰電）
           │    PROG = 5.1kΩ → 充電約 196mA │
           │    STAT → 1kΩ → D4 LED         │  Q1 PMOS
           └── Q1 Gate                      D = +BATT
                                            S = VSYS ── Pico VSYS、U3 PAM8302
Pico 板內：VBUS ─蕭特基─ VSYS
電源開關：SW1 / SW13 把 3V3_EN 拉到 GND（關閉 Pico 的 3.3V 穩壓）
```

這是 MCP73831 datasheet 的 **load-sharing** 接法：

| 狀態 | Q1 | VSYS 來源 | VSYS 電壓 |
| :--- | :-: | :--- | :--- |
| 沒插 USB | 導通（Gate = 0V） | 電池經 PMOS | ≈ VBAT（只差幾十 mV，**沒有二極體壓降**） |
| 插著 USB | 截止（Gate = 5V） | VBUS 經 Pico 內建蕭特基 | ≈ 4.7V，電池只負責充電 |

關機只關 3.3V 穩壓，**電池到 VSYS 仍是接通的**。Pico 板上 VSYS 分壓
（200k + 100k）會常時漏電約 13µA（約 10mAh／月），可忽略。

### 3.2 電量量測：直接用 Pico 板載腳位，不需加零件

| 腳位 | Pico 板上的用途 | 用法 |
| :--- | :--- | :--- |
| GPIO29 / ADC3 | VSYS ÷ 3（R5 200k / R6 100k） | `讀數 × 3.3 / 4096 × 3` = VSYS；沒插 USB 時 ≈ 電池電壓 |
| GPIO24 | VBUS 偵測 | 高 = 插著 USB → 顯示「充電中」，此時讀不到電池電壓 |
| GPIO23 | SMPS 模式 | 量測前拉高（PWM 模式），ADC 雜訊較小 |

```c
#include "hardware/adc.h"

adc_init();
adc_gpio_init(29);
adc_select_input(3);            // GPIO29 = ADC3

uint32_t sum = 0;
for (int i = 0; i < 16; i++) sum += adc_read();
float vbat = (sum / 16.0f) * 3.3f / 4096.0f * 3.0f;
```

電壓 → 電量概估（只看電壓，建議分 4–5 格、加遲滯）：

| 電池電壓 | 約略電量 |
| :--- | :--- |
| 4.20V | 100% |
| 3.85V | 約 60% |
| 3.70V | 約 30% |
| 3.50V | 約 10%，警告 |
| 3.30V | 關機 |

**注意事項：**

- **限 Pico（非 Pico W）**。Pico W 的 GPIO29 同時是 CYW43 的 SPI 時脈。
- **ADC 只有一顆**。`rp2040-retro-sdr` 用 GP27 連續取樣時不能同時讀電量，
  要跳過或在取樣空檔切換多工器。
- **讀不到「已充飽」**：MCP73831 的 STAT 只接 LED。若要在螢幕顯示，可把
  STAT 拉到空腳（如 GPIO26），但 STAT 充飽時輸出 VBUS 5V，**必須分壓**
  （例如 10k / 20k）後才能接 GPIO。

### 3.3 線路圖與本文件的出入（待確認）

v3_7_2 線路圖與 §1 接腳表有兩處不一致，尚未確認哪個是現行：

- **GPIO27**：線路圖上有 R29 330k 接 3V3、R28 47k 接 AGND、C14 1nF 與天線座
  J11 —— 是 SDR 的偏壓輸入，不是「空出」。
- **GPIO28**：線路圖上未連接，遊戲按鍵改由 74HC165（U8）讀取，與 §2
  「直接接 GPIO」不同。

---

## 4. 給新韌體作者

### 接腳以外，還有兩件事會咬人

1. **flash 佈局**：要上 SD 卡給載入器用的韌體必須編偏移版（link 到
   `0x10004000`）。完整規則見 `rp2040-retro-loader/README.md` 與
   `common/boot_map.h`。
2. **重置的語意被載入器改掉了**：軟重置（watchdog、`picotool reboot`）會
   **直接穿透**跳回你的韌體，不顯示選單。只有冷開機、實體 RESET、或
   開機時按住 **B** 才會進選單。如果你的韌體內部用 watchdog 重置做狀態
   切換，行為會跟單獨燒錄時不一樣。

### 可以直接搬的東西

| 要做什麼 | 搬哪裡 |
| :--- | :--- |
| 鍵盤掃描 → 事件 | `rp2040-retro-dict/firmware/keys.c`（純 C，PC 可測） |
| 注音輸入法 | `rp2040-retro-dict/firmware/ime.c` + `ime_tables.h` |
| 中文字型 16×16 2bit 灰階 | `rp2040-retro-dict`（Noto，OFL 1.1） |
| 中文點陣字型（選單用） | `rp2040-ili9341-infones`（Cubic 11） |
| FatFs + SD 驅動 | `rp2040-ili9341-infones/software/infones/drivers/` |

> 📜 **注音碼表的授權**：碼表取自 [McBopomofo（小麥注音輸入法）](https://github.com/openvanilla/McBopomofo)
> 的 `BPMFBase.txt` 與 `BPMFPunctuations.txt`，**MIT License**。未使用帶 libtabe
> BSD 血統的多字詞庫 `BPMFMappings.txt`。詳見 `pico_keyboard_ime_terminal/THIRD_PARTY_NOTICES.md`；
> 散布時要附上該聲明。

---

## 5. 這張表的出處與交叉驗證

2026-09-12 盤點了生態系內所有記載接腳的 repo，**數字全部一致、沒有矛盾**：

| 來源 | 涵蓋範圍 |
| :--- | :--- |
| `PicoApple2/README.md` | **唯一完整的一份**（顯示器 + SD + 音效 + 矩陣） |
| `PicoApple2-KeyboardTester/README.md` | 矩陣 + 顯示器，另含實測真值表 |
| `rp2040-retro-loader/README.md` | 顯示器 + SD |
| `rp2040-ili9341-infones/.../README.md` | 顯示器 + SD |

**音效的 GPIO 7 全生態系只有 `PicoApple2/README.md` 記載過一次**，尚未經第二
來源交叉驗證。做音效的新韌體請先在真機上確認。

8 鍵遊戲按鍵的腳位**不在任何一份 README 裡**，只存在於原始碼
（`loader/board.h`、`infones/main.cpp`）—— 這正是需要這份文件的理由。

PCB Gerber、3D 列印外殼 (STL) 與電路圖尚未發布。
