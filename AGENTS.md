# AGENTS.md — OpenMTV 專案開發指引

## 專案概述

**OpenMTV** 是 1991 年經典 DOS 電視台經營遊戲 *Mad TV*（Rainbow Arts）的靜態重編譯與反編譯開源專案。透過將原版 `MTV.EXE` 逐函式反編譯為可讀 C 語言（`src/`）並搭配模擬 DOS/BIOS/VGA/AdLib 的執行期環境（`runtime/`），在 Windows、macOS、Linux（及 iOS）上原生執行，同時提供 Bug 修復、網路多人連線（Lockstep）、4 倍解析度繪圖、AI 畫質升頻，以及由 Go 打造的跨平台啟動器與內容編輯器（`launcher/`）。

---

## 技術堆疊

- **核心遊戲與執行期環境**：C（GNU C / Clang，相容 GCC 與 Apple Clang；Windows 使用 MinGW-w64 `x86_64-w64-mingw32-gcc` 交叉編譯）。
- **多媒體與圖形**：SDL 2（`libsdl2-dev` / `sdl2-config`）、Nuked-OPL3（`third_party/nuked-opl3/`，AdLib OPL2 音效模擬）、MMPX 4x 像素濾鏡、ONNX Runtime C API 標頭（`third_party/onnxruntime/`，選用性 AI 畫質升頻）。
- **啟動器與多人大廳伺服器**：Go 1.25+（`launcher/go.mod`），包含 `gorilla/websocket`、`wailsapp/wails/v2`（桌面視窗模式，Linux 需 WebKitGTK 4.1）。
- **啟動器與內容編輯器前端**：原生 HTML / CSS / Vanilla JS（`tools/editor/`），建置時內嵌至 Go 執行檔。
- **反編譯、程式碼生成與自動化測試工具**：Python 3.8+（搭配 `capstone` 反組譯套件，選用 `Pillow`、`numpy` 供 AI 圖片測試）。

---

## 常用指令

### 1. 初始化（首次建置必須執行）
需自行準備原版 Mad TV 檔案（`MTV.EXE`、`INTRO.EXE`、`SOURCE1.RSC`、`SOURCE2.RSC`、`MCV.BIN`、`DATAV.PCK`）：
```sh
make setup GAME=/path/to/madtv   # 解壓縮 EXE、生成 gen/ 與 gen_intro/，並複製遊戲檔至 run/
```

### 2. 建置 (Build)
```sh
make                      # 建置 build/mtv（機器碼級）、build/mtv-dec（反編譯主程式）、build/mtv-intro
make launcher             # 建置 Go 啟動器 (build/openmtv，瀏覽器介面)
make launcher-native      # 建置獨立視窗版啟動器 (build/openmtv-native，Linux 需 libwebkit2gtk-4.1-dev)
make win                  # 交叉編譯 Windows 主程式 (build/mtv-dec.exe + build/SDL2.dll)
make launcher-win         # 交叉編譯 Windows 獨立視窗版啟動器 (build/openmtv.exe)
make decomp-ref           # 重新產生反編譯參考輸出至 build/generated/（供 diff 比對用）
make clean                # 清除 build/obj、build/mtv、build/mtv-interp、build/win
```

### 3. 執行與開發除錯
```sh
./play.sh                 # 開啟啟動器
./play.sh --direct        # 直接啟動遊戲（預設開啟全部 Bug 修復）
./play.sh --classic       # 以原版經典模式啟動（不套用修復）
./play.sh --lifted        # 啟動機器碼級對照版本 (build/mtv)
./play.sh --record FILE   # 遊玩並錄製可重播的測試腳本
```

### 4. 測試與驗證 (Test & Verify)
```sh
./verify.sh --quick       # 快速等價性驗證（約 2 分鐘：機器碼 vs 直譯器、difftest、intro、settings-test）
./verify.sh               # 完整驗證套件（含所有場景、Bug 修復測試、Mod、多人連線、啟動器與編輯器測試）
make check                # 建置並執行完整 ./verify.sh
make settings-test        # 單獨建置並執行 runtime/settings.c 單元測試
cd launcher && go test    # 執行 Go 啟動器與內容表單元測試
```

---

## 目錄結構

| 目錄 / 檔案 | 職責說明 |
| :--- | :--- |
| `src/` | **反編譯後的手動維護 C 程式碼**（依 Turbo C 區段拆分為約 30 個子系統模組，詳見 `src/README.md`）。 |
| `runtime/` | **平台模擬與執行期層**：DOS 檔案/記憶體、BIOS、VGA（Mode 13h / 0Dh）、滑鼠、PIT/PIC 計時器、AdLib、8086 直譯器、差異測試（difftest）、網路座位排程（lockstep）。 |
| `launcher/` | **Go 啟動器**：負責遊戲啟動、設定管理、Mod Pack 建置、多人大廳與 WebSocket 伺服器、Wails 視窗整合及資料夾結構。 |
| `tools/editor/` | **啟動器與內容編輯器網頁前端**（HTML/CSS/JS）。建置時 `Makefile` 會將其複製到 `launcher/web/` 並嵌入 Go 二進位檔。 |
| `tools/` | **Python 開發與測試工具集**：靜態重編譯器（`lift.py`）、反編譯器（`decomp.py`）、資源工具（`rsc.py`、`content.py`）、打包（`package.py`）與各項自動化驗證腳本。 |
| `names/` | 函式、全域變數與資料結構欄位的命名對照表（`rtl_names.json`、`structs.txt`、`enums.txt`），以及從程式碼歸納的遊戲規則文件（`names/FINDINGS.md`）。 |
| `tests/` | 自動化測試資產：錄製場景（`scenarios/`）、Bug 修復前後對照測試（`fixes/`）、AI 基線（`baseline/`）、測試用內容包與 Golden 預期結果。 |
| `third_party/` | 第三方程式庫：`nuked-opl3/`（LGPL-2.1）與 `onnxruntime/` C API 標頭（MIT）。 |
| `docs/` | 專案文件（如 `docs/CHANGES.md` 詳細記錄所有與原版的差異與修復）。 |
| `gen/`, `gen_intro/` | **自動生成目錄（未納入 Git）**：由 `make setup` 從原版 EXE 生成的機器碼級 C 檔案。 |
| `run/`, `run_intro/` | **本機執行目錄（未納入 Git）**：存放原版 `.RSC`、`.BIN`、`.PCK` 等遊戲資產與存檔。 |

