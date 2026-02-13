#include <TFT.h>  // Hardware-specific library
#include <SPI.h>

#define CS 10
#define DC 9
#define RESET 8

// pin definition for the Leonardo
// #define CS   7
// #define DC   0
// #define RESET  1

TFT myScreen = TFT(CS, DC, RESET);

// initial position of the point is the middle of the screen
// initial position of the point is the middle of the screen
int xPos = 80;
int yPos = 64;

// direction and speed
int xDir = 1;
int yDir = 1;

// variables to keep track of the point's location
int xPrev = xPos;
int yPrev = yPos;

void setup() {

  myScreen.begin();

  myScreen.background(0, 0, 0);  // clear the screen
}

void loop() {
  myScreen.noStroke();  // 次の長方形には線を描かない
  myScreen.fill(255, 255, 255);  // 白色の塗りつぶしを設定
  myScreen.rect(20, 20, myScreen.width(), 10);  // 画面を横断する長方形を描画
  delay(1000);  // 1秒待機

}


//myScreen.width()