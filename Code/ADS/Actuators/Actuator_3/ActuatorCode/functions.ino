
void disarmAll() {
  // the level shifters are on by default so we need to start with digital low
  digitalWrite(pinA, LOW);
  digitalWrite(pinB, LOW);

  disarmEnable();
}

void disarmEnable() {
  digitalWrite(L_En, LOW);
  //digitalWrite(R_En, LOW);
}

void armEnable() {
  digitalWrite(L_En, HIGH);
  //digitalWrite(R_En, HIGH);
}
