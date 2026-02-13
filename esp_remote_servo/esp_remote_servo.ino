//#ESP32-PC間通信用プログラム(ESP32側)
//ライブラリのインクルード
#include <WiFi.h> //wifi
#include <Servo.h> //サーボ

const char* ssid     = "roboken1";//ネットワークのSSID
const char* password = "roboken1";//ネットワークのパスワード

const IPAddress ip(192,168,0,129);//固定IPアドレスの設定
const IPAddress subnet(255,255,255,0);//サブネットマスクの設定

WiFiServer server(5000);//ポート番号5000でサーバーとして使用する

String message;
String oneLetter;
Servo myservo; //Servoオブジェクトを作成

void setup() {
  myservo.attach(13); //13番ピンにサーボ制御線（オレンジ）を接続

  Serial.begin(115200);//ビットレート115200でシリアル通信を開始

  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);//アクセスポイントに接続

  if (!WiFi.config(ip, ip, subnet)){
    Serial.println("Failed to configure!");
  }

  while (WiFi.status() != WL_CONNECTED) {//接続が完了しない場合"・"を打って待機
    delay(500);
    Serial.print(".\n");
  }

  //接続が完了したら以下の内容を表示
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());//自身のIPアドレスを表示
    
  server.begin();//サーバー開始
}

void loop(){
  WiFiClient client = server.available();//サーバーに接続され、読み取り可能なデータがあるクライアントを取得
  if (client) {//クライアントの情報が取得出来た場合（クライアントに対しサーバーが開かれている場合）
    Serial.println("New Client."); //外部からの問い合わせの確認
    String currentLine = "";//クライアントから得たデータを格納するための文字列を用意

    while (client.connected()) {            // client.connected()は接続時True,切断時Falth

      if (client.available()) {             // client.available()は読み込み可能なバイト数(接続先のサーバーによってクライアントに書き込まれたデータの量)を返す

        char c = client.read();  //クライアントから送信されたデータを1バイトだけ読み取る

        if (c == '\n') {                    // 読み取った文字が改行コード(/n)だった場合
          //サーボ動かす
          myservo.write(180); //180度へ回転
          delay(1000);
          Serial.println("180");
          myservo.write(0); //元に戻る
          delay(1000);
          Serial.println("0");

          //動いたことの確認
          Serial.print("クライアントからのメッセージ: ");
          Serial.println(currentLine);//改行コードまでのメッセージを出力
          message = "by server";
          client.print(message);//クライアントへメッセージを送信
          client.stop();//サーバーとの接続を切断
          Serial.println("Client Disconnected.");
        } else if (c != '\r') {  // 受け取った文字が改行コードではない場合（普通の文字の場合）
          currentLine += c;      //変数currentLineに受け取った文字を追加する
        }
      }
    }
  }
}