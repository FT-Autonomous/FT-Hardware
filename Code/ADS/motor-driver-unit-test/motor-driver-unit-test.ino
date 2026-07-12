//basic tester
int rpwm = 27;
int lpwm = 13;  //swapping lpwm and r_en pins (was orignally 26 and 13 respectively)
int ren = 26;
int len = 25;

bool a, b, r, l;

/*/ INSTRUCTIONS
  This sketch allows the user to easily control the digitalWrite state of the different esp32 pins using the serial monitor

  For my uses I have selected 4 pins as outlined above.
  for each pin we have a corresponding bool, also seen above.

  The high low of the pins is controlled by typing the name of each bool (IE the char associated with it) into the serial monitor
*/
/*
  So 
    Commands: 
      Toggle rpwm  | 'a'
      Toggle lpwm  | 'b'
      Toggle R_En  | 'r'  
      Toggle L_En  | 'l'
      Set All High | 'h'
      Set All Low  | 'w'
      flip poles   | 'f'
      Enables high | 'e'
      Print all    | !'X'
//*/

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  //Serial.println("----------------------");

  pinMode(rpwm, OUTPUT);
  pinMode(lpwm, OUTPUT);
  pinMode(ren, OUTPUT);
  pinMode(len, OUTPUT);
  allLow();
  printAll();
}

void loop() {

  commandTest();
  //testLoop();

  sendStatus();
}

void commandTest() {
  char curr = 'X';

  if (Serial.available()) {
    curr = Serial.read();
  }

  if (curr == 'a') {
    a = !a;
    Serial.print(" a set to ");
    Serial.println(a);
  }

  if (curr == 'b') {
    b = !b;
    Serial.print(" b set to ");
    Serial.println(b);
  }

  if (curr == 'r') {
    r = !r;
    Serial.print(" r set to ");
    Serial.println(r);
  }

  if (curr == 'l') {
    l = !l;
    Serial.print(" l set to ");
    Serial.println(l);
  }

  if (curr == 'n') {
    comboTest2();
  }

  if (curr == 'w') {
    allLow();
  }

  if (curr == 'h') {
    allHigh();
  }

  if (curr == 'e') {
    enableHigh();
  }

  if (curr == 'f') {
    flipPolarity();
  }

  if (curr != 'X' && curr != '\n') {
    printAll();
    curr = 'X';
  }
}

void testLoop() {
  enableHigh();
  flipPolarity();
  sendStatus();

  Serial.println("Should extend or retract now");
  delay(300);

  flipPolarity();
  sendStatus();
  Serial.println("Should reverse direction now");

  delay(300);
}

void sendStatus() {
  digitalWrite(rpwm, a);
  digitalWrite(lpwm, b);
  digitalWrite(ren, r);
  digitalWrite(len, l);
}
