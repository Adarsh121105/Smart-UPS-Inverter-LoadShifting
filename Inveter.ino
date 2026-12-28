// Pin definitions
const int VOLTAGE_SENSOR_PIN = A0; // Voltage sensor signal pin
const int RELAY_PIN = 2;           // Relay module input pin

// Voltage Threshold configuration
const float THRESHOLD_VOLTAGE = 12.0; 

// EXACT AREF MATH CALIBRATION (Locked to your 3.3V jumper wire)
const float AREF_VOLTAGE = 3.3;       
const float VOLTAGE_DIVIDER_RATIO = 5.0; 

// Relay Logic Definitions (Configured for standard Active-Low modules)
const int RELAY_ON = LOW;   
const int RELAY_OFF = HIGH; 

bool relayActive = false;
unsigned long previousMillis = 0;
const long serialInterval = 1000; // Screen updates once per second

void setup() {
  Serial.begin(9600);
  
  // Configure the relay control pin and force it safely OFF immediately
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF); 
  
  // CRITICAL: Tells the Uno to use the 3.3V pin wire on AREF as its measuring ruler
  analogReference(EXTERNAL); 
  delay(100); // Small pause to allow the hardware ADC reference to stabilize
  
  Serial.println("--- Standalone 3.3V AREF Real-Time System Online ---");
}

void loop() {
  // 1. STEP 1: READ & CALCULATE TRUE VOLTAGE IN REAL-TIME
  int adcValue = analogRead(VOLTAGE_SENSOR_PIN);
  float actualVoltage = ((float)adcValue * AREF_VOLTAGE / 1023.0) * VOLTAGE_DIVIDER_RATIO;

  // 2. STEP 2: INSTANT REAL-TIME RELAY SWITCHING (No dead zones)
  if (actualVoltage < THRESHOLD_VOLTAGE) {
    if (!relayActive) {
      relayActive = true;
      digitalWrite(RELAY_PIN, RELAY_ON); // Instantly pulls low to click relay ON
    }
  } 
  else { 
    if (relayActive) {
      relayActive = false;
      digitalWrite(RELAY_PIN, RELAY_OFF); // Instantly pushes high to click relay OFF
    }
  }

  // 3. STEP 3: NON-BLOCKING PRINT MONITOR (Runs quietly without slowing down execution)
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= serialInterval) {
    previousMillis = currentMillis; 
    
    Serial.print("True Voltage: ");
    Serial.print(actualVoltage, 2); 
    Serial.print(" V | Physical Relay State: ");
    Serial.println(relayActive ? "ON" : "OFF");
  }
}
