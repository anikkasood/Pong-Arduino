# Demo Video: 
https://youtu.be/VzBlfwI7OvI?si=1bhkrUnGxAgZD-n8

# Project Overview - Ping Pong
**Anika Sood** **December 11, 2024**

---

## Introduction
For this project, I implemented the game Pong. This is a two-player game where each player controls a paddle. One paddle is at the top of the screen, and the other paddle is at the bottom of the screen. Each player will use their paddle to ‘pass’ a ball (represented by a dot) back and forth with each other. They can move their paddle left and right, and the goal is to prevent the ball from hitting the wall on their side. If the ball hits a paddle, it will bounce off and move in the opposite direction that it was originally traveling in. Similarly, if the ball hits the side walls, it will bounce inwards and continue in the direction (up/down) that it was originally traveling. A player scores a point when the ball hits the wall opposite from their paddle. The player that reaches 3 points first will win the game. After a point is scored, both player's scores will be displayed on the screen. The main functionalities of this game were successfully implemented in my submission.

## Build-upons
**Fully implemented:**
1. ST7735 LED Screen
2. Custom Sprite
3. 2 Player Game

## User Guide
This is the interface of my system:

![Interface](./images/interface.png)
![Game](./images/game.png)
![paddles1](./images/paddles1.png)
![paddles2](./images/paddles2.png)
![Score](./images/score.png)
![End](./images/end.png)

The user will see all components of the game on the ST7735 LED screen. The application will begin on a welcome page (as seen above), and when the user clicks the rightmost button, the interface will continue to the game screen. This rightmost button can be used to continue between screens at different points during the game. For example, this button starts the game and acts as a “continue” button for when the score or the winner is being displayed.

To control the paddles, the users can use the buttons to the left and the right of the ST7735 LED screen.

* **Player 1 (the top paddle):** Will use the two buttons on the left of the screen. Out of these two buttons, the left one will move the top paddle to the left and the right one will move the top paddle to the right.
* **Player 2 (the bottom paddle):** Will use the two buttons on the right of the screen. Out of these two, the left one will move the bottom paddle to the left and the right one will move the bottom paddle to the right.

The players will see their scores after each point is earned. A point is indicated by a yellow box. The first player to reach three points will win the game.

Once a player wins, the continue button will take the users to a screen that says which player won. Pressing the continue (rightmost) button again will reset all scores and navigate the user to the home page.

## Hardware Components Used
* **Computing:** ATmega328, Elegoo UNO R3
* **Input:** 5 buttons (2 per player to move left/right, 1 for continue)
* **Output:** HiLetgo ST7735 LED screen

## Software Libraries Used
* **avr/pgmspace.h:** I defined my bitmaps with PROGMEM, which is a functionality provided by avr/pgmspace.h. This allowed me to store them on flash, rather than ram, which helped me to store all of my sprites. Without this, I was unable to store my sprites due to memory limitations.
* **math.h:** I mainly used this library for the sin and cos functions, which allowed me to create the ball’s movement and find the accurate paths for the ball, based on which angle it hit the paddle at.
* **timerISR.h:** I used this provided helper file to assist with the timer for the concurrent state machines for this project.
* **helper.h:** This file provides functions like findGCD (used for the system period), GetBit, and SetBit (for reading/writing to certain ports).
* **spiAVR.h:** I used this library to display things to the ST7735 screen. In this header file, I created functions for initializing the display, filling the screen, and outputting a bitmap.
* **serialATmega.h:** I used this library to print outputs to the console for debugging. Everything related to this library is commented out for my submission.
* **sprites.h:** In this file, I created bitmaps for all of the sprites on my screen. Each bitmap was 32x32, and stored to progmem.

---

## Wiring Diagram
![Wiring Diagram](./images/wiring_diagram.png)
![Wiring](./images/wiring.png)
## Task Diagram
![Task Diagram](./images/task_diagram.png)

## SynchSM Diagrams
![SynchSM Diagram](./images/sm1.png)
![SynchSM Diagram](./images/sm2.png)
![SynchSM Diagram](./images/sm3.png)
