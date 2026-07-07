
int rpwm = 27;
int lpwm = 26;
int ren = 13;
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
      Print all    | 'p'
//*/

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("----------------------");

  pinMode(rpwm, OUTPUT);
  pinMode(lpwm, OUTPUT);
  pinMode(ren, OUTPUT);
  pinMode(len, OUTPUT);
  allLow();
}

//int pt = 10 * 1000;

void loop() {
  /*
    high(rpwm);
    low(lpwm);
    high(ren);
    high(len);

    Serial.println( " a high b low " );


    delay(pt);
    
    Serial.println( " a low b high " );
    low(rpwm);
    high(lpwm);

    delay(pt);

    Serial.println( " a enable low " );
    low(ren);

    
  //*/

  commandTest();

  digitalWrite(rpwm, a);
  digitalWrite(lpwm, b);
  digitalWrite(ren, r);
  digitalWrite(len, l);
}

void high(int pin) {
  digitalWrite(pin, true);
}
void low(int pin) {
  digitalWrite(pin, false);
}

void commandTest() {
  bool red = false;
  if(Serial.available())
    red = true;
  char curr = Serial.read();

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

  if (curr == 'w') {
    allLow();
  }

  if (curr == 'h') {
    allHigh();
  }

  if (curr == 'p' || red) {
    printAll();
  }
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