---

## 開發與程式碼規範

### 1. `src/` 核心遊戲修改規範（務必遵守 `src/README.md`）
- **禁止編輯 `gen/` 與 `gen_intro/`**：`gen/` 為機器碼級參考基準（`build/mtv`），僅能透過 `make setup` / `make gen` 重新生成。
- **保留區段位址註解**：每個反編譯函式上方必須保留 `/* SSSS:OOOO description */` 註解，以對應 `gen/` 與 difftest 表格。
- **修改函式簽章**：若變更參數數量或回傳值寬度，必須同步更新 `src/glue.c` 中的包裝函式 `f_SSSS_OOOO`，以及 `src/game_table.c` 中的對應項目。
- **維持邏輯時脈一致**：保留 `FUNC_TICK` / `LOOP_TICK` 巨集以確保跨引擎、錄影重播與多人連線的決定性（Determinism）。若函式呼叫次數受未初始化堆疊雜訊影響，改用 `FUNC_TICK_NOCLOCK`。`rtl*.c` 則使用精確時脈 `RTL_ENTRY()`。
- **行為變更與 Bug 修復必須可切換**：
  - 所有偏離原版行為的修復必須放在 `if (fix_on(FIX_...))` 條件內，並加上 `/* ORIGINAL BUG (fix "name") */` 註解，使 `--classic` 模式保持與原版位元級一致。
  - 在 `src/fixes.h` 與 `src/fixes.c` 註冊修復旗標與名稱，並在 `tests/fixes/` 新增能重現原版 Bug 及驗證修復效果的測試。
- **重構驗證**：純重構後，`./build/mtv-dec --headless --fast --game run --script tests/session1.txt` 輸出的 Hash 必須與先前完全一致。

### 2. 跨平台一致性（Determinism）與編譯限制
- **浮點數與記憶體模型**：`Makefile` 強制加上 `-ffp-contract=off`（避免 ARM64 等平台自動啟用 FMA 造成微小時脈誤差）與 `-fno-common`。
- **除以零行為**：透過 `-fsanitize=integer-divide-by-zero -fsanitize-undefined-trap-on-error`（`DIVTRAP`）與 `runtime/divtrap.c`，確保 ARM64 與 x86 在除以零時一致觸發 8086 的 "Divide error"。
- **未初始化暫存器**：Turbo C 常使用 `SI`/`DI` 暫存器變數。修改或新增路徑時，需注意 `clang` 的 `-Wuninitialized` / `-Wsometimes-uninitialized` 警告，避免各平台讀取到不同的隨機未定義值。

### 3. 啟動器與編輯器（`launcher/` & `tools/editor/`）
- **前端原始碼位置**：編輯器與啟動器 UI 請修改 `tools/editor/`，**不要直接修改 `launcher/web/`**（該目錄由 `Makefile` 在建置時自動複製覆蓋，且已列入 `.gitignore`）。
- **Golden 測試更新**：若有意變更啟動器或編輯器的輸出格式，需執行 `python3 tools/golden.py --record` 更新期望值，並以 `tools/launchertest.py` 與 `tools/buildtest.py` 驗證。

### 4. 繁體中文化支援（UTF-8 + 4× 高解析度字庫）
- **字庫生成**：`tools/zhfont.py` 使用系統 Python（`Pillow`）與 Noto Sans CJK TC 產生 24×24 單色點陣字庫 `build/zh_font.c`（含 Big5 常用字、全形標點及 `runtime/zh_texts.txt` 用字）。
- **核心渲染與文本**：`src/zh.h` / `src/zh.c` 實作 UTF-8 解碼、`HrCell` 4×4 子像素字型合成與外掛語言表載入；中文模式（`--args z` 或 `language = chinese`）會自動啟用 `hr-pixel` 4× 濾鏡以確保字體清晰，且不影響原版英/德文與經典模式等價性。
- **啟動器介面**：`tools/editor/i18n.js`（`zh-tw`）、`launcher.js`、`multiplayer.js` 與 `launcher/` 皆支援繁體中文介面與遊戲語言切換。

### 5. 版權與版本控制禁忌
- **嚴禁提交原版遊戲資產**：`.gitignore` 已排除 `*.RSC`、`*.EXE`、`*.BIN`、`*.PCK`、`/madtv_game/`、`/run/`、`/run_intro/`、`/gen/`、`/gen_intro/`、`/build/` 與 `/.venv/`，絕對不可將受版權保護的原版遊戲檔案加入版本控制。

---

## 延伸參考文件

- 專案總覽與選項說明：[README.md](README.md)
- 反編譯模組清單與堆疊/暫存器細節：[src/README.md](src/README.md)
- 所有原版 Bug 修復與新增功能清單：[docs/CHANGES.md](docs/CHANGES.md)
- 從程式碼反推的遊戲內部數值與 AI 規則：[names/FINDINGS.md](names/FINDINGS.md)
