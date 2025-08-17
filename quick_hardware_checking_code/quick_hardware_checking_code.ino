// Relay one-by-one test (assumes relays on D2..D5)
// set RELAY_ACTIVE_LOW to true if your board activates on LOW

const bool RELAY_ACTIVE_LOW = true;
const uint8_t RELAY_PINS[4] = {2,3,4,5};

void setup(){
  Serial.begin(9600);
  Serial.println("Relay test start");
  for(int i=0;i<4;i++){
    pinMode(RELAY_PINS[i], OUTPUT);
    // default OFF
    if(RELAY_ACTIVE_LOW) digitalWrite(RELAY_PINS[i], HIGH);
    else digitalWrite(RELAY_PINS[i], LOW);
  }
}

void loop(){
  for(int i=0;i<4;i++){
    Serial.print("Turning RELAY "); Serial.println(i+1);
    // turn ON
    if(RELAY_ACTIVE_LOW) digitalWrite(RELAY_PINS[i], LOW);
    else digitalWrite(RELAY_PINS[i], HIGH);
    delay(1000); // stay ON 1s — should click
    // turn OFF
    if(RELAY_ACTIVE_LOW) digitalWrite(RELAY_PINS[i], HIGH);
    else digitalWrite(RELAY_PINS[i], LOW);
    delay(500);
  }
  Serial.println("Cycle done. Repeating...");
  delay(1000);
}