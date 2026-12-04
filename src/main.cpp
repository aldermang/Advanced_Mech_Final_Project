/////////////////////////////////////////////// PROJECT NOTES ///////////////////////////////////////////////
/* 
Syrup Order: Cherry Lime, Lemon, Raspberry
Reccommended Sodas: Sprite, Ginger Ale, or Club Soda

To Operate... 
    1.) Cycle through menu options on the screen (by pressing arrow button) and select a drink choice (by pressing "OK" button)
    2.) Grab a cup and fill to the line with soda
    3.) Place cup at beginning of track immediately above the screen
    4.) Select "OK" and the machine will make your drink
    5.) Once the drink is made, the screen will display a message; grab your drink and enjoy!
*/

/////////////////////////////////////////////// SETUP ///////////////////////////////////////////////
// Libraries
#include <Arduino.h>
#include <Adafruit_ST7789.h>


// Define Display Screen
Adafruit_ST7789 display = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
GFXcanvas16 canvas(240, 135);


// Define Pins
const int conveyor = 9;
const int cherryLime = 10;
const int lemon = 11;
const int raspberry = 12;


// Define Buttons
const int nextButton = 5;
const int okButton = 6;

long debounceTime = 80; 


// Drink Select Screen
enum drinkSelect {
    st_screen,
    ls_screen,
    bm_screen,
    mCount
};

drinkSelect drinkMode = st_screen;


// Define Misc. Variables
float conveyorSpeed = 120;
float pumpDown = 90;
float pumpUp = -90;


// Shirley Temple Recipie (Cherry Lime)
void shirleyTemple() {
    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(500);
    analogWrite(conveyor,0);

    //2 pumps cherry lime
    analogWrite(cherryLime,pump_down);
    delay(5000);
    analogWrite(cherryLime,pump_up);
    delay(5000);
    analogWrite(cherryLime,pump_down);
    delay(5000);
    analogWrite(cherryLime,pump_up);
    delay(5000);

    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(1000);
    analogWrite(conveyor,0);
}


// Lemon Sour Recipie (Lemon)
void lemonSour() {
    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(5000);
    analogWrite(conveyor,0);

    //2 pumps cherry lime
    analogWrite(lemon,pump_down);
    delay(5000);
    analogWrite(lemon,pump_up);
    delay(5000);
    analogWrite(lemon,pump_down);
    delay(5000);
    analogWrite(lemon,pump_up);
    delay(5000);

    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(5000);
    analogWrite(conveyor,0);
}


// Berry Mix Recipie (Cherry Lime & Raspberry)
void berryMix() {
    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(1000);
    analogWrite(conveyor,0);

    //2 pumps cherry lime
    analogWrite(cherryLime,pump_down);
    delay(5000);
    analogWrite(cherryLime,pump_up);
    delay(5000);
    analogWrite(cherryLime,pump_down);
    delay(5000);
    analogWrite(cherryLime,pump_up);
    delay(5000);

    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(500);
    analogWrite(conveyor,0);

    //2 pumps raspberry
    analogWrite(raspberry,pump_down);
    delay(5000);
    analogWrite(raspberry,pump_up);
    delay(5000);
    analogWrite(raspberry,pump_down);
    delay(5000);
    analogWrite(raspberry,pump_up);
    delay(5000);

    //move cup
    analogWrite(conveyor,conveyor_speed);
    delay(500);
    analogWrite(conveyor,0);
}


// Done Screen
void doneScreen() {
    canvas.fillScreen(ST77XX_ORANGE);
    canvas.setCursor(0, 20);
    canvas.println("Your drink is now ready! Enjoy!! :D");
    canvas.println("");
    canvas.print("Press the OK button to start again");
}


// Main Setup
void setup() {
    //setup buttons
    Serial.begin(115200);
    pinMode(nextButton, INPUT_PULLUP);
    pinMode(okButton, INPUT_PULLUP);
    
    //turn on screen
    display.init(135, 240);
    display.setRotation(3);
    canvas.setTextColor(ST77XX_GREEN);
    pinMode(TFT_BACKLITE, OUTPUT);
    digitalWrite(TFT_BACKLITE, 1);
    canvas.setTextSize(2);

    //SET INITIAL SELECT SCREEN
}

/////////////////////////////////////////////// MAIN CODE ///////////////////////////////////////////////
void loop() {

    if (drinkMode == st_screen) {
        shirleyTemple;
        doneScreen;
    }

    if (drinkMode == ls_screen) {
        lemonSour;
        doneScreen;
    }

    if (drinkMode == bm_screen) {
        berryMix;
        doneScreen;
    }

    /*
    canvas.fillScreen(ST77XX_ORANGE); //background color
    canvas.setCursor(0, 20); //position of text   
    canvas.println("Drink: ");
    canvas.print(drinkSelect);
    */
}