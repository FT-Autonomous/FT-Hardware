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
  r = true;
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
int dt = 4 * 1000;
void comboTest() {
  // global bools a, b, l, r
  allLow();      //set all bools low
  sendStatus();  // sends current combo to the board for monitoring
  printAll();    //prints the current states of the bools
  delay(dt);     //wait so behaviour can be observed


  a = true;  //while rest are false;
  sendStatus();
  printAll();
  delay(dt);

  a = false;
  b = true;  // rest false
  sendStatus();
  printAll();
  delay(dt);
}

void comboTest2() {
  for (uint8_t combo = 0; combo < 16; combo++) {
    // Extract each bit from the combination number.
    a = bitRead(combo, 3);
    b = bitRead(combo, 2);
    r = bitRead(combo, 1);
    l = bitRead(combo, 0);

    Serial.print("Combination ");
    Serial.print(combo + 1);
    Serial.print("/16: ");

    printAll();
    sendStatus();
    char temp = '\0';

    while (true) {
      if (Serial.available() > 0) {
        temp = Serial.read();

        if (temp == 'n' || temp == 'N') {
          break;
        }
      }
    }
  }

  // Return the board to a safe state after testing.
  allLow();
  sendStatus();

  Serial.println("Combination test complete.");
}