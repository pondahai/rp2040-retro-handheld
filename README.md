# 🎮 RP2040-Retro-Handheld

> 🚀 榨乾 RP2040 效能的終極開源掌機與軟體生態系。一塊硬體、多種韌體：支援 Doom、NES 模擬、Apple II 電腦、電子字典、SDR 收音機、MakeCode Arcade 遊戲開發，接上電腦還能秒變自訂機械鍵盤。

<img width="595" height="794" alt="image" src="https://github.com/user-attachments/assets/a8c45978-43c5-4510-b026-743aaa89b75c" />

---

## 💡 這是什麼？(What is this?)

這是一個 **傘狀總綱專案 (umbrella project)**。它本身不含韌體原始碼，而是把圍繞 **Raspberry Pi Pico (RP2040)** 打造的一系列獨立韌體與開源硬體**整合成一個統一的生態系**。

核心理念是 **「同一塊硬體，燒不同 `.uf2`，就變成不同的機器」**：

- 🏎️ **硬體極限火力展示**：透過高度優化的底層驅動與 ILI9341 SPI 螢幕，流暢執行 Doom 與全速 NES 模擬。
- 🍎 **跨語言前沿開發**：使用 Rust + C++ 打造的 Apple II 模擬器，展現現代嵌入式開發潛力。
- 🎓 **教育與開源友善**：支援微軟 MakeCode Arcade，拖拉積木即可輕鬆開發專屬遊戲。
- ⌨️ **生產力工具切換**：接上電腦秒變自定義 USB 巨集機械鍵盤，甚至是支援中文注音輸入與 Meshtastic 通訊的離網終端機。

---

## 📦 軟體生態系 (The Software Stack)

本生態系由以下幾個**獨立且高度優化**的開源儲存庫組成。它們共用同一套硬體骨架（見下方硬體章節），您只需依需求燒錄不同的 `.uf2` 韌體即可切換功能——或裝上第 7 項的載入器，開機從選單直接挑。想自己寫新韌體或遊戲，從第 12 項的 SDK 開始。

