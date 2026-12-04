# Python 虛擬環境套件說明 (`.venv`)

本專案使用 `uv` 建立獨立的 Python 虛擬環境（含 `--seed` 以提供 `pip`），用於執行反組譯、程式碼生成及自動化驗證腳本。

## 建立與啟用方式

```sh
~/.local/bin/uv venv --seed .venv
source .venv/bin/activate
```

## 已安裝套件清單

| 套件名稱 | 版本 | 用途說明 | 安裝指令 |
| :--- | :--- | :--- | :--- |
| `pip` | `26.3` | 套件管理工具（`--seed` 內建） | `uv venv --seed .venv` |
| `capstone` | `5.0.9` | x86 反組譯引擎（供 `tools/lift.py`、`tools/decomp.py` 使用） | `.venv/bin/pip install capstone` |

> **備註**：`tools/zhfont.py` 生成中文字庫時使用系統 Python（`/usr/bin/python3`）內建之 `Pillow`（`12.3.0`），因此未額外安裝至 `.venv`。執行 `make build/mtv-dec` 時請維持預設系統 `python3`；執行 `make setup` 或 `./verify.sh` 時才需將 `.venv/bin` 加入 `PATH`。
