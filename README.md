# Arduino Sketches

ESP32 やArduino を使った各種スケッチ集です。

## 📁 スケッチ一覧

| スケッチ名 | 対象ボード | 概要 |
|---|---|---|
| **ARmarker_display** | ESP32 | BNO08x IMU センサ (I2C) からゲーム回転ベクタ (Quaternion) を取得し、シリアル出力する |
| **esp_servo** | ESP32 | サーボモーターを180°⇔0°で繰り返し動作させる基本サンプル |
| **esp_remote_servo** | ESP32 | WiFi 経由で PC からメッセージを受信し、サーボモーターを駆動する（TCPサーバー方式） |
| **esp_remote_servo2** | ESP32 | `esp_remote_servo` の改良版。接続トリガーでサーボを動かし、自動で元の位置に戻る |
| **wifi_connect** | ESP32 | ESP32 を WiFi に接続し、TCP サーバーとして PC とメッセージを送受信する |
| **lcd_image** | Arduino (UNO等) | SD カードから BMP 画像を読み込み、ST7735 TFT ディスプレイに表示する |
| **lcddemo** | Arduino (UNO等) | TFT ディスプレイに長方形を描画するデモ |
| **matrixdemo** | Arduino (UNO等) | 8×8 マトリクス LED にパターン（文字 "B"）を表示するデモ |

## 🔧 必要なライブラリ

以下のライブラリを Arduino IDE のライブラリマネージャからインストールしてください：

- **Adafruit BNO08x** — `ARmarker_display` で使用
- **Servo / ESP32Servo** — `esp_servo`, `esp_remote_servo`, `esp_remote_servo2` で使用
- **WiFi** (ESP32 標準) — `wifi_connect`, `esp_remote_servo`, `esp_remote_servo2` で使用
- **Adafruit ST7735** — `lcd_image` で使用
- **SD** — `lcd_image` で使用
- **TFT** — `lcddemo` で使用

## 🚀 使い方

1. このリポジトリをクローンする
   ```bash
   git clone https://github.com/<your-username>/Arduino.git
   ```
2. Arduino IDE でスケッチを開く
3. 必要なライブラリをインストールする（上記参照）
4. 対象ボードを選択してアップロードする

## ⚠️ 注意事項

- `esp_remote_servo` / `esp_remote_servo2` / `wifi_connect` のWiFi設定（SSID・パスワード・IPアドレス）は、ご自身の環境に合わせて書き換えてください
- `lcd_image` では SD カードに BMP 画像ファイルを配置する必要があります
