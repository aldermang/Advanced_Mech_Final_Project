/////////////////////////////////////////////// PROJECT NOTES ///////////////////////////////////////////////
/* 
Syrup Order: Cherry Lime, Lemon, Raspberry
Reccommended Sodas: Sprite, Ginger Ale, or Club Soda

To Operate... 
    1.) Cycle through menu options on the screen (by pressing arrow button) and select a drink choice
    2.) Grab a cup and fill to the line with soda
    3.) Place cup at beginning of track immediately above the screen
    4.) Select "OK" and the machine will make your drink
    5.) Once the drink is made, the screen will display a message; grab your drink and enjoy!
*/

/////////////////////////////////////////////// SETUP ///////////////////////////////////////////////
// Libraries
#include <Arduino.h>
#include <Adafruit_ST7789.h>


// Define Button Pins
const int nextButton = 18;
const int okButton = 17;
const int eStopSwitch = 16;


// Define Motor Pins (2 Per Motor)
const int conveyor_fwd = 15;
const int cherryLime_down = 5;
const int cherryLime_up = 6;
const int lemon_down = 9;
const int lemon_up = 10;
const int raspberry_down = 11;
const int raspberry_up = 12;


// Define Display Screen
Adafruit_ST7789 display = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
GFXcanvas16 canvas(240, 135);


// System Screens
enum systemState {
  select_drink,
  drink_complete,
  e_stop
};

systemState state = select_drink;


// Drink Select Screens
enum drinkSelect {
    st_screen,
    ls_screen,
    bm_screen,
    endCount
};

drinkSelect drinkMode = bm_screen;


// Button Setup
volatile unsigned long prevChangeTime = 0;
volatile unsigned long prevChangeTimeTwo = 0;
volatile unsigned long prevChangeTimeThree = 0;

volatile bool nextButtonFlag = false;
volatile bool okButtonFlag = false;
volatile bool eStopSwitchFlag = false;

long debounceTime = 200; 

void IRAM_ATTR next_button() {
  unsigned long now = millis();
  if (now > prevChangeTime + debounceTime) {
    nextButtonFlag = true;
    prevChangeTime = now; 
  }
}

void IRAM_ATTR ok_button() {
  unsigned long now = millis();
  if (now > prevChangeTimeTwo + debounceTime) {
    okButtonFlag = true;
    prevChangeTimeTwo = now; 
  }
}

void IRAM_ATTR eStop_switch() {
  unsigned long now = millis();
  if (now > prevChangeTimeThree + debounceTime) {
    eStopSwitchFlag = true;
    prevChangeTimeThree = now; 
  }
}


// Define Misc. Variables
const int conveyorSpeed = 250;
const int pumpSpeed = 250;

const int pumpDelay = 5000;
const int oneSyrupDelay = 2000;
const int twoSyrupDelay = 4000;


// eStop Kill
void eStopKill() {
    //turn off all motors
    analogWrite(conveyor_fwd,0);
    analogWrite(cherryLime_down,0);
    analogWrite(cherryLime_up,0);
    analogWrite(lemon_down,0);
    analogWrite(lemon_up,0);
    analogWrite(raspberry_down,0);
    analogWrite(raspberry_up,0);
    
    //display message
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("");
    canvas.println(" The eStop switch");
    canvas.println(" has been pressed.");
    canvas.println(" Press the OK button");
    canvas.print(" to reset.");
    display.drawRGBBitmap(0,0, canvas.getBuffer(), 240, 135);
}

bool stopRequested() {
  if (eStopSwitchFlag) {
    nextButtonFlag = false;
    eStopSwitchFlag = false;
    okButtonFlag = false;

    eStopKill();
    state = e_stop;
    return true;
  }
  return false;
}


