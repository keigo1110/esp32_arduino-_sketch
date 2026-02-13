//#ESP32-PC間通信用プログラム(ESP32側)
//ライブラリのインクルード
#include <WiFi.h>   //wifi
#include <Servo.h>  //サーボ

const char* ssid = "roboken1";      //ネットワークのSSID
const char* password = "roboken1";  //ネットワークのパスワード

const IPAddress ip(192, 168, 0, 129);      //固定IPアドレスの設定
const IPAddress subnet(255, 255, 255, 0);  //サブネットマスクの設定

WiFiServer server(5000);  //ポート番号5000でサーバーとして使用する

Servo myservo;  //Servoオブジェクトを作成

void setup() {
  myservo.attach(13);  //13番ピンにサーボ制御線（オレンジ）を接続

  Serial.begin(115200);  //ビットレート115200でシリアル通信を開始

  WiFi.begin(ssid, password);  //アクセスポイントに接続

  if (!WiFi.config(ip, ip, subnet)) {
    Serial.println("Failed to configure!");
  }

  //接続が完了したら以下の内容を表示
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());  //自身のIPアドレスを表示

  server.begin();  //サーバー開始
}

int value = 0;

void loop() {
  WiFiClient client = server.available();  //サーバーに接続され、読み取り可能なデータがあるクライアントを取得

  if (client) {  //クライアントの情報が取得出来た場合（クライアントに対しサーバーが開かれている場合）
    Serial.println(value + "first");
    if (value == 0) {
      myservo.write(180);  //180度へ回転
      delay(1000);
      Serial.println("180");
      value = 1;
      Serial.println(value + "second");
    } else {
      myservo.write(0);  //元に戻る
      delay(1000);
      Serial.println("0");
      value = 0;
      Serial.println(value + "third");
    }
    //動いたことの確認
    client.stop();                //サーバーとの接続を切断
    Serial.println("Client Disconnected.");
  }

  delay(1000);
  if (value == 1) {
    myservo.write(0);  //元に戻る
    delay(1000);
    Serial.println("0");
    value = 0;
    Serial.println("re");
    Serial.println(value + "forth");
  }

}
