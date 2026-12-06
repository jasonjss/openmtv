# HANDOFF.md — OpenMTV 交接文件

## 已完成項目
1. 建立專案根目錄開發指引 [AGENTS.md](AGENTS.md)。
2. 更新 [.gitignore](.gitignore)，加入 `/madtv_game/` 與 `/.venv/` 避免誤提交原版遊戲檔案與虛擬環境。
3. 使用 `uv venv --seed .venv` 建立 Python 3.12 虛擬環境並安裝 `capstone 5.0.9`，同時建立套件紀錄文件 [VENV_PACKAGES.md](VENV_PACKAGES.md)。
4. 使用 `madtv_game/` 內的原版遊戲檔案執行 `make setup GAME=madtv_game` 與 `make all`，建置 `build/mtv`、`build/mtv-dec`、`build/mtv-intro`。
5. 使用 `go1.27.4` 執行 `make launcher` 建置 `build/openmtv`，並通過 `cd launcher && go test` 及 `tools/launchertest.py`（162/162 ok）。
6. **啟動器與編輯器繁體中文化完成**：`tools/editor/` 新增 `zh-tw` 語系（1,353 條 UI 字典、34 條 Bug 修復說明、電影/影集/廣告欄位說明）。
7. **遊戲本體（路線 A：4× 高解析度 `hr-pixel` 中文渲染 + UTF-8）基礎與介面中文化完成**：
   - [tools/zhfont.py](tools/zhfont.py)：從系統 Noto Sans CJK TC 產生 5,528 個 24×24 繁體中文字形至 `build/zh_font.c`。
   - [src/zh.h](src/zh.h)、[src/zh.c](src/zh.c)：實作 UTF-8 解碼、字型前景色偵測、`HrCell` 4×4 子像素繪製與外掛中文語言表載入。
   - [src/ui.c](src/ui.c)、[src/strings.c](src/strings.c)、[src/text_draw.c](src/text_draw.c)、[src/main_loop.c](src/main_loop.c)、[src/fixes.c](src/fixes.c)、[src/seatctx.c](src/seatctx.c)、[runtime/main.c](runtime/main.c)：整合 UTF-8 繪製、中文寬度計算（6px）與自動斷行、`-A z` / `language = chinese` 啟動參數，且中文模式下會自動啟用 `hr-pixel` 4× 高解析度濾鏡以確保字體清晰。
   - [runtime/zh_texts.txt](runtime/zh_texts.txt)：完成全部 425 條系統與介面文字繁體中文化，格式控制碼 100% 校驗通過。
   - `./verify.sh --quick` 驗證通過（59 checkpoints、`difftest` 0 failing functions、`intro`、`settings-test`），且中文模式煙霧測試（`--args z`）順利載入並執行。
8. **啟動器內遊戲語言切換支援中文完成**：
   - [launcher/settingsdoc.go](launcher/settingsdoc.go)、[launcher/settings_defaults.txt](launcher/settings_defaults.txt)、[runtime/settings.c](runtime/settings.c)：加入 `chinese` 至 `game.language` 合法選項與說明註解。
   - [launcher/play.go](launcher/play.go)、[launcher/lobby.go](launcher/lobby.go)、[launcher/server.go](launcher/server.go)：支援傳遞與驗證 `z`（`chinese`）遊戲參數。
   - [tools/editor/launcher.js](tools/editor/launcher.js)、[tools/editor/multiplayer.js](tools/editor/multiplayer.js)、[tools/editor/i18n.js](tools/editor/i18n.js)：單人設定與多人大廳的遊戲語言選單皆新增「繁體中文」（`chinese` / `z`），並將滑鼠模式的 `Free|mouse` 統一翻譯為「自由」。
   - 已更新 `tests/golden/launchertest.json`，`make settings-test`、`cd launcher && go test`（6.707s）與 `tools/launchertest.py`（162/162 ok）皆全部通過。
9. **遊戲資料庫內容繁體中文化完成**：
   - [src/zh.h](src/zh.h)、[src/zh.c](src/zh.c)、[Makefile](Makefile)：實作 `runtime/zh_db.txt` 外掛資料庫翻譯載入器（支援電影、影集、劇本、廣告、新聞頭條與新聞片語），並將 `runtime/zh_db.txt` 納入 `tools/zhfont.py` 字庫掃描。
   - [src/text_cache.c](src/text_cache.c)、[src/news.c](src/news.c)：在 `g_lang_zh` 模式下分別於快取載入（`txt_*_cache_load_one`）與 `data_load_tables` 替換為繁體中文譯文，不影響原版資源檔與經典模式等價性。
   - [runtime/zh_db.txt](runtime/zh_db.txt)：完成全部 1,909 條非空資料庫字串繁體中文化（電影 400、影集 710、劇本 160、廣告 100、新聞頭條 324、新聞片語 215），佔位符 `#1`..`#5` 100% 校驗通過。
   - **啟動器內容編輯器繁體中文（`ZH`）瀏覽、編輯與預覽支援**：
     - [launcher/server.go](launcher/server.go)：新增 `GET / PUT /api/zh` 端點，支援讀取與直接寫回 [runtime/zh_db.txt](runtime/zh_db.txt)（無須先建立 Mod Pack）。
     - [tools/editor/index.html](tools/editor/index.html)、[tools/editor/schema.js](tools/editor/schema.js)、[tools/editor/editor.js](tools/editor/editor.js)、[tools/editor/tree.js](tools/editor/tree.js)、[tools/editor/i18n.js](tools/editor/i18n.js)：頂部語言切換列與文字編輯區塊（電影、影集與各集、劇本與角色、廣告、新聞頭條與片語）皆新增繁體中文欄位，順序調整為 `EN` → `ZH` → `DE`。
     - [tools/editor/game.js](tools/editor/game.js)：`drawCard()`、`drawText()`、`chW()`、`wrap()` 與新聞頭條 Canvas 支援 4× 高解析度繁體中文預覽繪製與逐字自動斷行。
     - 已重新建置 Linux 與 Windows 執行檔（`build/openmtv`、`build/openmtv.exe`、`build/mtv-dec`、`build/mtv-dec.exe`），`cd launcher && go test` 與 `tools/launchertest.py`（162/162 ok）全數通過。

10. **修正中文模式下 `host_handle` 位址重疊導致影集時效卡片變白的問題**：
   - [src/state.c](src/state.c)：將 `host_handle()` 改為在 `[0xD0000, 0xFFFFF]` 動態尋找不與現有 `host_regions` 重疊的位址區間，避免 `zh_pool`（65KB）與 `zh_db_pool`（65KB）遮蔽 `series_top_layout`、`card_year_template` 等後續 `host_handle`（原固定間隔僅 4KB）。

## 架構決策
- 遊戲本體中文模式（`g_lang_zh`）以英文資源為底層（`g_language = 1`），透過 `host_handle` 註冊模擬記憶體池並覆寫 `g_text(1..429)`，在 `hr_on`（`--filter hr-pixel`）下直接將 24×24 點陣字形合成進 `HrCell`，完全不破壞原版 `.RSC` 檔案及經典模式決定性。
- 建置 `build/zh_font.c` 須使用系統 Python（內建 `Pillow`），執行 `make build/mtv-dec` 時請勿將 `.venv/bin` 置於 `PATH` 最前方；執行 `./verify.sh --quick` 時才需要 `.venv/bin` 中的 `capstone`。

## 待辦事項
- （選用）若開啟「整合未完成劇本」新規則（`--original-screenplays`），`src/origscripts_data.h` 額外補齊的 23 筆未完成劇本文字目前仍為英文，可視需求再擴充至 `zh_db.txt`。
