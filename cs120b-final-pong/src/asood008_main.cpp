// https://youtu.be/FVbtse0TJ58

#include "asood008_timerISR.h"
#include "asood008_helper.h"
#include "asood008_spiAVR.h"
#include "asood008_serialATmega.h"
#include <math.h>
#include "asood008_sprites.h"
// #include "serialATmega.h"


#define NUM_TASKS 7 //TODO: Change to the number of tasks being used


//Task struct for concurrent synchSMs implmentations
typedef struct _task{
	signed 	 char state; 		//Task's current state
	unsigned long period; 		//Task period
	unsigned long elapsedTime; 	//Time elapsed since last task tick
	int (*TickFct)(int); 		//Task tick function
} task;


//TODO: Define Periods for each task
// e.g. const unsined long TASK1_PERIOD = <PERIOD>
const unsigned long Render_Paddles_Period = 1;
const unsigned long Right_P1_Period = 1;
const unsigned long Left_P1_Period = 1;
const unsigned long Right_P2_Period = 1;
const unsigned long Left_P2_Period = 1;
const unsigned long Render_Ball_Period = 1;
const unsigned long Navigation_Period = 1;

const unsigned long GCD_PERIOD = 1;


task tasks[NUM_TASKS]; // declared task array with 5 tasks

enum render_paddles{disp_paddle};
enum right_p1{right_p1_release, right_p1_press};
enum left_p1{left_p1_release, left_p1_press};
enum right_p2{right_p2_release, right_p2_press};
enum left_p2{left_p2_release, left_p2_press};
enum select_button{select_off_release, select_on_press, select_on_release, select_off_press};
enum render_ball{disp_ball};
enum navigation{idle_home, home, idle_game, game, score, idle_winner, winner};


// paddle globals
int p1_x1 = 0, p1_x2= 50, p2_x1 = 0, p2_x2 = 50; 
int p1_y1 = 5, p1_y2 = 10, p2_y1 = 118, p2_y2 = 123; 

// select button globals
bool on = false;
bool homePage = true;
// ball globals
int ball_x1 = 61, ball_x2 = 66, ball_y1 = 61, ball_y2 = 66;
double vx= -1; 
double vy = 1;
int max_angle = M_PI/2-0.01;

// score globals
int p1score = 0, p2score = 0;
bool displayScore = false;

void TimerISR() {
	for ( unsigned int i = 0; i < NUM_TASKS; i++ ) {                   // Iterate through each task in the task array
		if ( tasks[i].elapsedTime == tasks[i].period ) {           // Check if the task is ready to tick
			tasks[i].state = tasks[i].TickFct(tasks[i].state); // Tick and set the next state for this task
			tasks[i].elapsedTime = 0;                          // Reset the elapsed time for the next tick
		}
		tasks[i].elapsedTime += GCD_PERIOD;                        // Increment the elapsed time by GCD_PERIOD
	}
}
/******************************************** Display Functions **********************************/
void displayHomePage(){
  //SetWindowColor(0, 129, 0, 129, 0xFFFF);    

  writeBitmapWelcome(0,32,0,32, welcome1x1);
  writeBitmapWelcome(32,64,0,32, welcome2x1);
  writeBitmapWelcome(32+32,64+32,0,32, welcome3x1);
  writeBitmapWelcome(32+32+32,64+32+32,0,32, welcome4x1);

  // x1 x2 y1 y2
  writeBitmapWelcome(0,32, 32,64, welcome1x2);
  writeBitmapWelcome(0+32,32+32, 32,64, welcome2x2);
  writeBitmapWelcome(0+32+32,32+32+32, 32,64, welcome3x2);
  writeBitmapWelcome(0+32+32+32,32+32+32+32, 32,64, welcome4x2);

  // x1 x2 y1 y2
  // writeBitmapWelcome(0,32, 64,96, welcome1x3);
  SetWindowColor(0,32, 64, 96, 0x8c21);
  SetWindowColor(7,14, 64, 70, 0xFFFF);
  
  writeBitmapWelcome(0+32,32+32,64,96, welcome2x3);
  writeBitmapWelcome(0+32+32,32+32+32, 64,96, welcome3x3);
  writeBitmapWelcome(0+32+32+32,32+32+32+32, 64,96, welcome4x3);

  // x1 x2 y1 y2
  //SetWindowColor(0,32, 96,128, 0x8c0a);
  writeBitmapWelcome(0,32,96,128, welcome1x4);
  writeBitmapWelcome(0+32,32+32,96,128, welcome2x4);
  writeBitmapWelcome(0+32+32,32+32+32, 96,128, welcome3x4);
  writeBitmapWelcome(0+32+32+32,32+32+32+32, 96,128, welcome4x4);


  SetWindowColor(126, 129, 0, 129, 0x8c21);
  SetWindowColor(0, 129, 126, 129, 0x8c21);

}

