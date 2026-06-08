#include <Servo.h>
#include <SoftwareSerial.h>

// Define pins for each component
const int gasSensorPin = A0;    // Analog pin connected to MQ-2 sensor
const int buzzerPin = 8;        // Digital pin connected to buzzer
const int fanPin = 7;           // Digital pin connected to exhaust fan
const int servoPin = 9;         // Digital pin connected to servo motor

// Create objects
Servo gasValve;
SoftwareSerial SIM900(10, 11);  // SIM900A TX to Arduino RX pin 10, RX to Arduino TX pin 11

// Gas threshold for detection
const int gasThreshold = 300;  // Change based on your sensor calibration

void setup() {
  // Initialize pins
  pinMode(buzzerPin, OUTPUT);
  pinMode(fanPin, OUTPUT);
  gasValve.attach(servoPin);
  
  // Start Serial and GSM communication
  Serial.begin(9600);
  SIM900.begin(9600);
  
  // Set initial state
  gasValve.write(90);  // Initial position of gas valve (open position)
  digitalWrite(buzzerPin, LOW);
  digitalWrite(fanPin, LOW);
}

void loop() {
  // Read gas sensor value
  int gasValue = analogRead(gasSensorPin);
  Serial.print("Gas Value: ");
  Serial.println(gasValue);
  
  if (gasValue > gasThreshold) {  // If gas value exceeds threshold
    triggerAlarm();   // Trigger alarm (buzzer, fan)
    closeGasValve();  // Close gas valve using servo
    sendSMS();        // Send SMS alert
    makeCall();       // Make a call
    delay(10000);     // Wait for 10 seconds to avoid repetitive alerts
  } else {
    resetSystem();  // Reset system if gas level is normal
  }
  
  delay(2000);  // Wait for 2 seconds before the next reading
}

// Function to trigger alarm and turn on fan
void triggerAlarm() {
  digitalWrite(buzzerPin, HIGH);
  digitalWrite(fanPin, HIGH);
}

// Function to close gas valve using servo motor
void closeGasValve() {
  gasValve.write(0);  // Close position of gas valve (adjust angle as needed)
}

// Function to reset the system (turn off alarms and fan)
void resetSystem() {
  digitalWrite(buzzerPin, LOW);
  digitalWrite(fanPin, LOW);
  gasValve.write(90);  // Open position of gas valve (adjust angle as needed)
}

// Function to send SMS alert using GSM module
void sendSMS() {
  SIM900.print("AT+CMGF=1\r");  // Set SMS mode
  delay(100);
  SIM900.print("AT+CMGS=\"+1234567890\"\r");  // Replace with your phone number
  delay(100);
  SIM900.print("Gas Leakage Detected! Auto cutoff activated and fan turned on.");
  delay(100);
  SIM900.write(26);  // ASCII code of CTRL+Z to send SMS
  delay(1000);
}

// Function to make a call using GSM module
void makeCall() {
  SIM900.print("ATD+1234567890;\r");  // Replace with your phone number
  delay(20000);  // Call duration (20 seconds)
  SIM900.print("ATH\r");  // Hang up the call
  delay(1000);
}