# HANDOFF.md — OpenMTV 交接文件

## 已完成項目
1. 建立專案根目錄開發指引 [AGENTS.md](AGENTS.md)。
2. 更新 [.gitignore](.gitignore)，加入 `/madtv_game/` 與 `/.venv/` 避免誤提交原版遊戲檔案與虛擬環境。
3. 使用 `uv venv --seed .venv` 建立 Python 3.12 虛擬環境並安裝 `capstone 5.0.9`，同時建立套件紀錄文件 [VENV_PACKAGES.md](VENV_PACKAGES.md)。
4. 使用 `madtv_game/` 內的原版遊戲檔案執行 `make setup GAME=madtv_game` 與 `make all`，建置 `build/mtv`、`build/mtv-dec`、`build/mtv-intro`。
5. 使用 `go1.27.4` 執行 `make launcher` 建置 `build/openmtv`，並通過 `cd launcher && go test` 及 `tools/launchertest.py`（162/162 ok）。
6. **啟動器與編輯器繁體中文化完成**：`tools/editor/` 新增 `zh-tw` 語系（1,353 條 UI 字典、34 條 Bug 修復說明、電影/影集/廣告欄位說明）。
7. **遊戲本體（路線 A：4× 高解析度 `hr-pixel` 中文渲染 + UTF-8）基礎與介面中文化完成**：
   - [tools/zhfont.py](tools/zhfont.py)：從系統 Noto Sans CJK TC 產生 5,517 個 24×24 繁體中文字形至 `build/zh_font.c`。
   - [src/zh.h](src/zh.h)、[src/zh.c](src/zh.c)：實作 UTF-8 解碼、字型前景色偵測、`HrCell` 4×4 子像素繪製與外掛中文語言表載入。
   - [src/ui.c](src/ui.c)、[src/strings.c](src/strings.c)、[src/text_draw.c](src/text_draw.c)、[src/main_loop.c](src/main_loop.c)、[src/fixes.c](src/fixes.c)、[src/seatctx.c](src/seatctx.c)、[runtime/main.c](runtime/main.c)：整合 UTF-8 繪製、中文寬度計算（6px）與自動斷行、`-A z` / `language = chinese` 啟動參數，且中文模式下會自動啟用 `hr-pixel` 4× 高解析度濾鏡以確保字體清晰。
   - [runtime/zh_texts.txt](runtime/zh_texts.txt)：完成全部 425 條系統與介面文字繁體中文化，格式控制碼 100% 校驗通過。
   - `./verify.sh --quick` 驗證通過（59 checkpoints、`difftest` 0 failing functions、`intro`、`settings-test`），且中文模式煙霧測試（`--args z`）順利載入並執行。
8. **啟動器內遊戲語言切換支援中文完成**：
   - [launcher/settingsdoc.go](launcher/settingsdoc.go)、[launcher/settings_defaults.txt](launcher/settings_defaults.txt)、[runtime/settings.c](runtime/settings.c)：加入 `chinese` 至 `game.language` 合法選項與說明註解。
   - [launcher/play.go](launcher/play.go)、[launcher/lobby.go](launcher/lobby.go)、[launcher/server.go](launcher/server.go)：支援傳遞與驗證 `z`（`chinese`）遊戲參數。
   - [tools/editor/launcher.js](tools/editor/launcher.js)、[tools/editor/multiplayer.js](tools/editor/multiplayer.js)、[tools/editor/i18n.js](tools/editor/i18n.js)：單人設定與多人大廳的遊戲語言選單皆新增「繁體中文」（`chinese` / `z`），並將滑鼠模式的 `Free|mouse` 統一翻譯為「自由」。
   - 已更新 `tests/golden/launchertest.json`，`make settings-test`、`cd launcher && go test`（6.707s）與 `tools/launchertest.py`（162/162 ok）皆全部通過。

## 架構決策
- 遊戲本體中文模式（`g_lang_zh`）以英文資源為底層（`g_language = 1`），透過 `host_handle` 註冊模擬記憶體池並覆寫 `g_text(1..429)`，在 `hr_on`（`--filter hr-pixel`）下直接將 24×24 點陣字形合成進 `HrCell`，完全不破壞原版 `.RSC` 檔案及經典模式決定性。
- 建置 `build/zh_font.c` 須使用系統 Python（內建 `Pillow`），執行 `make build/mtv-dec` 時請勿將 `.venv/bin` 置於 `PATH` 最前方；執行 `./verify.sh --quick` 時才需要 `.venv/bin` 中的 `capstone`。

## 待辦事項
- 遊戲資料庫內容（電影、影集、廣告、劇本、新聞故事）的中文翻譯尚未實作（可透過擴充 `src/text_cache.c` 外掛翻譯表或 Mod Pack 進行）。
- 若需讓 Go 啟動器選單直接點選「繁體中文」，需於 `launcher/settingsdoc.go` 與 `tools/editor/launcher.js` 擴充選項並同步更新 Golden 測試期望值；目前可直接使用 `./build/mtv-dec --filter hr-pixel --game run --args z` 或於 `settings.ini` 設定 `language = chinese` 遊玩。