void displayScores(){
  uint16_t gray = 0xd6da;
  uint16_t yellow = 0x353c;
  
  //SetWindowColor(0, 129, 0, 129, 0xFFFF);

  uint16_t color1, color2, color3; 
  if(p1score == 0){
    color1 = gray;
    color2 = gray;
    color3 = gray;
  }
  else if(p1score == 1){
    color1 = yellow;
    color2 = gray;
    color3 = gray;
  } else if(p1score == 2){
    color1 = yellow;
    color2 = yellow;
    color3 = gray;
  }
  else if(p1score == 3){
    color1 = yellow;
    color2 = yellow;
    color3 = yellow;
  }
  // player 1 score 
  writeBitmap(0,32,0,32, p1score1x1, 0x8c0a, 0xFFFF);
  writeBitmap(0+32,32+32,0,32, p1score2x1, 0x8c0a, 0xFFFF);
  
  SetWindowColor(0,32,0+32,32+32, 0xFFFF); // set background white
  SetWindowColor(0 + 7,32- 7,0+32+ 7, 32+32 -7, color1);
  
  SetWindowColor(0+32 ,32+32,0+32,32+32, 0xFFFF); // set background white
  SetWindowColor(0+32 + 7 ,32+32 - 7,0+32 + 7,32+32 - 7, color2);

  SetWindowColor(0+32+32, 32+32+3, 0+32, 32+32, 0XFFFF); // set background white
  SetWindowColor(0+32+32 + 7,32+32+32 - 7,0+32 + 7,32+32 - 7, color3);

  // writeBitmap(0 + 7,32- 7,0+32+ 7,32-32 -7, p1score1x2, color1, 0xFFFF);
  // writeBitmap(0+32,32+32,0+32,32+32, p1score2x2, color2, 0xFFFF);
  // writeBitmap(0+32+32,32+32+32,0+32,32+32, p1score3x2, color3, 0xFFFF);
SetWindowColor(55,128,0,32, 0XFFFF); // set background white

  if(p2score == 0){
    color1 = gray;
    color2 = gray;
    color3 = gray;
  }
  else if(p2score == 1){
    color1 = yellow;
    color2 = gray;
    color3 = gray;
  } else if(p2score == 2){
    color1 = yellow;
    color2 = yellow;
    color3 = gray;
  }
  else if(p2score == 3){
    color1 = yellow;
    color2 = yellow;
    color3 = yellow;
  }

  // // player 2 score 
  writeBitmap(0,32,0+32+32,32+32+32, p1score1x1, 0x8c0a, 0xFFFF);
  writeBitmap(0+32,32+32,0+32+32,32+32+32, p2score2x2, 0x8c0a, 0xFFFF); // change player 2

  
  SetWindowColor(0,32,96,128, 0xFFFF); // set background white
  SetWindowColor(0+7,32-7,96+7,128-7, color1);
  
  SetWindowColor(32,64,96,128, 0xFFFF); // set background white
  SetWindowColor(32 + 7 ,64 - 7, 96+7,128-7, color2);

  SetWindowColor(64,96,96,128, 0XFFFF); // set background white
  SetWindowColor(64 + 7,96-7,96+7,128-7, color3);
  
  
  // writeBitmap(0,32,0+32+32+32,32+32+32+32, p1score1x2, color1, 0xFFFF);
  // writeBitmap(0+32,32+32,0+32+32+32,32+32+32+32, p1score2x2, color2, 0xFFFF);
  // writeBitmap(0+32+32,32+32+32,0+32+32+32,32+32+32+32, p1score3x2, color3, 0xFFFF);

  //  SetWindowColor(69, 128, 64, 95, 0xFFFF);

  


  SetWindowColor(55,128,60,96, 0XFFFF); // set background white
}

