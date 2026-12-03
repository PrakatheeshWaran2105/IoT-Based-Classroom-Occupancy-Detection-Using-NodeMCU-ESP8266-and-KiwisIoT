
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// WiFi Credentials
const char* ssid = "wifi name ";
const char* pass = "wifi password";

// KiwisIoT Dashboard Topic
const char* topic = "dash_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// Entry Sensor
#define ENTRY_TRIG D1
#define ENTRY_ECHO D2

// Exit Sensor
#define EXIT_TRIG D5
#define EXIT_ECHO D6

// Alerts
#define LED_PIN D7
#define BUZZER_PIN D0

// Settings
const int DISTANCE_LIMIT = 80;
const int MAX_CAPACITY = 50;

int occupancyCount = 0;
int entryCount = 0;
int exitCount = 0;

// Sensor detection states
bool previousEntry = false;
bool previousExit = false;

bool waitingForSecondSensor = false;
bool passageLocked = false;

int firstSensor = 0;
// 1 = Entry sensor first
// 2 = Exit sensor first

unsigned long firstDetectionTime = 0;
unsigned long lastSendTime = 0;
unsigned long lastBeepTime = 0;

const unsigned long DETECTION_TIMEOUT = 1500;
const unsigned long SEND_INTERVAL = 2000;

// Read ultrasonic distance
float getDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.0343 / 2;
}

// Check whether person is detected
bool isDetected(float distance) {
  return (distance > 2 &&
          distance < DISTANCE_LIMIT);
}

// Update classroom count
void personEntered() {

  entryCount++;

  if (occupancyCount < MAX_CAPACITY) {
    occupancyCount++;
    Serial.println("PERSON ENTERED");
  } else {
    Serial.println("CLASSROOM FULL");
    digitalWrite(BUZZER_PIN, HIGH);
    lastBeepTime = millis();
  }

  printStatus();
}

void personExited() {

  exitCount++;

  if (occupancyCount > 0) {
    occupancyCount--;
  }

  Serial.println("PERSON EXITED");

  printStatus();
}

// Display serial information
void printStatus() {

  Serial.print("Occupancy: ");
  Serial.println(occupancyCount);

  Serial.print("Entries: ");
  Serial.println(entryCount);

  Serial.print("Exits: ");
  Serial.println(exitCount);

  Serial.println("--------------------");
}

// Send data to KiwisIoT
void sendDashboardData() {

  kiwisiot.send("0", occupancyCount);
  kiwisiot.send("1", entryCount);
  kiwisiot.send("2", exitCount);

  String status;

  if (occupancyCount >= MAX_CAPACITY) {
    status = "CLASSROOM FULL";
  }
  else if (occupancyCount == 0) {
    status = "EMPTY";
  }
  else {
    status = "NORMAL";
  }

  kiwisiot.send("3", status);

  Serial.println("KiwisIoT Data Sent");
}

// Setup
void setup() {

  Serial.begin(115200);

  pinMode(ENTRY_TRIG, OUTPUT);
  pinMode(ENTRY_ECHO, INPUT);

  pinMode(EXIT_TRIG, OUTPUT);
  pinMode(EXIT_ECHO, INPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();
  Serial.println("CLASSROOM OCCUPANCY DETECTION");
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("System Started");
}

// Main Loop
void loop() {

  kiwisiot.run();

  // Read entry sensor
  float entryDistance =
    getDistance(ENTRY_TRIG, ENTRY_ECHO);

  delay(60);

  // Read exit sensor
  float exitDistance =
    getDistance(EXIT_TRIG, EXIT_ECHO);

  bool entryNow = isDetected(entryDistance);
  bool exitNow = isDetected(exitDistance);

  // Detect fresh sensor activation
  bool entryRising = entryNow && !previousEntry;
  bool exitRising = exitNow && !previousExit;

  // Unlock after person clears both sensors
  if (passageLocked && !entryNow && !exitNow) {
    passageLocked = false;
  }

  // Start detecting direction
  if (!passageLocked && !waitingForSecondSensor) {

    if (entryRising && !exitNow) {

      firstSensor = 1;
      waitingForSecondSensor = true;
      firstDetectionTime = millis();

      Serial.println("Entry sensor detected");
    }

    else if (exitRising && !entryNow) {

      firstSensor = 2;
      waitingForSecondSensor = true;
      firstDetectionTime = millis();

      Serial.println("Exit sensor detected");
    }
  }

  // Detect second sensor sequence
  if (waitingForSecondSensor && !passageLocked) {

    if (millis() - firstDetectionTime >
        DETECTION_TIMEOUT) {

      waitingForSecondSensor = false;
      firstSensor = 0;

      Serial.println("Detection timeout");
    }

    else {

      // Entry -> Exit = Person entered
      if (firstSensor == 1 && exitRising) {

        personEntered();

        waitingForSecondSensor = false;
        passageLocked = true;
      }

      // Exit -> Entry = Person exited
      else if (firstSensor == 2 && entryRising) {

        personExited();

        waitingForSecondSensor = false;
        passageLocked = true;
      }
    }
  }

  // Classroom full indicator
  if (occupancyCount >= MAX_CAPACITY) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  // Stop buzzer after short alert
  if (digitalRead(BUZZER_PIN) == HIGH &&
      millis() - lastBeepTime >= 300) {

    digitalWrite(BUZZER_PIN, LOW);
  }

  // Send dashboard data periodically
  if (millis() - lastSendTime >= SEND_INTERVAL) {

    sendDashboardData();

    lastSendTime = millis();
  }

  previousEntry = entryNow;
  previousExit = exitNow;

  delay(20);
}
