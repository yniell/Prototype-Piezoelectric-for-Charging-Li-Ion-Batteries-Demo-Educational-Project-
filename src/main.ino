#include <Wire.h>
#include <LiquidCrystal_I2C.h>

//Pin Wirings
const int PIEZO_PIN = A0;  // Step sensing
const int BATT_PIN  = A1;  // Battery monitoring
const int LED_PIN   = 8;   // Step indicator LED

//Step Counter
const int DEBOUNCE_TIME = 250; // ms
int STEP_THRESHOLD = 100;
int RESET_THRESHOLD = 50;
const unsigned long STEP_TIMEOUT = 800; // ms (failsafe reset)

//Battery Calibration 
/*Additional Note: The R1 and R2 here is declared as int. It still works fine when I tried, but I didn't have the chance to try
making it to float so it divided cleanly. Anyway, it is just for precision for the displayed battery V and % in the LCD.*/
const float R1 = 100000.0; // Resistor 1 in Voltage Divider Circuit (OUT+ of TP4056)
const float R2 = 10000.0;  // Resistor 2 in Voltage Divider Circuit (OUT- of TP4056)
const float BATT_MAX = 4.2; // Should display 100%
const float BATT_MIN = 3.2; // Should display 0%

//Variables
int stepCount = 0;
bool isStepped = false;
unsigned long lastStepTime = 0;
float totalStepVolts = 0.0;
int piezoBaseline = 0;
int lastPiezoValue = 0;

//LCD
LiquidCrystal_I2C lcd(0x27, 16, 4);

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(9600);
  analogReference(INTERNAL);

  lcd.init();
  lcd.backlight();

  //Measure piezo baseline
  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(PIEZO_PIN);
    delay(5);
  }
  piezoBaseline = sum / 20;
  Serial.print("Piezo baseline: ");
  Serial.println(piezoBaseline);

  //Intro screen
  lcd.setCursor(0, 0); lcd.print("ElectriStep");
  lcd.setCursor(0, 1); lcd.print("STAIR-INTEGRATED");
  lcd.setCursor(0, 2); lcd.print("PIEZOELECTRIC SYS");
  delay(2000);
  lcd.clear();

  // Main labels
  lcd.setCursor(0, 0); lcd.print("STEPS: 0");
  lcd.setCursor(0, 1); lcd.print("VOLTS: 0.00 V");
  lcd.setCursor(0, 2); lcd.print("BATT: 0.00V 0%");
  lcd.setCursor(0, 3); lcd.print("STATUS: IDLE");
}

void loop() {
  unsigned long now = millis();

  //Piezo Step Sensing
  int rawPiezo = analogRead(PIEZO_PIN);
  int piezoValue = abs(rawPiezo - piezoBaseline);
  float instantV = (piezoValue * 1.1) / 1023.0;

  //Step Detect
  if (!isStepped &&
      piezoValue > STEP_THRESHOLD &&
      lastPiezoValue <= STEP_THRESHOLD) {

    stepCount++;
    isStepped = true;
    lastStepTime = now;
    totalStepVolts += instantV;

    digitalWrite(LED_PIN, HIGH);
    lcd.setCursor(7, 0); lcd.print(stepCount); lcd.print("   ");
    lcd.setCursor(7, 1); lcd.print(totalStepVolts, 2); lcd.print(" ");
    lcd.setCursor(8, 3); lcd.print("ACTIVE ");

    Serial.print("Step detected! Piezo volts: ");
    Serial.println(instantV);
  }

  //Normal reset
  if (isStepped &&
      piezoValue < RESET_THRESHOLD &&
      (now - lastStepTime > DEBOUNCE_TIME)) {

    isStepped = false;
    digitalWrite(LED_PIN, LOW);
    lcd.setCursor(8, 3); lcd.print("IDLE   ");
  }

  //Failsafe reset
  if (isStepped && (now - lastStepTime > STEP_TIMEOUT)) {
    isStepped = false;
    digitalWrite(LED_PIN, LOW);
    lcd.setCursor(8, 3); lcd.print("IDLE   ");
    Serial.println("Forced reset (timeout)");
  }

  lastPiezoValue = piezoValue;

  //Battery Monitor
  static unsigned long lastBattRead = 0;
  if (now - lastBattRead > 3000) {
    int rawBatt = analogRead(BATT_PIN); 
    float vOut = (rawBatt * 1.1) / 1023.0; // According to ADC conversion formula (10-bit). Note: Vref = 1.1
    float battV = vOut * ((R1 + R2) / R2);

    int percent = (int)((battV - BATT_MIN) * 100.0 / (BATT_MAX - BATT_MIN));
    percent = constrain(percent, 0, 100);

    lcd.setCursor(6, 2); lcd.print(battV, 2); lcd.print("V ");
    lcd.setCursor(12, 2); lcd.print(percent); lcd.print("% ");

    Serial.print("Battery: ");
    Serial.print(battV);
    Serial.print(" V ");
    Serial.print(percent);
    Serial.println("%");

    lastBattRead = now;
  }

  delay(50);
}