void displayWinner(){
  //SetWindowColor(0, 129, 0, 129, 0x3197);
  if(p1score > p2score){ // player 1 won
    writeBitmap(0,32,48,48+32, p1won1x1, 0x3197, 0xFFFF);
    writeBitmap(0+32,32+32,48,48+32, p1won2x1, 0x3197, 0xFFFF);
    writeBitmap(0+32+32,32+32+32,48,48+32, p1won3x1, 0x3197, 0xFFFF);
    writeBitmap(0+32+32+32,32+32+32+32,48,48+32, p1won4x1, 0x3197, 0xFFFF);

    SetWindowColor(127, 129, 0, 129, 0x3197);
  } else{ // player 2 won
    writeBitmap(0,32,48,48+32, p1won1x1, 0x3197, 0xFFFF);
    writeBitmap(0+32,32+32,48,48+32, p1won2x1, 0x3197, 0xFFFF);
    writeBitmap(0+32+32,32+32+32,48,48+32, p2won3x1, 0x3197, 0xFFFF);
    writeBitmap(0+32+32+32,32+32+32+32,48,48+32, p1won4x1, 0x3197, 0xFFFF);
        
    SetWindowColor(127, 129, 0, 129, 0x3197);
  }
}



/******************************************** Ball Helper Functions **********************************/
void resetBallPosition(){
  // clear ball's current position
  // clear current ball position
  SetWindow(ball_x1, ball_x2, ball_y1, ball_y2);
  FillWindow(ball_x1, ball_x2, ball_y1, ball_y2, 0xFFFF);

  // reset ball to middle of screen
  // ball_x1 = 54;
  // ball_x2 = 60;
  // ball_y1 = 54;
  // ball_y2 = 60;

  ball_x1 = 61, ball_x2 = 66, ball_y1 = 61, ball_y2 = 66;
}

double getNewVelocityAngle(bool top){
  double theta = max_angle;
  
  // distance of ball from center of paddle/paddle midpoint

  if(top){
    double paddleMidpoint = (p1_x1 +25);
    double ballCenter = ball_x1 + (ball_x2 - ball_x1)/2;
    double hitLocation = paddleMidpoint - ballCenter;
    double normalizedHit = hitLocation/25; // bc paddle is 25
    theta = (normalizedHit * max_angle);

  }
  else{
    double paddleMidpoint = (p2_x1 +25);
    double ballCenter = ball_x1 + (ball_x2 - ball_x1)/2;
    double hitLocation = paddleMidpoint - ballCenter;
    double normalizedHit = hitLocation/25; // bc paddle is 25
    theta = (normalizedHit * max_angle);
  }

  return theta;
  
}

