CARDPuter Basic testproject
=============================

# 概要
Cardputer v1 の機能確認を兼ねたテストプログラム
機能が利用できるかを確認しているもの


## 対応
cardputer

## 参考 boiler plate
LVGLを利用するにあたって参考にした初期設定
https://github.com/0xxon/LVGL-PlatformIO-Example

# ATOMS3Rの仕様
https://docs.m5stack.com/ja/core/AtomS3R

LCD画面size 128x128
8MBytes Flash
8MBytes psram
BMI270 + BMM150 
IR send

# flash partitions
https://github.com/espressif/arduino-esp32/tree/master/tools/partitions

# 利用ライブラリ
m5unified
lvgl
sqlite3esp32
ticker

# 検証項目
FLASHRAM
littlefs
IR
PSRAM
LVGL
WIFI
HTTP(S)
NTP RTC
BUTTON
Display
Sqlite3
Ticker


