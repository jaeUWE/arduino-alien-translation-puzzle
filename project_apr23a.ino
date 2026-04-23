#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// Buttons
int btnSelect = 13;
int btnNext = 2;
int btnSubmit = 3;

// Outputs
int buzzer = 4;
int redLED = 5;
int greenLED = 6;

// Game variables
char currentLetter = 'A';
String playerInput = "";
String correctAnswer = "MOON";

// Button states
bool lastNext = HIGH;
bool lastSelect = HIGH;
bool lastSubmit = HIGH;

void setup() {
  pinMode(btnNext, INPUT_PULLUP);
  pinMode(btnSelect, INPUT_PULLUP);
  pinMode(btnSubmit, INPUT_PULLUP);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lcd.begin(16, 2);

  lcd.print("Alien System");
  delay(2000);
  lcd.clear();

  updateDisplay();
}

void loop() {
  bool nextState = digitalRead(btnNext);
  bool selectState = digitalRead(btnSelect);
  bool submitState = digitalRead(btnSubmit);

  // NEXT LETTER
  if (nextState == LOW && lastNext == HIGH) {
    currentLetter++;
    if (currentLetter > 'Z') currentLetter = 'A';
    updateDisplay();
    delay(200);
  }

  // SELECT LETTER
  if (selectState == LOW && lastSelect == HIGH) {
    playerInput += currentLetter;
    updateDisplay();
    delay(200);
  }

  // SUBMIT
  if (submitState == LOW && lastSubmit == HIGH) {
    checkAnswer();
    delay(500);
  }

  lastNext = nextState;
  lastSelect = selectState;
  lastSubmit = submitState;
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Input: ");
  lcd.print(playerInput);

  lcd.setCursor(0, 1);
  lcd.print("Letter: ");
  lcd.print(currentLetter);
}

void checkAnswer() {
  lcd.clear();

  if (playerInput == correctAnswer) {
    lcd.print("ACCESS GRANTED");
    digitalWrite(greenLED, HIGH);
    tone(buzzer, 1000, 500);

    delay(2000);
    digitalWrite(greenLED, LOW);
  } else {
    lcd.print("ACCESS DENIED");
    digitalWrite(redLED, HIGH);
    tone(buzzer, 200, 500);

    delay(2000);
    digitalWrite(redLED, LOW);
  }

  // Reset input
  playerInput = "";
  currentLetter = 'A';
  updateDisplay();
}