void update(double dt){

  // check corner points
  if(ball_x1 == 0 && ball_y1 == 0){
    vx = 1; 
    vy = 1;
      // update x and y for the ball
    ball_x1 += vx*dt;
    ball_x2 = ball_x1+5;

    ball_y1 += vy*dt;
    ball_y2 = ball_y1+5;

    return;
  }
  else if (ball_x1 == 0 && ball_y2 == 128){
    vx = 1;
    vy = -1;
          // update x and y for the ball
    ball_x1 += vx*dt;
    ball_x2 = ball_x1+5;

    ball_y1 += vy*dt;
    ball_y2 = ball_y1+5;

    return;
  }
  else if ( ball_x2 == 128 && ball_y1 == 0){
    vx = -1;
    vy = 1;
          // update x and y for the ball
    ball_x1 += vx*dt;
    ball_x2 = ball_x1+5;

    ball_y1 += vy*dt;
    ball_y2 = ball_y1+5;

    return;
  }
  else if((ball_x2 ==128 && ball_y2 ==128)){
    vx = -1;
    vy = -1;
          // update x and y for the ball
    ball_x1 += vx*dt;
    ball_x2 = ball_x1+5;

    ball_y1 += vy*dt;
    ball_y2 = ball_y1+5;

    return;
  }

  
  if(vy<0){ // moving up
    if(ball_y1 <= 0){
      // flip direction
      vy = -1 *vy;
      vx = -1 * vx;
      // serial_println("Player 2 score");

      p2score += 1;
      displayScore = true;
      on = false;
    }
    // check if it's within the range of the top paddle
     else if ((ball_y1<=10) && (ball_x1 >= p1_x1) && (ball_x2<=p1_x2)){
      // serial_println("HIT TOP");
      double theta = getNewVelocityAngle(1);
      
      vx = sin(theta) * max_angle + 1;
      vy = cos(theta) * max_angle + 1;

      if(ball_x1<=0){
        vy= 1;
        vx = 1;
      }

      // serial_println(vx);
      // serial_println(vy);
    }
  }
  else if (vy >= 0){ // moving down
    if(ball_y2 > 128){
      vy = -1 *vy;
      vx = -1 * vx;
      // serial_println("Player 1 score");
      
      p1score += 1;
      displayScore = true;
      on = false;
    }

    else if ((ball_y2>=118) && (ball_x1 >= p2_x1) && (ball_x2<=p2_x2)){
      // serial_println("HIT BOTTOM");
      double theta = getNewVelocityAngle(0);
      
      vx = sin(theta) * max_angle + 1;
      vy = cos(theta) * max_angle + 1;

      if(ball_x1<=0){
        vy=-1;
        vx = 1;
      }

      vy = -1 *vy;
      vx = -1 * vx;
    }
  }

  
  // update x and y for the ball
  ball_x1 += vx*dt;
  ball_x2 = ball_x1+5;

  ball_y1 += vy*dt;
  ball_y2 = ball_y1+5;

  // if it hits the side
  if(ball_x1 <=0|| ball_x2 >=129){
    vx = -1 * vx; // switch the horizontal direction 
    
    if(ball_x1 <=0){
      if((vx == 0 && vy == 1)){
        vx = 1;
        vy = 1;
      }
      else if(vx == 0 && vy == -1){
        vx = 1;
        vy = 1;
      }
    }
    else if(ball_x2 >=129){
      if((vx == 0 && vy == 1)){
        vx = -1;
        vy = -1;
      }
      else if(vx == 0 && vy == -1){
        vx = -1;
        vy = 1;
      }
    }
    
    // update x and y for the ball
    ball_x1 += (vx*dt);
    ball_x2 = (ball_x1 + 5);

    ball_y1 += (vy*dt);
    ball_y2 = (ball_y1 + 5);
    return;
  }


}
/*****************************************  Tick Functions  *****************************************/
// RENDER PADDLES
int Tick_Render_Paddles(int state){
   if(on){
     // clear left of paddle 1
    SetWindow(0, p1_x1, p1_y1, p1_y2);
    FillWindow(0, p1_x1, p1_y1, p1_y2, 0xFFFF);
    
    // clear right of paddle 1
    SetWindow(p1_x2, 128, p1_y1, p1_y2);
    FillWindow(p1_x2, 128, p1_y1, p1_y2, 0xFFFF);

    // write in paddle 1
    SetWindow(p1_x1, p1_x2, p1_y1, p1_y2);
    FillWindow(p1_x1, p1_x2, p1_y1, p1_y2, 0x8c21);

    // clear left of paddle 2
    SetWindow(0, p2_x1, p2_y1, p2_y2);
    FillWindow(0, p2_x1, p2_y1, p2_y2, 0xFFFF);
    
    // clear right of paddle 2
    SetWindow(p2_x2, 128, p2_y1, p2_y2);
    FillWindow(p2_x2, 128, p2_y1, p2_y2, 0xFFFF);

    // write in paddle
    SetWindow(p2_x1, p2_x2, p2_y1, p2_y2);
    FillWindow(p2_x1, p2_x2, p2_y1, p2_y2, 0x8c21);
    
   }

   if((!on) && homePage){
    // set it to blue
      // clear left of paddle 1
    SetWindow(0, 128, 0, 15);
    FillWindow(0, 128, 0, 15, 0x8c21);
    
    SetWindow(0, 128, 115, 128);
    FillWindow(0, 128, 115, 128, 0x8c21);
   }
  return state;
}

