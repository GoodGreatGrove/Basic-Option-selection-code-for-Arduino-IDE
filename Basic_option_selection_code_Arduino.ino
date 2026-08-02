
#include <LiquidCrystal.h>
LiquidCrystal LCD(8,9,4,5,6,7);// each parameter corresponds to a connection between LCD port and Arduino, see next line.
//pin 8 -> RS, pin 9-> E, pin 4->D4, 5->D5, 6->D6, 7->D7
const int button_pin = 2;//connect your button to pin 2
const int Potentio = A0; //The potentiometer I used has 3 pin connections, the leftmost pin goes into GND, the rightmost goes into 5V, and the middle pin goes into A0 on the arduino
const String initial_prompt = "Select an Option!";
const String initial_op1 = "Opt 1";
const String initial_op2 = "Opt 2";
void setup() {
  // Materials needed 16x2 LCD, Bread board, arduino, male to male wires, button, potentiometer
  // LCD connection: VDD to 5v(arduino), VSS to GND, RS(Register Select) to pin 9, RW (Read/Write) to GND, A to 5V, K to GND, and V0 (with a resistor connection) to GND
  LCD.begin(16,2);
  pinMode(button_pin, INPUT_PULLUP);
  LCD.setCursor(0,0);
  LCD.print("Hello There!");
  delay(2500);
  LCD.clear();
  LCD.print(initial_prompt);
  LCD.setCursor(0,1);
  LCD.print(initial_op1);
  LCD.setCursor(8,1);
  LCD.print(initial_op2);
  //LCD.print

}

void loop() {
  // put your main code here, to run repeatedly:
  String current_page;
  bool selected = false;
  int val_p = analogRead(Potentio);
  
  while(!selected){
    int val_p = analogRead(Potentio);
    if (0<=val_p && val_p<=511){//checks if the potentiometer is to the left, up to half of the range of the potentiometer
      LCD.setCursor(0, 1);
      LCD.blink();
      if (digitalRead(button_pin) == LOW){
        selected = true;
        LCD.clear();
        current_page = initial_op1;
      }

    } else {//right half of the possible potentiometer positions
      LCD.setCursor(8, 1);
      LCD.blink();
      if (digitalRead(button_pin) == LOW){
        selected = true;
        LCD.clear();
        current_page = initial_op2;
      }
    }
  }
  //next pages after initial selection
  LCD.noBlink();
  LCD.setCursor(0,0);
  LCD.print("You chose: " + current_page + "!");
  delay(2500);
  LCD.clear();
  //code for the next pages/programming
  
}
