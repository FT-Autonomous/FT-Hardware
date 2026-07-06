
int rpwm = 27;
int lpwm = 26;
int ren = 13;
int len = 25;

bool a, b, r, l;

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

  if (curr == 'w'){
    allLow();
  }
}

void allLow(){
  a = false;
  b = false;
  r = false;
  l = false;
  Serial.println("All Low");
}
