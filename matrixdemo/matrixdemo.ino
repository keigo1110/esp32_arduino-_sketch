//マトリクスLED ピン順列
int anode[8]   = { 15, 4, 5, 11, 7, 12, 17, 18 };
int cathode[8] = { 10, 16, 9, 14, 2, 8, 3, 6 };
 
void setup()
{
  //ピンの初期化
  for ( int i = 0; i < 8; ++i )
  {
    pinMode( anode[i], OUTPUT );
    digitalWrite( anode[i], LOW );
  }
  for ( int i = 0; i < 8; ++i )
  {
    pinMode( cathode[i], OUTPUT );
    digitalWrite( cathode[i], HIGH );
  }
}
 
boolean matrix[8][8] = {
  { 0, 1, 1, 1, 1, 0, 0, 0 },
  { 0, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 1, 1, 0, 1, 1, 1, 0 },
  { 0, 1, 1, 0, 0, 1, 1, 0 },
  { 0, 1, 1, 0, 0, 1, 1, 0 },
  { 0, 1, 1, 0, 1, 1, 1, 0 },
  { 0, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 1, 1, 1, 1, 0, 0, 0 }
};
 
void loop()
{
  // 文字データの出力処理
  for ( int i = 0; i < 8; i++ )
  {
    digitalWrite( cathode[i], LOW );
    for ( int j = 0; j < 8; j++ )
    {
      digitalWrite( anode[j], matrix[i][j] );
    }
    //delay(50);
    for ( int j = 0; j < 8; j++ )
    {
      digitalWrite( anode[j], LOW ); 
    }
    digitalWrite( cathode[i], HIGH );
  }
}