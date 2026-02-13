// ESP32-C6 (Arduino) + Adafruit_BNO08x を使った最小サンプル (I2C)
#include <Wire.h>
#include <Adafruit_BNO08x.h>

// 必要ならここで使用する SDA / SCL を指定（実際のピン番号に置き換えてください）
const int SDA_PIN = 21; // 例: 21
const int SCL_PIN = 22; // 例: 22

// I2C モードで使う場合、RESET は -1
#define BNO08X_RESET -1
Adafruit_BNO08x bno08x(BNO08X_RESET);
sh2_SensorValue_t sensorValue;

void setup() {
  Serial.begin(115200);
  // ESP32 の Wire を希望ピンで初期化
  Wire.begin(SDA_PIN, SCL_PIN);   // SDA, SCL の順
  delay(100);

  Serial.println("BNO08x initialize...");
  if (!bno08x.begin_I2C()) {
    Serial.println("Failed to find BNO08x (I2C).");
    while (1) delay(10);
  }
  Serial.println("BNO08x found!");

  // 取得したいレポートを有効にする（例：ゲーム回転ベクタ）
  if (!bno08x.enableReport(SH2_GAME_ROTATION_VECTOR)) {
    Serial.println("enableReport failed");
  }
}

void loop() {
  // イベントをポーリングして quaternion を取得する例
  if (!bno08x.getSensorEvent(&sensorValue)) {
    // データなし
    delay(5);
    return;
  }

  if (sensorValue.sensorId == SH2_GAME_ROTATION_VECTOR) {
    Serial.print("quat r: "); Serial.print(sensorValue.un.gameRotationVector.real, 6);
    Serial.print(" i: ");    Serial.print(sensorValue.un.gameRotationVector.i, 6);
    Serial.print(" j: ");    Serial.print(sensorValue.un.gameRotationVector.j, 6);
    Serial.print(" k: ");    Serial.println(sensorValue.un.gameRotationVector.k, 6);
  }
  delay(10);
}