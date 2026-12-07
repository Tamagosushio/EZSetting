# EZSetting
![ezsetting](ezsetting.gif)

## Overview
EZSettingは、ターミナル上で動作するJSONファイルエディタです。  
FTXUIを使用しており、直感的なTUIでJSONファイルを閲覧・編集できます。  

## Futures
- TUIベース: マウスを使わずにキーボードだけで快適に操作可能。
- ツリー構造表示: JSONの階層構造をツリー形式で表示し、直感的にナビゲートできます。
- パンくずリスト: 現在の階層位置を常に表示します。
- 編集機能:
    - 値の編集
    - キー/値の追加
    - キー/値の削除
    - キー名の変更
    - 配列要素の追加・削除
- Undo/Redo: 操作の取り消しとやり直しが可能です。
- 検索機能: JSON内の要素を検索できます。

## Requirements
- C++20以上
- CMake 3.22以上
- FTXUI（CMakeの`FetchContent`により自動取得）
- nlohmann/json（CMakeの`FetchContent`により自動取得）

## Installation
[GitHub Releases](https://github.com/Tamagosushio/EZSetting/releases)から、各OS向けのビルド済みバイナリをダウンロードできます。

- Linux: `ezsetting-vX.Y.Z-linux-x64.tar.gz` を展開して `./ezsetting` を実行してください。
- Windows: `ezsetting-vX.Y.Z-windows-x64.zip` を展開して `ezsetting.exe` を実行してください。

## Build
ソースコードからビルドする場合は、以下を実行してください（Linux / Windows 共通）。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

ビルド成果物は以下に生成されます。
- Linux: `build/ezsetting`
- Windows (Visual Studio): `build/Release/ezsetting.exe`

## Usage
```bash
./ezsetting <filename.json>
```
例:
```bash
./ezsetting sample.json
```

## Operation

### Navigation
| Key | Action |
| :--- | :--- |
| `↑` / `k` | 上に移動 |
| `↓` / `j` | 下に移動 |
| `←` / `h` | 左に移動 |
| `→` / `l` | 右に移動 / 値を編集 |
| `Enter` | 子階層へ入る / 値を確定 |

### Action
| Key | Action |
| :--- | :--- |
| `a` | アイテムの追加 |
| `d` | アイテムの削除 |
| `r` | キー名の変更 |
| `/` | 検索 |
| `z` | Undo |
| `y` | Redo |
| `?` | ヘルプ表示 |
| `q` | 終了 |
| `Esc` | モーダルを閉じる / キャンセル |

## CI / Release
GitHub Actions により、Linux および Windows でのビルド検証とリリースを自動化しています。

- CI (`.github/workflows/ci.yml`): `main` への push および PR 作成時に、各 OS で Release ビルドと簡易起動確認を実行します。
- Release (`.github/workflows/release.yml`): `v*` 形式のバージョンタグを push すると、各 OS 向けのバイナリをアーカイブ化し、`SHA256SUMS.txt` とあわせて GitHub Releases に自動公開します。

```bash
git tag v1.0.0
git push origin v1.0.0
```

## License
[MIT License](LICENSE)
