M5Core Basic testproject
=====================

# 概要
機能確認を兼ねたテストプログラム

対応
Core Basic (4MB版)
Core Basic2 (v2 16MB版)
Fire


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