// RENDER BALL 
int Tick_Ball_Render(int state){
  if(!on){ // keep it in the center if it's off
    resetBallPosition();
    return state;
  }

  // clear ball current position
  SetWindow(ball_x1, ball_x2, ball_y1, ball_y2);
  FillWindow(ball_x1, ball_x2, ball_y1, ball_y2, 0xFFFF);

  // update ball position
  update(1);

  // disp new ball position
  SetWindow(ball_x1, ball_x2, ball_y1, ball_y2);
  FillWindow(ball_x1, ball_x2, ball_y1, ball_y2, 0x1a7a);

  return state;
}

// PLAYER  CONTROLS (LEFT/RIGHT)
int Tick_Right_P1(int state){
  // actions
  switch(state){
    case right_p1_release:
      if(!GetBit(PINC, 1)){
        state = right_p1_release;
      }
      else {
        state = right_p1_press;
      }
      break;
    case right_p1_press:
      if(!GetBit(PINC, 1)){
        state = right_p1_release;
      }
      else {
        state = right_p1_press;
      }
      break;
    default:
      break;
  }

  // transitions
  switch(state){
    case right_p1_release:
      break;
    case right_p1_press:
      if(p1_x2 < 128){
        p1_x1 +=1;
        p1_x2 +=1;
      }
      break;
    default:
      break;
  }

  return state;
}

int Tick_Left_P1(int state){
  //int press = GetBit(PINC, 0);
  //serial_println(press);
  switch(state){
    case left_p1_release:
     if(!GetBit(PINC, 0)){
        state = left_p1_release;
      }
      else {
        state = left_p1_press;
      }
      break;
    case left_p1_press:
      if(!GetBit(PINC, 0)){
        state = left_p1_release;
      }
      else {
        state = left_p1_press;
      }
      break;
    default:
      break;
  }
  switch(state){
    case left_p1_release:
      break;
    case left_p1_press:
      if(p1_x1 > 0){
        p1_x1 -= 1;
        p1_x2 -=1;
      }
      break;
    default:
      break;
  }

  return state;
}

int Tick_Right_P2(int state){
  // actions
  switch(state){
    case right_p2_release:
      if(!GetBit(PINC, 3)){
        state = right_p2_release;
      }
      else {
        state = right_p2_press;
      }
      break;
    case right_p2_press:
      if(!GetBit(PINC, 3)){
        state = right_p2_release;
      }
      else {
        state = right_p2_press;
      }
      break;
    default:
      break;
  }

  // transitions
  switch(state){
    case right_p2_release:
      break;
    case right_p2_press:
      if(p2_x2 < 128){
        p2_x1 +=1;
        p2_x2 +=1;
      }
      break;
    default:
      break;
  }

  return state;
}

int Tick_Left_P2(int state){
  //int press = GetBit(PINC, 0);
  //serial_println(press);
  switch(state){
    case left_p2_release:
     if(!GetBit(PINC, 2)){
        state = left_p2_release;
      }
      else {
        state = left_p2_press;
      }
      break;
    case left_p2_press:
      if(!GetBit(PINC, 2)){
        state = left_p2_release;
      }
      else {
        state = left_p2_press;
      }
      break;
    default:
      break;
  }
  switch(state){
    case left_p2_release:
      break;
    case left_p2_press:
      if(p2_x1 > 0){
        p2_x1 -= 1;
        p2_x2 -=1;
      }
      break;
    default:
      break;
  }

  return state;
}