// Shirley Temple Recipie (Cherry Lime)
void shirleyTemple() {
    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(oneSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;

    //2 pumps cherry lime
    analogWrite(cherryLime_down,pumpSpeed);
    delay(pumpDelay);
    analogWrite(cherryLime_down,0);
    analogWrite(cherryLime_up,pumpSpeed);
    delay(pumpDelay);
    analogWrite(cherryLime_up,0);
    if (stopRequested()) return;

    analogWrite(cherryLime_down,pumpSpeed);
    delay(pumpDelay);
    analogWrite(cherryLime_down,0);
    analogWrite(cherryLime_up,pumpSpeed);
    delay(pumpDelay);
    analogWrite(cherryLime_up,0);
    if (stopRequested()) return;

    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(twoSyrupDelay);
    delay(oneSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;
}


// Lemon Sour Recipie (Lemon)
void lemonSour() {
    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(twoSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;

    //2 pumps lemon
    analogWrite(lemon_down,pumpSpeed);
    delay(pumpDelay);
    analogWrite(lemon_down,0);
    analogWrite(lemon_up,pumpSpeed);
    delay(pumpDelay);
    analogWrite(lemon_up,0);
    if (stopRequested()) return;

    analogWrite(lemon_down,pumpSpeed);
    delay(pumpDelay);
    analogWrite(lemon_down,0);
    analogWrite(lemon_up,pumpSpeed);
    delay(pumpDelay);
    analogWrite(lemon_up,0);
    if (stopRequested()) return;

    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(twoSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;
}


// Berry Mix Recipie (Cherry Lime & Raspberry)
void berryMix() {
    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(oneSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;

    //1 pump cherry lime
    analogWrite(cherryLime_down,pumpSpeed);
    delay(pumpDelay);
    analogWrite(cherryLime_down,0);
    analogWrite(cherryLime_up,pumpSpeed);
    delay(pumpDelay);
    analogWrite(cherryLime_up,0);
    if (stopRequested()) return;

    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(twoSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;

    //1 pump raspberry
    analogWrite(raspberry_down,pumpSpeed);
    delay(pumpDelay);
    analogWrite(raspberry_down,0);
    analogWrite(raspberry_up,pumpSpeed);
    delay(pumpDelay);
    analogWrite(raspberry_up,0);
    if (stopRequested()) return;

    //move cup
    analogWrite(conveyor_fwd,conveyorSpeed);
    delay(oneSyrupDelay);
    analogWrite(conveyor_fwd,0);
    if (stopRequested()) return;
}


// Loading Screen
void loadingScreen() {
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("");
    canvas.println(" Your drink is being");
    canvas.println(" mixed. Please wait");
    display.drawRGBBitmap(0,0, canvas.getBuffer(), 240, 135);
}


// Done Screen
void doneScreen() {
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("");
    canvas.println(" Your drink is now");
    canvas.println(" ready! Enjoy!!");
    canvas.println("");
    canvas.println(" Press the OK button to start again.");
}


// Reset
void reset() {
    drinkMode = st_screen;

    nextButtonFlag = false;
    okButtonFlag = false;
    eStopSwitchFlag = false;
    
    //display message
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("");
    canvas.print(" The system has");
    canvas.println(" been reset!");
    display.drawRGBBitmap(0,0, canvas.getBuffer(), 240, 135);
    delay(3000);
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("");
    canvas.println(" Welcome!! Please");
    canvas.println(" select a drink!");
    canvas.println("");
    canvas.println(" Press the arrow");
    canvas.println(" button to cycle");
    canvas.println(" drink options.");
    display.drawRGBBitmap(0,0, canvas.getBuffer(), 240, 135);

}


// Main Setup
void setup() {
    Serial.begin(115200);

    /*
    //debug (LED on board ON)
    pinMode(13, OUTPUT);
    digitalWrite(13, HIGH);
    */

    //setup buttons & switches
    pinMode(nextButton, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(nextButton), next_button, FALLING);
    pinMode(okButton, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(okButton), ok_button, FALLING);
    pinMode(eStopSwitch, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(eStopSwitch), eStop_switch, FALLING);
    
    //turn on screen
    display.init(135, 240);
    display.setRotation(3);
    canvas.setTextColor(ST77XX_GREEN);
    pinMode(TFT_BACKLITE, OUTPUT);
    digitalWrite(TFT_BACKLITE, 1);
    canvas.setTextSize(2);
    
    //welcome message
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("");
    canvas.println(" Welcome!! Please");
    canvas.println(" select a drink!");
    canvas.println("");
    canvas.println(" Press the arrow");
    canvas.println(" button to cycle");
    canvas.println(" drink options.");
    display.drawRGBBitmap(0,0, canvas.getBuffer(), 240, 135);

    //make sure all motors are off
    analogWrite(conveyor_fwd,0);
    analogWrite(cherryLime_down,0);
    analogWrite(cherryLime_up,0);
    analogWrite(lemon_down,0);
    analogWrite(lemon_up,0);
    analogWrite(raspberry_down,0);
    analogWrite(raspberry_up,0);

}

/*
//debug (LED on board OFF)
    digitalWrite(13, LOW);
    nextButtonFlag = false;
*/

/////////////////////////////////////////////// MAIN CODE ///////////////////////////////////////////////
void loop() {
    
    if (state == drink_complete && okButtonFlag) {
        okButtonFlag = false;
        reset();
        state = select_drink;
        delay(250);
    }


    if (state == e_stop) {
        if (okButtonFlag) {
            okButtonFlag = false;
            reset();
            state = select_drink;
        }
        return;
    }


    if (eStopSwitchFlag) {
        eStopSwitchFlag = false;
        eStopKill();
        state = e_stop;
        return;
    }
  

    if ((state == select_drink) && nextButtonFlag) {      
        nextButtonFlag = false;

        drinkMode = (drinkSelect) (((int)drinkMode + 1) % (int)drinkSelect::endCount);

        canvas.fillScreen(ST77XX_ORANGE);
        canvas.setCursor(0, 20);
        canvas.println("");
        canvas.print(" Drink option: ");
        canvas.println(drinkMode);
        canvas.println(" ");
        canvas.println(" Take a cup, fill to");
        canvas.println(" line, place on");
        canvas.println(" track, press OK");
    }


    if ((state == select_drink) && okButtonFlag) {

        if (drinkMode == st_screen) {
            loadingScreen();
            delay(500);
            shirleyTemple();
            if (state == e_stop) {
                return;
            }
            doneScreen();
            okButtonFlag = false;
            state = drink_complete;
        }

        if (drinkMode == ls_screen) {
            loadingScreen();
            delay(500);
            lemonSour();
            if (state == e_stop) {
                return;
            }
            doneScreen();
            okButtonFlag = false;
            state = drink_complete;
        }

        if (drinkMode == bm_screen) {
            loadingScreen();
            delay(500);
            berryMix();
            if (state == e_stop) {
                return;
            }
            doneScreen();
            okButtonFlag = false;
            state = drink_complete;
        }
    }

    display.drawRGBBitmap(0,0, canvas.getBuffer(), 240, 135);
}
