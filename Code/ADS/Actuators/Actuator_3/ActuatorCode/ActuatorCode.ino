const int potentiometerPin = A3;
int pinA = 27;  // RPWM
int pinB = 25;  // LPWM, using the former R_EN wire

int L_En = 26;  // L_EN
// R_EN is hardwired HIGH, so no GPIO is assigned

// Global current position estimate in millimeters
float currentSliderMM = 0.0;
const float sliderTravelMM = 100.0;  // max range of slider

int targetMM = 0;
int margin = 2;  // TODO calibrate tolerance

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("----------------------");

  pinMode(pinA, OUTPUT);
  pinMode(pinB, OUTPUT);
  pinMode(L_En, OUTPUT);
  //pinMode(R_En, OUTPUT);

  disarmAll();
  armEnable();  // toggle Enable pins High
}

void loop() {
  updateTarget();            // update global var targetMM from serial
  int curr = getSliderMM();  // update global var currentSliderMM

  int difference = targetMM - curr;

  if (abs(difference) >= margin) {
    if (difference < 0) {
      extend();  //start extending
    } else {
      retract();  //start retracting
    }             // TODO Calibrate direction response

    while (abs(difference) >= margin) {
      difference = targetMM - getSliderMM();
    }  //wait till we get to the desired margin

    stop();  // stop actuating at target
  }
}

int updateTarget() {  //
  if (Serial.available() > 0) {
    int newTarget = Serial.parseInt();

    if (newTarget >= 0 && newTarget <= sliderTravelMM) {
      targetMM = newTarget;
    } else {
      targetMM = constrain(newTarget, 0, (int)sliderTravelMM);
    }

    //Serial.print("MM target set to: ");
    Serial.println(targetMM);

    while (Serial.available()) {
      Serial.read();  // clear leftover newline/characters
    }
  }
  return targetMM;
}

int getSliderMM() {
  int rawValue = analogRead(potentiometerPin);  //pwm 0 - 1023 from sensor

  float percentage = rawValue / 1023.0;
  currentSliderMM = percentage * sliderTravelMM;

  /*
    Serial.print("  Approx Position: ");
    Serial.print(currentSliderMM, 2);
    Serial.println(" mm");
  */
  return currentSliderMM;
}

void retract() {
  digitalWrite(pinB, false);
  digitalWrite(pinA, true);
  Serial.println("A high: retract");
}

void extend() {
  digitalWrite(pinA, false);
  digitalWrite(pinB, true);
  Serial.println("B high: Extend");
}

void stop() {
  digitalWrite(pinA, false);
  digitalWrite(pinB, false);
  Serial.println("both low: Stop");
}
