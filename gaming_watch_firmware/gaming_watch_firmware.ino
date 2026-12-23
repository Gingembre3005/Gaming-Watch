#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


//screen stuff
#define  screenWidth 128
#define  screenHeight 64
#define  oledReset -1
#define  oledAddress 0x3c

#define BUTTON_UP 2
#define BUTTON_DOWN 3
#define BUTTON_SELECT 4

int selection = 0;
int resetmenu = 1;
int gameMode = 0;
int gameOver = 0;

int threshold_calibrated = 50; //calibrate with you board/pad

//Pong variables
int ballX = 64;
int ballY = 32; 

int ballSpeedX = 1;
int ballSpeedY = 1;

float playerY = 25;
float botY = 25;

Adafruit_SSD1306 screen(
  screenWidth,
  screenHeight,
  &Wire,
  oledReset
);

int interpret(int GPIO){ 
 return digitalRead(GPIO) == LOW ? 1 :0;

}

void DrawMenu(int VSelect){
screen.clearDisplay();
screen.setTextColor(SSD1306_WHITE);
screen.setTextSize(1);

screen.setCursor(0,0);
screen.println("Menu");

if (VSelect == 1){
  screen.drawRect(0,17 ,35,12,SSD1306_WHITE);
};

screen.setCursor(0,20);
screen.println("  Pong");

screen.setCursor(0,35);
screen.println("  Made by: Gingembre");

screen.display();
};

void scrollmenu(){
  if(resetmenu == 1){
    if(interpret(BUTTON_UP) == 1){
      selection += 1;
      resetmenu = 0;
    };
    if(interpret(BUTTON_DOWN) == 1){
      selection -= 1;
      resetmenu = 0;
    };
  };
  if(resetmenu == 0 && interpret(BUTTON_UP) == 0 && interpret(BUTTON_DOWN) ==0){
    resetmenu =1;
  };
  if (selection > 1){
    selection = 1;

  };
  if (selection < 0){
    selection = 0;
  };
};

void MenuSelect(){

  if (selection == 1 && interpret(BUTTON_SELECT) == 1){
    gameMode = 1;
  };

};

void PongBot(){
  if (botY < ballY){
    botY += 0.5;
  }

  if (botY > ballY) {

    botY -= 0.5;
  }

  if (botY < 7.5){
    botY = 7.5;
  };

  if (botY > 56.5){
    botY = 56.5;
  };
};

void PongPlayer(){

  if (interpret(BUTTON_UP) == 1) {
    playerY -= 1;
  };

  if (interpret(BUTTON_DOWN) == 1){
    playerY += 1;
  };

  if (playerY < 7.5){
    playerY = 7.5;
  };

  if (playerY > 56.5){
    playerY = 56.5;
  };
};

void Pong(){
screen.clearDisplay();

if (gameOver == 1){

  screen.setTextSize(1);
  screen.setCursor(30,25);
  screen.println("You lost!");

  screen.setCursor(20,40);
  screen.println("Touch to return");

  screen.display();

  if (interpret(BUTTON_SELECT) == 1){

    gameMode = 0;
    gameOver=0;

    ballX = 64;
    ballY = 32;

    ballSpeedX = 1;
    ballSpeedY = 1;

    playerY = 25;
    botY = 25;
  }
  return;
}

if (gameOver == 2){

  screen.setTextSize(1);
  screen.setCursor(30,25);
  screen.println("You won!");

  screen.setCursor(20,40);
  screen.println("Touch to return");

  screen.display();

  if (interpret(BUTTON_SELECT) == 1){
    gameMode = 0;
    gameOver = 0;

    ballX = 64;
    ballY = 32;

    ballSpeedX = 1;
    ballSpeedY = 1;

    playerY = 25;
    botY = 25;

  }
  return;
}

PongPlayer();
PongBot();

ballX += ballSpeedX;
ballY += ballSpeedY;

if ( ballY >= 61){
  ballY = 61;
 ballSpeedY = -abs(ballSpeedY);
};

if (ballY <= 0 ){
  ballY = 0;
  ballSpeedY = abs(ballSpeedY);
};

if (ballSpeedX < 0 && ballX <= 7 && ballX +3 >=4 && (playerY-7.5)<=ballY +3  && ballY<=(playerY+7.5) ){
  ballSpeedX = abs(ballSpeedX); 
}else if (ballX <= 0){
  gameOver = 1;
};

if (ballSpeedX > 0 && ballX +3 >= 120 && ballX <= 123 && (botY-7.5)<=ballY+3 && ballY<=(botY+7.5)){
  ballSpeedX = -abs(ballSpeedX);

}else if (ballX >= 125){
  gameOver = 2;
};

screen.fillRect(ballX, ballY, 3,3,SSD1306_WHITE);

screen.fillRect(4, playerY-7.5,4,15, SSD1306_WHITE);
screen.fillRect(120 , botY-7.5, 4,15, SSD1306_WHITE);

screen.display();
delay(20);
}



void setup(){

  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);
  pinMode(BUTTON_SELECT, INPUT_PULLUP);

  Wire.begin(6,7);
  screen.begin(SSD1306_SWITCHCAPVCC, oledAddress);

  DrawMenu(0);


}

void loop(){

if (gameMode == 0){
scrollmenu();
MenuSelect();
DrawMenu(selection);
};

if (gameMode == 1){
  Pong();
}



}


