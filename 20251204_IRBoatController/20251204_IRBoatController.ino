const int LEFT_SENSOR_PIN = A0;
const int RIGHT_SENSOR_PIN = A1;
const int FISH_BUTTON_PIN = 2;

const int NEAR_THRESHOLD = 600;     // sensor detects leg near
const int MIN_THRESHOLD = 200;      // sensor detects leg gone

// Lane tracking
enum Lane { LEFT_LANE, RIGHT_LANE };
Lane currentLane = LEFT_LANE;

// Turn locks
bool leftTurnLocked = false;
bool rightTurnLocked = false;

// Sensor states
bool leftActive = false;
bool rightActive = false;

// Forward step
bool forwardStepSent = false;

// Fish button
bool fishButtonPressed = false;

void setup() {
  Serial.begin(9600);
  pinMode(FISH_BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  int leftValue = analogRead(LEFT_SENSOR_PIN);
  int rightValue = analogRead(RIGHT_SENSOR_PIN);
  // Send values in a simple format Unity can parse
  Serial.print(leftValue);
  Serial.print(",");
  Serial.println(rightValue);

  // delay(50); // small delay to avoid flooding

  handleLane(leftValue, rightValue);
  handleForwardStep(leftValue, rightValue);
  handleFishButton();

  delay(20);
}

// -----------------------------
// Lane switching
// -----------------------------
void handleLane(int leftValue, int rightValue) {
  // LEFT sensor → move RIGHT
  if (leftValue > NEAR_THRESHOLD && !leftActive) {
    leftActive = true;
    if (!leftTurnLocked && currentLane != RIGHT_LANE) {
      Serial.println("TURN_RIGHT_START");
      currentLane = RIGHT_LANE;
      leftTurnLocked = true;
    }
  }
  if (leftValue <= MIN_THRESHOLD && leftActive) {
    leftActive = false;
    if (leftTurnLocked) {
      Serial.println("TURN_RIGHT_STOP");
      leftTurnLocked = false;
    }
  }

  // RIGHT sensor → move LEFT
  if (rightValue > NEAR_THRESHOLD && !rightActive) {
    rightActive = true;
    if (!rightTurnLocked && currentLane != LEFT_LANE) {
      Serial.println("TURN_LEFT_START");
      currentLane = LEFT_LANE;
      rightTurnLocked = true;
    }
  }
  if (rightValue <= MIN_THRESHOLD && rightActive) {
    rightActive = false;
    if (rightTurnLocked) {
      Serial.println("TURN_LEFT_STOP");
      rightTurnLocked = false;
    }
  }
}

// -----------------------------
// Forward step per leg stroke
// -----------------------------
void handleForwardStep(int leftValue, int rightValue) {
  bool legNear = (leftValue > NEAR_THRESHOLD || rightValue > NEAR_THRESHOLD);

  if (legNear && !forwardStepSent) {
    Serial.println("FORWARD_STEP");
    forwardStepSent = true;  // only send once per stroke
  }
  else if (!legNear && forwardStepSent) {
    forwardStepSent = false; // reset when leg leaves sensor
  }
}

// -----------------------------
// Fish button
// -----------------------------
void handleFishButton() {
  bool buttonState = digitalRead(FISH_BUTTON_PIN) == LOW;

  if (buttonState && !fishButtonPressed) {
    Serial.println("FISH");
    fishButtonPressed = true;  // only send once per press
  }
  else if (!buttonState && fishButtonPressed) {
    fishButtonPressed = false; // reset when released
  }
}

