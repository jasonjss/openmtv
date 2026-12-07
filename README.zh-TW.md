# OpenMTV — 1991 年經典《Mad TV》反編譯與跨平台重製計畫

**語言選擇：** [English](README.md) | 繁體中文

OpenMTV 讓 Rainbow Arts 於 1991 年發行的電視台經營遊戲 **《Mad TV》** 得以原生執行於 **Windows、macOS 與 Linux**。本專案將原版 DOS 程式逐函式反編譯為可讀性高的 C 語言，並與原版機器碼進行比對驗證：確保記憶體與畫面完全一致。在此基礎上，我們還加入了 1991 年所沒有的功能：網際網路多人連線、修復 33 項原版 Bug、內容編輯器、4 倍解析度顯示，以及 AI 畫質升頻。

**下載與遊玩：** <https://openmtv.net>（德文網站）— 提供 Windows、macOS（Apple Silicon）與 Linux 封裝版本。

**您必須自備《Mad TV》原版遊戲檔案。** OpenMTV 本身不包含任何原版遊戲資產；遊玩時會讀取您所持有的 `SOURCE1.RSC` 與 `SOURCE2.RSC`（若從原始碼建置，則還需 `MTV.EXE`、`INTRO.EXE`、`MCV.BIN`、`DATAV.PCK`）。OpenMTV 為粉絲自發性專案，與 Rainbow Arts 或《Mad TV》版權所有者無任何關聯 — 詳見[法律聲明](#法律聲明)。

---

## 目錄

- [功能特色](#功能特色)
- [開始遊玩](#開始遊玩)
- [從原始碼建置](#從原始碼建置)
- [運作原理](#運作原理)
- [已修復的原版 Bug](#已修復的原版-bug)
- [遊戲選項與系統設定](#遊戲選項與系統設定)
- [內容編輯器與擴充包（Pack）](#內容編輯器與擴充包pack)
- [多人連線模式](#多人連線模式)
- [測試與驗證](#測試與驗證)
- [支援平台](#支援平台)
- [專案目錄結構](#專案目錄結構)
- [相關文件](#相關文件)
- [法律聲明](#法律聲明)

---

## 功能特色

- **原汁原味重建**：601 個遊戲函式中已有 591 個轉換為可讀的 C 語言（約 36,000 行，包含函式、全域變數與資料結構欄位命名）；其餘部分（手寫組合語言模組、Borland 執行期程式庫）則以靜態重編譯的機器碼級 C 語言執行。開啟*經典模式（Classic mode）*即可體驗與原版分毫不差（包含原版 Bug）的遊戲內容。
- **支援 2–3 人連線對戰**：可於區域網路或網際網路進行（無須設定連接埠轉發 / Port Forwarding）：透過邀請碼加入大廳，由房主設定遊戲規則與內容擴充包，每天晚上自動存檔，未由玩家接管的電視台將由電腦接手。支援 Windows、macOS 與 Linux 跨平台連線。
- **修復 33 項原版 Bug**：包含當機與卡死、金錢漏洞、電腦玩家計算錯誤、損壞的資料等問題 — 每項修復皆可獨立開關（詳見[修復清單](#已修復的原版-bug)與 [docs/CHANGES.md](docs/CHANGES.md)）。
- **豐富的遊戲選項**：初始資金、信用額度、電影經銷商與廣告代理商的額外商品數量（最多可達 17 個，原版為 10 個）、第四段遊戲速度、快速切換房間、強化電腦對手、Sammy 獎金金額、演員角色契合度百分比、影集時效性。
- **顯示設定**：支援任意視窗大小、全螢幕、4:3 或方形像素比例；*HR 像素（HR Pixel）* 以 4 倍解析度繪製遊戲（1280×800：更細緻的字體、銳利的邊框與數值條）；*AI 畫質升頻* 透過 AI 模型在本機根據您的遊戲檔案重繪 4 倍高解析度圖片（遊玩時可按 `Ctrl+K` 即時切換）。
- **內容編輯器**：可編輯電影、影集、廣告、新聞與劇本，並直接以遊戲內的卡片樣式即時預覽。所有變更會儲存為可自由組合的擴充包（Pack）— 突破原版 200 部電影、50 部影集、50 支廣告的限制，最高可支援 **999 部電影、999 部影集與 999 支廣告**（詳見[限制說明](#內容編輯器與擴充包pack)）。
- **單一整合程式**：啟動器整合遊戲啟動、系統設定、多人連線大廳與內容編輯器於獨立視窗中，免安裝且不需額外配置 Python 環境。

---

## 開始遊玩

若從 <https://openmtv.net> 下載封裝版：將壓縮檔解壓縮至任意可寫入的資料夾，將您原版《Mad TV》的 `SOURCE1.RSC` 與 `SOURCE2.RSC` 放入 `OpenMTV` 資料夾（或在首次啟動時於啟動器中指定其路徑），接著執行 `OpenMTV.cmd`（Windows）、`OpenMTV.app`（macOS）或 `./openmtv`（Linux）。

若由本儲存庫自行編譯：執行 `./play.sh`（Windows 為 `play.cmd`）開啟啟動器；`./play.sh --direct` 可直接啟動遊戲；`./play.sh -h` 可列出所有可用參數。

遊戲內常用快捷鍵：`F11`（或 `Alt+Enter`、`Cmd+F`）切換全螢幕、`Ctrl+K` 切換 AI 升頻圖片、`F12` 儲存螢幕擷圖、`Pause` 釋放被鎖定的滑鼠游標。單人存檔會寫入遊戲的 `.rsc` 檔案中（位於 `run/`，使用擴充包時則位於 `build/mods/PACKS/`）；多人連線存檔則存放在系統設定目錄旁（`~/.config/madtv/` 或 `%APPDATA%\madtv\`）。

---

## 從原始碼建置

系統需求：

| 項目 | 說明 |
|---|---|
| C 編譯器與 make | `gcc` 或 `clang`；Windows 使用 MinGW-w64 交叉編譯 |
| SDL 2 | `libsdl2-dev`（Debian/Ubuntu）、`brew install sdl2`（macOS）；Windows 會由 `make win` 自動抓取 |
| Python 3.8+ 與 capstone | 用於 `make setup`（反組譯）與自動化測試：`apt install python3-capstone` 或 `pip install capstone` |
| Go 1.25+ | 用於建置啟動器（`make launcher`）；Linux 獨立視窗版需安裝 WebKitGTK 4.1 |
| 原版 Mad TV 檔案 | `MTV.EXE`、`INTRO.EXE`、`SOURCE1.RSC`、`SOURCE2.RSC`、`MCV.BIN`、`DATAV.PCK` |

```sh
make setup GAME=/path/to/madtv   # 僅需執行一次：解壓縮 EXE、生成 gen*/ 目錄，並複製遊戲檔案至 run/
make                             # 建置 build/mtv（機器碼級）、build/mtv-dec（反編譯主程式）、build/mtv-intro
make launcher                    # 建置 Go 啟動器 build/openmtv
./play.sh                        # 於瀏覽器開啟啟動器（若建置 make launcher-native 則為獨立視窗）
./verify.sh --quick              # 快速等價性驗證（約 2 分鐘；完整執行 ./verify.sh 約需 15–25 分鐘）
```

`make setup` 會讀取您的 `MTV.EXE` 與 `INTRO.EXE`，進行 LZEXE 解壓縮並將機器碼重編譯為 C 語言（`gen/`、`gen_intro/`）；本儲存庫本身不包含任何原版遊戲檔案。其他常用建置目標：`make launcher-native`（Linux 獨立視窗版）、`make launcher-native-app`（macOS `build/OpenMTV.app`）、`make win` 與 `make launcher-win`（Windows 交叉編譯）、`python3 tools/package.py win|linux|mac`（產生玩家發行套件）。

開發人員除錯啟動方式：`./play.sh --lifted`（機器碼級對照版本，固定為經典模式）、`./play.sh --record FILE`（遊玩並錄製為可重播腳本）、`./play.sh intro`（先播放開場動畫）。

---

## 運作原理

1. **靜態重編譯（`gen/`）** — 透過靜態重編譯器（`tools/lift.py`）從您的 `MTV.EXE` 產生，將 EXE 中的每個函式轉換為操作模擬 8086 狀態機的 C 語言程式碼。與原版達成位元級精確一致：在長達 30,000 幀的隨機測試階段中，每個檢查點的記憶體與視訊內容皆完全相同。
2. **反編譯（`src/`）** — 601 個遊戲函式中的 591 個已整理為結構化的 C 語言，具備真實的參數、回傳值、區域變數、迴圈、32 位元數值、語意化命名、29 個轉為 C 結構體的資料表（如 `players(i).money`、`tx(p, slot).fee`）、全域陣列與列舉型別。連結時會透過弱符號（Weak Symbols）覆蓋機器碼級的對應函式，因此任何比例的混合都能編譯並執行。自反編譯輸出凍結（標籤 `generated-final`）後，`src/` 皆改為人工維護；反編譯器（`tools/decomp.py`）則保留作為參考（`make decomp-ref`）。
3. **直譯器（Interpreter）** — 用於執行遊戲在執行期間動態載入的程式碼（`SOURCE1.RSC` 內的 PALLADIX AdLib 音效驅動程式；開場動畫的音樂驅動程式 `MCV.BIN`），同時作為測試時的對照基準。
4. **開場動畫（Intro）**（`INTRO.EXE`：Small 記憶體模型、EGA 0Dh 顯示模式）以相同方式靜態重編譯至 `gen_intro/`（`build/mtv-intro`）。

執行期層（`runtime/`）精確模擬了這兩個程式所依賴的底層環境：DOS 檔案與記憶體呼叫、BIOS 鍵盤/時脈/視訊中斷、滑鼠驅動程式、PIT/PIC 計時器中斷、VGA Mode 13h 與平面 Mode 0Dh，以及 AdLib OPL2 音效晶片（Nuked-OPL3）。`build/mtv-dec` 在 `make` 建置時已內嵌 `MTV.EXE` 所需的初始資料區段，因此遊玩時僅需兩個 `.rsc` 檔案即可運作。

遊戲透過*邏輯時脈（Logical Clock）*運作：時間推進取決於函式進入次數與 I/O 操作，所有引擎的計數方式完全一致。這使得反編譯版本能以原版的節奏與邏輯運作，並具備完全的決定性（Determinism）—— 這也是鎖步（Lockstep）多人連線與可重播錄影的技術基礎。

---

## 已修復的原版 Bug

經典模式（`--classic`）會完全重現原版行為；預設情況下所有修復皆為開啟狀態（可用 `--fixes=NAME,...` 指定特定修復，`build/mtv-dec --fixes=list` 可列出所有項目）。每項修復在 `tests/fixes/` 中都有專屬測試，用以重現經典模式下的原版 Bug 並驗證修復後的正確性；[docs/CHANGES.md](docs/CHANGES.md) 則詳細記錄了每項修復與其在原版中的記憶體位址。

| 修復名稱 | 原版行為說明 |
|---|---|
| `intruder` | 當法警或恐怖份子闖入僅存放影集的片庫時遊戲會永久卡死；此外愛情片永遠不會被查封 |
| `random0` | 呼叫 `random_n(0)` 會觸發「Divide error」並強制結束遊戲 |
| `ai-studio` | 電腦玩家失去攝影棚後會錯誤「租用」第 13 號攝影棚，導致從此無法再製作節目 |
| `ai-fill-hour` | 電腦玩家在估算節目觀眾人數時使用了錯誤的時段 |
| `ai-series-rule` | 電腦玩家在檢查廣告的類型限制規則時，比對了錯誤的節目 |
| `series-avg` | 電腦玩家計算影集評分時誤用第 `2..n+1` 集，導致低估影集價值 |
| `estate-text` | 房地產仲介視窗顯示的是「Warning: Psychiatrist」而非正確的訊息文字 |
| `tx-price` | 玩家可在資金不足以支付發射器價格的情況下購買發射器 |
| `library-owner` | 從片庫架上取下又放回的電影會持續顯示為「市場上販售中」 |
| `news-cache` | 當新聞收件匣已滿時，播報時段 2 與時段 3 會錯誤顯示時段 1 的頭條 |
| `ai-odd-range` | 電腦玩家的奇數長度檢查規則讀取到殘留的堆疊位元組，導致永遠不會拒絕電影 |
| `boss-music` | 進入結局動畫前，老闆辦公室的背景音樂仍會持續播放 |
| `catch-bounty` | 在自己房間內抓到對手派來的人員時，只有第 1 電視台能獲得檢舉獎金 |
| `ai-visit` | 電腦玩家派員潛入時總是進入第 1 電視台的房間，而非人類玩家的電視台 |
| `ai-trendy` | 電腦玩家播出「Trendy」節目時，寫入流行趨勢的資料會覆蓋到其他變數 |
| `ai-rival` | 電腦玩家規劃每日預算時，將自己誤認為競爭對手 |
| `ai-arrived` | 第二位電腦玩家在已經站在門口的狀態下，仍會再次觸發等待門口的狀態 |
| `title-cache` | 當片庫與公事包內的電影總數達到 47 部以上時，最後幾部電影的片名會遺失 |
| `case-owner` | 放在公事包內的錄影帶沒有記錄擁有者，導致經銷商可將同一部片重複賣給任何人 |
| `ai-fill-genre` | 電腦玩家填補節目時段時，使用了錯誤的類型來比對節目 |
| `ai-lib-quality` | 電腦玩家的購片預算取決於片庫數量而非影片品質 |
| `studio-takeover` | 排隊等待租用攝影棚的電視台，會拿到公共房間的門而非攝影棚的門 |
| `studio-reserved` | 攝影棚的預約租戶在每次製作結束後會被釋放或重複扣款 |
| `credit-repay` | 處於負債狀態時，「償還貸款」按鈕反而會送錢給玩家，且可突破所有信用額度上限（連線模式強制開啟） |
| `case-corner` | 電影經銷商的展示箱會交出無標題的影片讓玩家反覆出售賺錢（連線模式強制開啟） |
| `ai-rating` | 電腦玩家的收視率超過 2,150 萬觀眾時會發生溢位，導致幾乎不再承接任何廣告合約 |
| `ai-bids` | 電腦玩家的拍賣競標紀錄超出陣列範圍：先是破壞合約計數，隨後導致遊戲崩潰 |
| `ai-warning` | 電腦玩家製作現場電影時會在人類玩家的畫面上跳出「Warning」視窗直到崩潰；電腦玩家的採購清單被拒時也會在人類畫面上跳出「採購清單過多」 |
| `trendy-studios` | 「Trendy」節目會錯誤解除所有正在運作的攝影棚鎖定：製作中途放棄的攝影棚會立刻被釋放且該製作遺失（修復後：僅在 Trendy 自己的攝影棚拍攝完成時釋放） |
| `planner-row` | 從已滿的片架取下節目會留下殘留的空白欄位；點擊排程表中的該空白列會選中其他類型的電影或導致遊戲崩潰 |
| `load-music` | 從設定畫面（啟動器保險箱或 iPhone 選單）讀取存檔時，直到下次切換房間前都不會有背景音樂 |
| `film-200` | 資料修復：第 200 號電影標題為「xxx」、德文說明遭到截斷，且永遠不會在市場上出現 |
| `live-aid` | 資料修復：第 164 號電影「Live Aid」片長為 0 小時，導致永遠無法排入節目表 |
| `video-connection` | 資料修復：節目「Video-Connection」對演員陣容沒有任何要求，因此永遠找不到觀眾 |

---

## 遊戲選項與系統設定

`./play.sh` 與啟動器會讀取 `~/.config/madtv/settings.ini`（Windows 為 `%APPDATA%\madtv\settings.ini`），首次執行時會自動建立帶有註解說明的預設設定檔；命令列傳入的參數僅在當次執行時覆蓋設定檔（詳見 `./play.sh -h`）。主要選項如下：

- **顯示設定**：`--fullscreen`、`-scale N` / `--scale N`（視窗倍率 `N × 320×240`）、`--aspect 4:3|square`、`--filter sharp|nearest|linear|mmpx|hr-pixel`、`--integer`、`--ai-pictures SET.ki`（可於啟動器的*系統設定*頁面生成）。
- **遊戲設定**：`d`/`e`（德文/英文，本分支另支援 `z` 繁體中文）、`--classic`、`--fixes=...`、`--start-money=N`、`--credit-line=N|original`、`--terror-damage=N`、`--sammy-prize=N[,N,N,N]`、`--ad-offers=N`、`--film-offers=N`（10–17）、`--fourth-speed`、`--fast-rooms`、`--ai-improve=off|normal|strong`、`--cast-fit`、`--series-topicality`、`--original-screenplays`（啟用原版未完成的劇本）；`--load-slot N` 直接載入辦公室保險箱第 `N` 格的存檔（1–10，即啟動器顯示的保險箱欄位）。
- **輸入設定**：`--mouse captured|free|system`（`system` 為直接使用系統原生滑鼠游標）。

遊戲主程式僅在明確加上 `--settings[=FILE]` 時才會讀取設定檔，確保自動化測試與錄影重播永遠不受玩家本機設定影響。顯示選項僅影響畫面呈現，不會改變遊戲狀態與錄影結果。

---

## 內容編輯器與擴充包（Pack）

啟動器內建的*內容編輯器（Editor）*可編輯電影、影集、廣告、劇本（含角色與採購清單）、新聞報導與新聞主題，支援英文與德文（本分支亦支援繁體中文）。編輯電影、影集與廣告時會以遊戲內的卡片樣式開啟，背景直接繪製對應的販售房間；側邊欄則顯示卡片未呈現的隱藏屬性（觀看族群、18 至 24 點各時段收視分佈與檢查條件）。亦可切換為表格模式一次修改多筆資料。

所有變更會儲存為**擴充包（Pack）**（位於 `mods/NAME/`：對應 `tools/content.py` 的 JSON 資料表）。擴充包僅儲存新增或修改過的項目，其餘內容仍由原版遊戲檔案讀取。多個擴充包可同時載入遊玩（`./play.sh --mod A+B+C`）：若修改到同一筆資料，後方擴充包的設定會覆蓋前方；各擴充包新增的電影、影集與廣告則會依序接續附加。多人連線時，房主的擴充包會自動傳送給所有玩家。

容量上限：最高可達 **999 部電影、999 部影集與 999 支廣告**（原版上限為 200、50、50），前提是各語言的文字資料表與存檔各自皆須能容納於 64 KB 以內（例如 999 部電影搭配最多 353 部影集）；編輯器會在儲存時自動檢查此限制。劇本與新聞則維持原版的 50 與 400 筆上限。若修改後的內容會導致無法開局（例如初始片庫節目數量不足），編輯器也會主動攔截並標示電影所需的必填欄位。

---

## 多人連線模式

支援兩至三名玩家分別在各自的電腦上進行同一場遊戲（支援 Windows、macOS 與 Linux 跨平台混連）。每台電腦各自運算完整的遊戲邏輯，伺服器僅負責同步並排序玩家的輸入指令（基於邏輯時脈的鎖步架構），因此每場遊戲僅需每秒數 KB 的頻寬。在啟動器的*多人遊戲（Multiplayer）*頁面中，您可以於區域網路或透過網際網路伺服器（`wss://openmtv.net`，或自行架設：`build/openmtv serve --public`）建立房間，其他玩家可透過邀請碼或大廳列表加入，選定電視台並按下準備即可開局。若途中斷線可自動重連；遊戲每晚會在所有玩家端自動存檔，之後可從大廳直接接續進度。

---

## 測試與驗證

- **`./verify.sh`**：執行完整驗證套件（`--quick` 為核心快速驗證，約 2 分鐘）：涵蓋機器碼級與直譯器比對、每個反編譯函式與原版的差異測試（Differential Testing）、邏輯時脈下的錄製場景測試、所有 Bug 修復測試、擴充包與內容驗證、多人連線（座位排程、網路、夜間存檔）、啟動器與編輯器測試，以及顯示濾鏡驗證。
- **全程式等價性驗證**：對同一份測試腳本使用 `--interp` 與原生編譯版本執行，會輸出完全一致的 `hash` 數值（涵蓋記憶體與 VRAM）。
- **逐函式差異測試**：`--interp --difftest` 會從相同的記憶體快照分別以直譯器與原生碼執行每個重編譯或反編譯函式並比對記憶體與暫存器狀態；`tools/dtblame.py` 可協助追蹤失敗的根本原因。差異模糊測試（Differential Fuzzing）則會利用呼叫點參數與邊界值直接對所有反編譯函式進行測試。
- **啟動器驗證**：`tools/playtest.py`、`buildtest.py`、`launchertest.py`、`lobbytest.py`、`mpedgetest.py` 會將啟動器回應、產生檔案與遊戲結果與預期基準（`tests/golden/`，若有預期變更可執行 `tools/golden.py --record` 更新）進行比對，並使用測試專用擴充包（`tests/packs/`）；Go 測試則透過 `cd launcher && go test` 執行。
- **自動化腳本**：以 `FRAME command args` 格式撰寫（支援 `key`、`click x y`、`rclick`、`goto`、`pointer`、`shot file`、`hash`、`dump`、`seat S ...`、`fuzz`、`quit`），可於無頭模式驅動遊戲（`--headless --script FILE`）；`--record FILE` 則可在遊玩過程中錄製腳本。

目前狀態：機器碼級建置在長時間隨機測試與完整開場動畫中皆與原版達成位元級一致；反編譯建置在真實遊玩錄影與全部 591 個函式的差異模糊測試中皆無任何失敗。當原版程式讀取未初始化的堆疊位元組時，經典模式亦會在來源明確的情況下重現該數值。

---

## 支援平台

- **Linux**：原生編譯，作為本專案的參考基準建置平台。
- **macOS（Apple Silicon）**：使用 Apple Clang 原生編譯；產生的所有 Hash 皆與 Linux 版本完全一致（可通過完整 `./verify.sh`）。需安裝 `xcode-select --install`、`brew install sdl2` 與系統 Python 的 `capstone`。由於 Mac 鍵盤沒有 `Pause` 鍵，可改用 `Cmd+Tab` 釋放滑鼠游標，`fn+F12` 儲存螢幕擷圖。
- **Windows（x86-64）**：使用 MinGW-w64 交叉編譯（`make win` 會自動下載並驗證 SDL 2 MinGW 套件）；產生的所有 Hash 皆與 Linux 版本完全一致。機器碼級建置與開場動畫僅支援 Linux 與 macOS。

確保跨編譯器與跨 CPU 結果一致的關鍵機制：停用 FMA 融合乘加（`-ffp-contract=off`）、在所有 CPU 上比照 8086 行為攔截除以零錯誤（「Divide error」，`runtime/divtrap.c`）、使用弱預設定義取代弱參考，以及在 Windows 上強制以二進位模式開啟檔案。

---

## 專案目錄結構

| 路徑 | 內容說明 |
|---|---|
| `src/` | 人工維護的可讀 C 語言遊戲主體（依子系統拆分為 30 個模組，詳見 [src/README.md](src/README.md)） |
| `runtime/` | DOS/BIOS/VGA/計時器/滑鼠/AdLib 模擬層、8086 直譯器、差異測試器、網路座位排程 |
| `launcher/` | Go 語言啟動器：遊戲啟動、擴充包建置、啟動頁面、多人大廳與伺服器、內容編輯器、視窗整合 |
| `tools/editor/` | 啟動器與編輯器的網頁前端原始碼（建置時會內嵌進啟動器） |
| `tools/` | 靜態重編譯器（`lift.py`、`disasm.py`、`x86dec.py`、`regflow.py`）、反編譯器（`decomp.py`、`structure.py`、`cleanup.py`）、`unlzexe.py`、資源工具（`rsc.py`、`content.py`）、打包與自動化測試工具 |
| `names/` | 函式、全域變數與資料結構欄位名稱對照表；[names/FINDINGS.md](names/FINDINGS.md)：從程式碼反推的遊戲規則 |
| `tests/` | 錄製場景、Bug 修復測試、多人連線測試、基準資料、測試用擴充包與預期結果 |
| `third_party/` | Nuked-OPL3（LGPL-2.1）、ONNX Runtime C API 標頭檔（MIT） |
| `gen/`, `gen_intro/` | 由 `make setup` 從原版 EXE *自動生成* 的目錄 — 不納入版本控制 |

---

## 相關文件

| 文件 | 內容介紹 |
|---|---|
| [docs/CHANGES.md](docs/CHANGES.md) | 詳細記錄 OpenMTV 與原版的所有差異：Bug 修復、資料修復、新增選項、引擎與編輯器 |
| [src/README.md](src/README.md) | 反編譯程式碼結構：模組劃分、命名慣例與修改方式 |
| [names/FINDINGS.md](names/FINDINGS.md) | 從程式碼歸納出的遊戲規則：經濟系統、收視率、電腦玩家 AI、新聞與原版 Bug |

---

## 法律聲明

OpenMTV 為粉絲專案，與 Rainbow Arts 或《Mad TV》的版權所有者無任何關聯，且本專案不包含任何原版遊戲檔案：您必須自備原版遊戲才能建置與遊玩。*《Mad TV》* 的程式、圖片、音樂與文字版權皆歸屬其各自之權利人所有。

本專案貢獻者的原創程式碼採用 **GNU General Public License v3 或更新版本**（詳見 [LICENSE](LICENSE)、[NOTICE.md](NOTICE.md)）授權；本授權不賦予任何原版遊戲之權利。第三方元件維持其各自之授權條款：Nuked-OPL3（LGPL-2.1，建置為獨立函式庫）、SDL 2（zlib）、ONNX Runtime 標頭檔（MIT）、啟動器之 Go 模組（見 `launcher/go.mod`），以及 IBM Plex 與 notice 字體（SIL Open Font License）。畫質升頻用之 AI 模型僅於使用者主動要求時從 openmtv.net 下載（CC BY-NC-SA 4.0，作者資訊見 <https://openmtv.net/ki/1/README.txt>）。

每次版本發布皆會以單一 Commit 提交於此；歡迎提出 Issue 與改善建議。