int Tick_Navigation(int state){
  bool press = GetBit(PINC, 4);
  switch(state){
    case idle_home:
      if(press){
        SetWindowColor(0, 128, 0, 128, 0xFFFF);
        state = idle_home;
      }
      else{
        p1score =0;
        p2score = 0;
        state = home;
        homePage = true;
        displayHomePage();
        on = true;
      }
      break;
    case home:
      if(!press){
        state = home;
        on = false;
      }
      else{
        homePage = false;
        state = idle_game;
      }
      break;
    case idle_game:
      if(press){
        state = idle_game;
      }
      else{
        SetWindowColor(0, 128, 0, 128, 0xFFFF);
        state = game;
        displayScore = false;
        on= true;
      }
      break;
    case game:
      if(!displayScore){
        state = game;
      }
      else{
        on = false;
        SetWindowColor(0, 128, 0, 128, 0xFFFF);
        displayScores();
        state = score;
        
      }
      break;
    case score:
      if(press){
        if((p1score!=3 ) && (p2score !=3)){
          state = idle_game;
        }
        else{
          on = false;
          
          state = idle_winner;
        }
      }
      else{
        state = score;
      }
      break;
    case idle_winner:
      if(press){
        state = idle_winner;
      }
      else{
        //SetWindowColor(0, 128, 0, 128, 0xFFFF);
        SetWindowColor(0, 128, 0, 128, 0x3197);
        displayWinner();
        state = winner;
      }
      break;
    case winner:
      if(!press){
        state = winner;
      }
      else{
        // SetWindowColor(0, 128, 0, 128, 0xFFFF);
        state = idle_home;
        displayScore = false;
        on = false;
      }
      break;
  }

  switch(state){
    case idle_home:
      break;
    case home:
      //SetWindowColor(0,128, 0,128, 0xffff);
      
      break;
    case idle_game:
      break;
    case game:
      break;
    case score:
      //displayScores();
      break;
    case idle_winner:
      break;
    case winner:
     // displayWinner();
      break;
  }


  return state;
}
/*****************************************  MAIN  *****************************************/
int main(void) {
    //TODO: initialize all your inputs and ouputs

    // serial_init(9600);
    DDRB = 0xFF; // output: screen 
    PORTB = 0x00; 


    DDRC = 0x00; // input: buttons
    PORTC  = 0xFF;

    DDRD = 0xFF; // output: leds and sound
    PORTD  = 0x00;

    PORTD = SetBit(PORTD, 2, 1);
    //TODO: Initialize the buzzer timer/pwm(timer0)

    TCCR0A |= (1 << COM0A1);// use Channel A
    TCCR0A |= (1 << WGM01) | (1 << WGM00);// set fast PWM Mode

    ICR1 = 39999; //20ms pwm period

    //OCR1A = ICR1*0.05 /* set your value here */ ;
    OCR0A = 128;

    // init for LCD screen
    SPI_INIT();
    HardwareReset();
    ST7735_init();

    // init tasks
    unsigned char i=0;
    tasks[i].state = disp_paddle;
    tasks[i].period = Render_Paddles_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Render_Paddles;
    ++i;
    tasks[i].state = right_p1_release;
    tasks[i].period = Right_P1_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Right_P1;
    ++i;
    tasks[i].state = left_p1_release;
    tasks[i].period = Left_P1_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Left_P1;
    ++i;
    tasks[i].state = right_p2_release;
    tasks[i].period = Right_P2_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Right_P2;
    ++i;
    tasks[i].state = left_p2_release;
    tasks[i].period = Left_P2_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Left_P2;
    ++i;
    tasks[i].state = disp_ball;
    tasks[i].period = Render_Ball_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Ball_Render;
    ++i;
    tasks[i].state = home;
    tasks[i].period = Navigation_Period;
    tasks[i].elapsedTime = tasks[i].period;
    tasks[i].TickFct = &Tick_Navigation;

  SetWindowColor(0, 129, 0, 129, 0xFFFF);    
  displayHomePage();
  TimerSet(GCD_PERIOD);
  TimerOn();

    
    while (1) {
    }

    return 0;
}