void enableHigh() {
  r = true;
  l = true;
  Serial.println("Enables High");
}

void flipPolarity() {
  if (a == b) {
    a = true;
    b = false;
    return;
  }

  a = !a;
  b = !b;
}

void allLow() {
  a = false;
  b = false;
  r = false;
  l = false;
  Serial.println("All Low");
}

void allHigh() {
  a = true;
  b = true;
  r = true;
  l = true;
  Serial.println("All High");
}

void printAll() {
  Serial.println("----------------------");

  Serial.print(" a | ");
  Serial.println(a);

  Serial.print(" b | ");
  Serial.println(b);

  Serial.print(" r | ");
  Serial.println(r);

  Serial.print(" l | ");
  Serial.println(l);

  Serial.println("----------------------");
}

void high(int pin) {
  digitalWrite(pin, true);
}
void low(int pin) {
  digitalWrite(pin, false);
}
