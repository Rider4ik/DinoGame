#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

char dino = '$';
char enemy1 = '%';
char del = ' ';

int coin = 0;
int player_y  = 1;
int enemy_x = 14;
int enemy_y = 1;
int jumpSpeed;

bool jumping;



void drawGame()
{
  lcd.clear();
  lcd.setCursor(1,player_y);
  lcd.print(dino);
  lcd.setCursor(enemy_x,enemy_y);
  lcd.print(enemy1);
    
}

void jump()
{
   if (digitalRead(13) == HIGH && !jumping) {
    jumping = true;
    player_y = 0;
    jumpSpeed = -3;
  }

  if (jumping) {
    jumpSpeed++;
    if (jumpSpeed > 2)
    {
      jumping = false;
      player_y = 1;
    }
  }
    
}

void spawn()
{
  int randpos = random(0,2);
  enemy_x = 14;
  if(randpos == 1)
  {
    enemy_y = 0;
  }
  else
  {
    enemy_y = 1;  
  }
}
void move_enemy()
{
  for(int i = 14; i >= 0; i--)
  {
    enemy_x = i;

    drawGame();
    jump();

    if(gameOver())
    {
      lcd.clear();
      lcd.setCursor(3,0);
      lcd.print("GAME OVER");
      delay(5000);
      return;
    }

    delay(150);
  }

  spawn();
}
void setup()
{
  Serial.begin(9600);
  pinMode(13,INPUT);
  lcd.init();
  lcd.backlight();
  
}
bool gameOver()
{
  if(enemy_x == 1 && enemy_y == player_y )
  {
     return true;
  }
   return false;
}

void loop()
{
  if(gameOver() == true)
  {
    lcd.clear();
    lcd.setCursor(3,0);
    lcd.print("GAME OVER");
    delay(5000);
    enemy_x = 14;
     
  }
  else
  {
  spawn();
  move_enemy();
  }
  
}