| # | 韌體 | 角色 | 語言 / 技術 | 狀態 |
| :-: | :--- | :--- | :--- | :--- |
| 1 | 🔫 **[rp2040-doom-ili9341](https://github.com/pondahai/rp2040-doom-ili9341)** | FPS 經典移植 | C，底層渲染優化 | 子專案 |
| 2 | 👾 **[rp2040-ili9341-infones](https://github.com/pondahai/rp2040-ili9341-infones)** | NES 紅白機模擬 | C，InfoNES 移植 | 子專案 |
| 3 | 🖥️ **[PicoApple2](https://github.com/pondahai/PicoApple2)** | Apple II 電腦復刻 | Rust + C++ 雙核 | 子專案 |
| 4 | 🧩 **[makecode_arcade_console](https://github.com/pondahai/makecode_arcade_console)** | 原生遊戲與 STEM 教育 | MakeCode Arcade | 子專案 |
| 5 | ⌨️ **[pico_keyboard](https://github.com/pondahai/pico_keyboard)** | USB 巨集機械鍵盤 | C++，矩陣掃描 | 子專案 |
| 6 | 📡 **[pico_keyboard_ime_terminal](https://github.com/pondahai/pico_keyboard_ime_terminal)** | 中文注音輸入 / Meshtastic 離網終端機 | C++，嵌入式 IME + nanopb | 子專案 |
| 7 | 💾 **[rp2040-retro-loader](https://github.com/pondahai/rp2040-retro-loader)** | 開機圖形選單，從 SD 卡選韌體燒錄；可由電腦遠端啟動 | C，16KB 載入器 + 跳板 + USB HID 指令 | 基礎設施 |
| 8 | 📖 **[rp2040-retro-dict](https://github.com/pondahai/rp2040-retro-dict)** | 英漢／漢英電子字典，含 1980 年代風格合成發音 | C，共振峰合成器 + 注音 IME | 子專案 |
| 9 | 📻 **[rp2040-retro-sdr](https://github.com/pondahai/rp2040-retro-sdr)** | LF 直接取樣 SDR 收音機（0–250 kHz） | 頻譜／瀑布圖、解調、BPC/JJY 授時碼解碼 | 子專案 |
| 10 | 📝 **[rp2040-retro-editor](https://github.com/pondahai/rp2040-retro-editor)** | 注音中文文件編輯器（開發中） | C，pico-sdk CMake | 子專案 |
| 11 | 🔍 **[PicoApple2-KeyboardTester](https://github.com/pondahai/PicoApple2-KeyboardTester)** | 鍵盤矩陣檢查器，量出 8×8 座標與實體鍵的對應 | Arduino | 工具 |
| 12 | 🧰 **[rp2040-retro-sdk](https://github.com/pondahai/rp2040-retro-sdk)** | 共用驅動、2D 繪圖與新 APP 範本，`new_app.py` 一行開專案 | C，pico-sdk CMake，分條渲染 | 基礎設施 |
| 13 | 🔦 **[rp2040-lightpath](https://github.com/pondahai/rp2040-lightpath)**（LIGHT PATH） | 第一款原生益智遊戲：轉鏡子把雷射導進接收器 | C，以 rp2040-retro-sdk 撰寫 | 子專案 |
| 14 | ✈️ **[rp2040-skyace](https://github.com/pondahai/rp2040-skyace)**（SKY ACE） | 直向捲軸空戰射擊，玩法致敬 1943：能量條、翻滾閃避、空戰與船艦關輪流、魔王戰 | C，以 rp2040-retro-sdk 撰寫 | 子專案 |
| 15 | 🐸 **[rp2040-hopper](https://github.com/pondahai/rp2040-hopper)**（HOPPER） | 橫向捲軸平台跳躍：青蛙踩甲蟲、收金幣、抓終點旗，3 關 ASCII 關卡 | C，以 rp2040-retro-sdk 撰寫 | 子專案 |
| 16 | 🏎️ **[rp2040-nightrun](https://github.com/pondahai/rp2040-nightrun)**（NIGHT RUN） | 偽 3D 夜間公路賽車：檢查點計時、車流、氮氣，5 關、可自訂賽道 | C，以 rp2040-retro-sdk 撰寫 | 子專案 |
| 17 | 🚀 **[rp2040-starlance](https://github.com/pondahai/rp2040-starlance)**（STAR LANCE） | 橫向捲軸太空射擊，玩法致敬 80 年代橫捲射擊：三種地形輪流、火力 4 級、炸彈、魔王艦 | C，以 rp2040-retro-sdk 撰寫 | 子專案 |

### 1. FPS 經典移植
🔫 **[rp2040-doom-ili9341](https://github.com/pondahai/rp2040-doom-ili9341)**
將經典的 Doom 完美移植到 RP2040 上，針對 ILI9341 螢幕進行了底層渲染優化，展現微控制器的極限效能。

### 2. 復古遊戲模擬
👾 **[rp2040-ili9341-infones](https://github.com/pondahai/rp2040-ili9341-infones)**
基於 InfoNES 的紅白機模擬器，在有限的 SRAM 中實現流暢的遊戲體驗與音效輸出。

### 3. 經典電腦復刻 (Rust + C++)
🖥️ **[PicoApple2](https://github.com/pondahai/PicoApple2)**
一個高效能的 Apple II 模擬器。Rust (`thumbv6m-none-eabi`) 撰寫精確的 6502/Disk II 模擬核心，C++/Arduino 實作雙核渲染架構（Core 1 專職 JIT 視訊渲染），預設超頻 250MHz，支援 `.DSK` 讀寫與週期精確音訊。這是一個結合 Rust 記憶體安全性與 C++ 硬體控制優勢的跨語言指標性專案。
<img width="595" height="794" alt="image" src="https://github.com/user-attachments/assets/ea9605cf-3d5e-4310-8ca1-cffb8a36d97c" />

### 4. 原生遊戲與 STEM 教育
🧩 **[makecode_arcade_console](https://github.com/pondahai/makecode_arcade_console)**
支援微軟 MakeCode Arcade 平台。讓這台掌機不僅能玩老遊戲，還能成為程式教育的絕佳載體——拖拉積木即可開發專屬遊戲。
<img width="1059" height="794" alt="image" src="https://github.com/user-attachments/assets/ae91dffb-be38-4c77-919c-9c19417db682" />

### 5. 生產力與輸入設備
⌨️ **[pico_keyboard](https://github.com/pondahai/pico_keyboard)**
不玩遊戲時，它就是一把基於 RP2040 的自訂機械鍵盤/巨集鍵盤，支援完整按鍵矩陣掃描。
<img width="595" height="794" alt="image" src="https://github.com/user-attachments/assets/5aaf62c8-2399-4e1f-8beb-bdb8fbc080a8" />

### 6. 離網通訊終端機 (進階)
📡 **[pico_keyboard_ime_terminal](https://github.com/pondahai/pico_keyboard_ime_terminal)**
鍵盤韌體的進階演化版。在資源有限的 MCU 上實現了**嵌入式中文注音輸入法引擎**（兩階段二分搜尋查詢、PROGMEM 字型渲染）、模組化分頁 UI 框架，並透過 UART 與 **Meshtastic** 節點通訊（nanopb 解析 Protobuf），讓掌機化身為可離網收發訊息的 LoRa 終端機。

### 7. 韌體載入器 (基礎設施)
💾 **[rp2040-retro-loader](https://github.com/pondahai/rp2040-retro-loader)**
不是另一套「功能」，而是讓上面這些韌體**共存**的機制。它自己只佔 flash 前 16KB，開機顯示圖形選單（含封面縮圖），讓你從 SD 卡上的多個 `.uf2` 選一個寫進 `0x10004000` 並執行——換韌體不必再拔電按 BOOTSEL。選單期間還開了一條 USB 指令通道：電腦可以叫它啟動 SD 卡上的任一 APP，或啟動 **[rp2040-retro-sdmount](https://github.com/pondahai/rp2040-retro-sdmount)** 把 SD 卡掛成隨身碟、直接從電腦放新韌體進去，連 SD 卡都不必拔。已編譯好的整包成品見 **[rp2040-handheld-bundle](https://github.com/pondahai/rp2040-handheld-bundle)**，用法見下方快速開始。

### 8. 電子字典與語音合成
📖 **[rp2040-retro-dict](https://github.com/pondahai/rp2040-retro-dict)**
掌機上的英漢／漢英電子字典，資料放 SD 卡、韌體常駐 flash。特色是**不用錄音的發音**——沿用 1980 年代電子字典的共振峰合成路線，中英共用同一個合成器（差別只在共振峰軌跡的排法），合成器約 7 KB、靜態 RAM 0，取代了原本估計的 2MB 音節庫。英文有音標就唸轉檔期算好的音素，沒音標（約七成詞條）則由 143 條字母規則現場推導；中文查不到的詞會逐字查再接起來。輸入端內建注音（大千配列），`Fn+2` 切換英漢／漢英。連結在 `0x10004000`，是載入器選單裡的一支 `.uf2`。本專案沒有自己的 Releases，編譯好的 `.uf2`（選單版與可直接 USB 燒的 standalone 版）收在 **[rp2040-handheld-bundle](https://github.com/pondahai/rp2040-handheld-bundle/releases)**。另需在 SD 卡放 `/DICT/` 字典資料。

### 9. SDR 收音機
📻 **[rp2040-retro-sdr](https://github.com/pondahai/rp2040-retro-sdr)**
用 RP2040 的 ADC 直接取樣，把掌機變成 0–250 kHz 的長波（LF）軟體無線電：即時頻譜、瀑布圖、解調音訊，並能解出 BPC（中國）與 JJY（日本）的電波授時碼。和字典一樣沒有自己的 Releases，選單版與 standalone 版的 `.uf2` 收在 **[rp2040-handheld-bundle](https://github.com/pondahai/rp2040-handheld-bundle/releases)**（2026-10-10 收入）。

### 10. 文件編輯器
📝 **[rp2040-retro-editor](https://github.com/pondahai/rp2040-retro-editor)**
掌機上的注音中文文件編輯器，文件存在 SD 卡。🚧 開發中。它原本兼作載入器的 app 範本，現在新韌體建議改從第 12 項 **rp2040-retro-sdk** 的範本開始。

### 11. 鍵盤檢查器 (工具)
🔍 **[PicoApple2-KeyboardTester](https://github.com/pondahai/PicoApple2-KeyboardTester)**
只做鍵盤掃描與 LCD 顯示，用來實測 8×8 矩陣座標與實體鍵的對應。[docs/HARDWARE.md](docs/HARDWARE.md) 引用的鍵盤真值表就是用它量出來的。也有選單版。

### 12. 韌體 SDK (基礎設施)
🧰 **[rp2040-retro-sdk](https://github.com/pondahai/rp2040-retro-sdk)**
寫新韌體的起點。把顯示（16-bit SPI + DMA 雙 buffer 推條）、D-pad、PWM 音效、SD 卡讀寫抽成共用模組，並提供**分條渲染**的 2D 繪圖（tilemap、sprite、8×8 文字）——一次只畫 320×16 一條，不需要 150 KB 的 framebuffer，只重送有變動的條。`python tools/new_app.py mygame` 從範本開新專案；`retro_app()` 一次產出選單版與 standalone 版 `.uf2`，`ninja mygame_run` 會經 SDMOUNT 把成品推進 SD 卡並由載入器直接啟動。遊戲邏輯與畫面是純 C，可以在電腦上預覽成 PNG、跑測試。教學見 [GETTING-STARTED.md](https://github.com/pondahai/rp2040-retro-sdk/blob/main/docs/GETTING-STARTED.md)。

### 13. 原生益智遊戲
🔦 **[rp2040-lightpath（LIGHT PATH）](https://github.com/pondahai/rp2040-lightpath)**
第一款專為這台掌機撰寫的原生遊戲，也是 SDK 的完整範例。用 D-pad 移動游標、A 轉鏡子、B 拿起／放下鏡子，把雷射導進所有接收器即過關。內建 5 關，SD 卡上放 `lightpath.lvl` 可換成自訂關卡（純文字格式），進度與每關最少步數存在 `lightpath.sav`。每一關的可解性都由電腦端測試保證。已獨立成 repo，SDK 以 submodule 引入。
<img width="640" height="480" alt="LIGHT PATH" src="https://raw.githubusercontent.com/pondahai/rp2040-lightpath/main/docs/clear.png" />

### 14. 原生射擊遊戲
✈️ **[rp2040-skyace（SKY ACE）](https://github.com/pondahai/rp2040-skyace)**
直向捲軸空戰射擊，玩法致敬 1943：能量條會隨時間消耗、被打中扣能量，吃 POW 補給；A 連射、B 翻滾無敵閃避。一般敵機成波出現、紅色編隊全滅掉道具、轟炸機會齊射，約 50 秒後魔王重轟炸機出場。海面與島嶼隨機生成捲動。偶數關是船艦關：空戰打到 3/4 出現「ENEMY FLEET!」，主角下降高度穿過雲層，切成低空海面，巡邏艇、驅逐艦、運輸船上的砲塔會瞄準開火、可個別擊破；魔王輪流是戰艦與航空母艦（會放艦載機），慢慢捲過畫面只有一次機會，讓它開走就依擊破率打折獎勵。Release 提供可直接燒錄的 `skyace_standalone.uf2`，以及給載入器用的 `skyace.uf2` + 封面。
<img width="648" height="488" alt="SKY ACE" src="https://raw.githubusercontent.com/pondahai/rp2040-skyace/master/docs/screenshot.png" />

### 15. 原生平台跳躍遊戲
🐸 **[rp2040-hopper（HOPPER）](https://github.com/pondahai/rp2040-hopper)**
橫向捲軸平台跳躍：方向鍵移動、按住 B 跑、A 跳（按越久跳越高）。從上面踩扁甲蟲會彈起，碰到側面就失去一條命；收集金幣 100 枚加一條命，中繼點旗子變黃後失誤從那裡重來，抓終點旗越高分越多。3 關難度遞增，關卡是 `levels.c` 裡的 ASCII 字串，改字元就能改地形。Release 提供可直接燒錄的 `hopper_standalone.uf2`，以及給載入器用的 `hopper.uf2` + 封面 `HOPPER.RAW`。
<img width="640" height="480" alt="HOPPER" src="https://raw.githubusercontent.com/pondahai/rp2040-hopper/main/docs/screenshot.png" />

### 16. 原生賽車遊戲
🏎️ **[rp2040-nightrun（NIGHT RUN）](https://github.com/pondahai/rp2040-nightrun)**
偽 3D 夜間公路賽車：A 油門、B 煞車、左右轉向，在時限內跑到下一個檢查點就加時間。公路有彎道與上下坡，過彎時離心力把車往外推；撞到路燈或方向牌會減速失控，要閃過換車道的車流；撿紅色燃料罐補氮氣，A+B 噴出去衝到 385 km/h。5 關（郊外、沙漠、森林、海岸、雪山）越後面彎越急、加的時間越少，難度曲線用電腦端的自動駕駛模擬調過。螢幕 SPI 跑 62.5 MHz、每幀整個畫面重畫，穩定 30 fps；最高分存在 SD 卡，放 `nightrun.trk` 可換成自訂賽道（純文字格式）。公路投影寫進 SDK 的 `lib/road`，之後的賽車類遊戲可以共用。Release 提供可直接燒錄的 `nightrun_standalone.uf2`，以及給載入器用的 `nightrun.uf2` + 封面 `NIGHTRUN.RAW`。
<img width="640" height="480" alt="NIGHT RUN" src="https://raw.githubusercontent.com/pondahai/rp2040-nightrun/main/docs/screenshot.png" />

### 17. 原生橫向捲軸射擊
🚀 **[rp2040-starlance（STAR LANCE）](https://github.com/pondahai/rp2040-starlance)**
橫向捲軸太空射擊，玩法致敬 80 年代的橫捲射擊：方向鍵移動、A 按住連射、B 放炸彈清掉全畫面敵彈並重創所有敵人。三種地形輪流出現——小行星帶（只有地面）、水晶洞窟、鋼鐵要塞——天花板與地面越來越窄，撞到地形就墜毀。敵人有正弦／俯衝飛碟編隊、會停下瞄準再衝刺的鏢機、隕石，以及黏在地形上的砲台。火力分 4 級，撿編隊最後一架掉的 `P` 依序拿到雙發 → 斜射 → 兩架跟隨僚機，被擊落降一級並掉回一顆 `P`。約 60 秒後出現 WARNING，魔王艦以扇形彈幕加瞄準彈應戰，半血後叫出鏢機；打倒進下一關，關卡循環且越來越難，每 50,000 分加一架。建置產出兩種：可直接燒錄的 `starlance_standalone.uf2`，以及給載入器用的 `starlance.uf2` + 封面 `STARLANCE.RAW`（本專案目前還沒發 Release，也還沒收進 bundle，需自行編譯）。
<img width="640" height="480" alt="STAR LANCE" src="https://raw.githubusercontent.com/pondahai/rp2040-starlance/main/docs/screenshot.png" />

---

## 🛠️ 硬體開源 (Hardware)

這台掌機的硬體設計完全開源。整個生態系之所以能「一塊板子跑所有韌體」，是因為各韌體共用同一套**硬體骨架**：

### BOM (材料清單 / 共用硬體骨架)
| 類別 | 元件 | 說明 |
| :--- | :--- | :--- |
| **微控制器** | Raspberry Pi Pico (RP2040) | 雙核 Cortex-M0+，可超頻至 ~250MHz |
| **顯示器** | 2.4" / 2.8" ILI9341 SPI TFT (320×240) | 所有韌體共用的顯示介面 |
| **輸入** | 74HC165 / 74HC595 移位暫存器 | 按鍵矩陣掃描（595 輸出掃描列、165 讀回狀態），同時驅動 LED |
| **儲存** | SD 卡模組 (SPI) | 用於 PicoApple2 載入 `.DSK`、模擬器讀取 ROM/遊戲檔 |
| **音效** | 1-bit PWM 輸出 + RC 低通 + PAM8403 D 類放大器 | 驅動 4Ω/8Ω 喇叭 |
| **離網通訊** *(選配)* | Meshtastic LoRa 節點 (UART) | 供 `pico_keyboard_ime_terminal` 收發訊息 |
| **其他** | 按鍵微動開關、電池/電源模組、PCB、3D 列印外殼 | 依實際組裝補充 |

> 📌 **設計重點**：因為螢幕（ILI9341 SPI）與輸入（74HC165/595 矩陣）的接腳定義在各韌體間保持一致，使用者才能在同一塊實體板上自由切換 Doom / NES / Apple II / 鍵盤等不同韌體。

### 📐 完整接腳表 → **[docs/HARDWARE.md](docs/HARDWARE.md)**

**接腳定義的單一事實來源在這裡**，包含完整 GPIO 表、8×8 鍵盤矩陣說明、
以及寫新韌體時會踩到的兩個坑（flash 偏移編譯、載入器改掉了「重置」的語意）。

各子專案的 README 只列自己用到的子集；新增或修訂接腳請先改 `docs/HARDWARE.md`。

### 🎨 封面圖示風格 → **[docs/ICON-STYLE.md](docs/ICON-STYLE.md)**

載入器的選單是圖形化的 cover-flow，每個 `.uf2` 配一張 96×96 封面。
那份文件分析了既有封面的共同語言，定出新韌體該遵守的五條規則，
免得新加進來的封面在整排裡變成異物。

### 硬體檔案下載

PCB Gerber、3D 列印外殼 (STL) 與電路圖正在整理中，硬體定稿後會在此發布。在那之前，可依上方 BOM 與 [docs/HARDWARE.md](docs/HARDWARE.md) 的接腳表以麵包板或洞洞板搭建。

---

## 🚀 快速開始 (Quick Start)

想要立刻體驗？您不需要自己編譯程式碼：

1. 前往您想體驗的**子專案**儲存庫（見上方軟體生態系表格），在其 **Releases 頁面** 下載編譯好的 `.uf2` 檔案。
2. 按住您掌機（或 Pico 核心板）上的 `BOOTSEL` 按鍵不放，然後插上 USB 線連接電腦。
3. 電腦會將掌機識別為一個名為 `RPI-RP2` 的隨身碟。
4. 將下載的 `.uf2` 檔案拖曳進去，掌機會自動重啟並執行程式！
5. 想換一套功能？重複以上步驟，拖入另一個韌體的 `.uf2` 即可——硬體不變，韌體隨心切換。

> 💡 部分韌體（如 PicoApple2）需要自行合法取得對應的 ROM / 遊戲檔並放入 SD 卡，詳見各子專案說明。

### 📦 進階：用選單一次帶著多套韌體

不想每次換功能都要拔電按 BOOTSEL？搭配 **[rp2040-retro-loader](https://github.com/pondahai/rp2040-retro-loader)** 載入器，開機會出現圖形選單，從 SD 卡上的多個 `.uf2` 直接選一個燒錄並執行。

#### 首次安裝（免拔卡、免讀卡機，只需進 1 次 BOOTSEL）

![first_install.uf2 方塊圖與單次 BOOTSEL 安裝流程](https://raw.githubusercontent.com/pondahai/rp2040-handheld-bundle/main/docs/first_install_flow.svg)

新機或全新 FAT16/FAT32 SD 卡第一次設定時，到 **[rp2040-handheld-bundle Releases](https://github.com/pondahai/rp2040-handheld-bundle/releases)** 下載 `first_install.uf2`（`loader.uf2` + `SDMOUNT.UF2` 合併版），全程 USB 一次完成：

1. **插好 SD 卡，進 BOOTSEL**：按住掌機 `BOOTSEL` 插上 USB，電腦出現 `RPI-RP2`。
2. **拖入 `first_install.uf2`**：掌機重開後會因軟重置自動啟動 SDMOUNT，直接把 SD 卡掛成電腦上的隨身碟。
3. **寫入檔案並進入選單**：把 `SDMOUNT.UF2`、`SDMOUNT.RAW` 以及想要的專題 `.uf2`（選單版）與同名 `.RAW` 封面複製到 SD 卡**根目錄**並安全退出，按掌機 **START**（或執行 `python retro_sync.py push SDMOUNT.UF2 ...` 一次完成複製、退出與切換）即直接進入圖形選單。

> 💡 若手邊有讀卡機，直接將 `SDMOUNT.UF2` 與各 APP／封面複製到 SD 卡根目錄後，進一次 BOOTSEL 燒錄 `loader.uf2` 即可。

#### 日常同步與遠端啟動

完成首次安裝後，掌機停在選單、USB 接上電腦就能全部從電腦操作（工具是 [rp2040-retro-sdmount](https://github.com/pondahai/rp2040-retro-sdmount) 的 `host/retro_sync.py`）：

```bash
pip install pyserial hidapi
python retro_sync.py push RetroFoo.uf2          # 不拔 SD 卡，把新 APP（連同同名 .RAW 封面）放進去
python retro_sync.py run INFONES                # 遠端啟動 SD 卡上的某個 APP（檔名可省略 .UF2）
python retro_sync.py push RetroFoo.uf2 --run    # 放完直接啟動
```

`push` 需要 SD 卡上有 `SDMOUNT.UF2`；`run` 需要 `v2026.11.14b` 起的 `loader.uf2`。正在跑其他 APP 時，請先按 RESET 回選單；日後若需重燒載入器，開機時按住 `SELECT` 即可直接進 BOOTSEL。

整包已編譯好的成品（載入器、跳板，Doom / InfoNES / PicoApple2 / 電子字典 / SDR 收音機五個專題的韌體、SD 掛載工具 SDMOUNT，以及選單封面）收在 **[rp2040-handheld-bundle](https://github.com/pondahai/rp2040-handheld-bundle)**，韌體掛在其 [Releases](https://github.com/pondahai/rp2040-handheld-bundle/releases) 並附 sha256 校驗碼，下載即可用。

---

## 🗺️ 專案定位 (About This Repo)

本儲存庫是整個生態系的**總綱與入口頁 (landing page)**，本身不含韌體原始碼。各韌體的程式碼、開發歷程 (DevLog)、編譯說明與接線細節，請至對應的子專案儲存庫查閱。

---

## 💖 開源致謝與致敬 (Credits & Acknowledgements)

本專案及相關子專案的實現，高度仰賴並參照了開源社群中多位先驅者的傑出貢獻，特別在此致謝與表彰：

### 🔫 Doom 移植相關致謝
* **Graham Sanderson ([@kilograham](https://github.com/kilograham))**：
  主導並開發了令人讚嘆的 **[rp2040-doom](https://github.com/kilograham/rp2040-doom)**，將 Chocolate Doom 完美且不失真地移植到 RP2040 上，並研發了獨特的 WHD 壓縮算法。本專案的 `rp2040-doom-ili9341` 即是基於此核心程式碼進行 SPI 顯示器的適配與優化。
* **rsheldiii ([@rsheldiii](https://github.com/rsheldiii))**：
  其 **[rp2040-doom-LCD](https://github.com/rsheldiii/rp2040-doom-LCD)** 專案為在微控制器上驅動小螢幕提供了寶貴的 LCD/SPI 渲染修改思路。

### 👾 NES 紅白機模擬相關致謝
* **Jay Kumogata ([@jay-kumogata](https://github.com/jay-kumogata))**：
  經典紅白機模擬核心 **InfoNES** 的原始作者。
* **Shuichi Takano ([@shuichitakano](https://github.com/shuichitakano))**：
  主導開發了 **[pico-infones](https://github.com/shuichitakano/pico-infones)**，將 InfoNES 移植至 RP2040。
* **Frank Hoedemakers ([@fhoedemakers](https://github.com/fhoedemakers))**：
  開發了 **[pico-infonesPlus](https://github.com/fhoedemakers/pico-infonesPlus)**，引入了 SD 卡 ROM 選擇選單與多種手把支援，本專案的 `rp2040-ili9341-infones` 深度參考了其架構設計。

感謝這些優秀的開源創作者，沒有他們的基礎與奉獻，本掌機生態系便無法實現。

---

## 🤝 參與貢獻與聯絡

歡迎在各個子專案中發起 Issue 或 Pull Request！如果您喜歡這個專案，請不吝給予一個 ⭐️ Star。

**Author**: [pondahai](https://github.com/pondahai)
**License**: MIT License
