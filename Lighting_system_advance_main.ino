/* 6 Lighting Scenes (Knight Rider + 5 others)
   - Relay IN1..IN4 -> D2..D5
   - Extra PWM LED (smooth effects) -> D6 (use 220Ω)
   - Auto-cycle scenes by default; serial control available
   - WARNING: mechanical relays are not for very fast continuous toggling.
*/

const bool RELAY_ACTIVE_HIGH = true; // set false if your module is active-LOW

const uint8_t RELAY_PINS[4] = {2, 3, 4, 5}; // IN1..IN4
const uint8_t LED5_PIN      = 6;            // extra PWM LED (D6 PWM)

int currentScene = 0;           // 0=idle, 1..6 scenes
bool autoCycle = true;
unsigned long lastSceneTime = 0;
const unsigned long AUTO_SCENE_INTERVAL = 10000UL; // 10s default before next scene in auto mode

// -------------------------------------------------
// Helper functions
// -------------------------------------------------
void setRelayRaw(int idx, bool level) {
  digitalWrite(RELAY_PINS[idx], level ? HIGH : LOW);
}
void setRelay(int idx, bool on) {
  if (RELAY_ACTIVE_HIGH) setRelayRaw(idx, on);
  else setRelayRaw(idx, !on);
}
void setAllRelays(bool r0, bool r1, bool r2, bool r3) {
  setRelay(0, r0);
  setRelay(1, r1);
  setRelay(2, r2);
  setRelay(3, r3);
}
void setLED5PWM(int val) { // 0..255
  analogWrite(LED5_PIN, constrain(val, 0, 255));
}
void allOff() {
  setAllRelays(false,false,false,false);
  setLED5PWM(0);
}

// -------------------------------------------------
// Scene implementations
// -------------------------------------------------

// Scene 1: Knight Rider sweep
void scene_knight_rider(unsigned long runtime_ms) {
  // sequence indices: 0,1,2,3,2,1
  const int seq[] = {0,1,2,3,2,1};
  const int steps = sizeof(seq)/sizeof(seq[0]);
  const unsigned long stepMs = 180; // safe relay speed

  unsigned long start = millis();
  while (millis() - start < runtime_ms) {
    for (int s = 0; s < steps && millis() - start < runtime_ms; ++s) {
      int idx = seq[s];
      // turn only that relay ON
      for (int i=0;i<4;i++) setRelay(i, i==idx);
      // LED5 pulse when at center (idx==2 or idx==1/2)
      if (idx==1 || idx==2) {
        setLED5PWM(200);
      } else setLED5PWM(60);
      delay(stepMs);
    }
  }
  allOff();
}

// Scene 2: Smooth color steps (combo blending)
void scene_color_steps(unsigned long runtime_ms) {
  const unsigned long stepMs = 700;
  const int seq[][4] = {
    {1,0,0,0}, // 1
    {1,1,0,0}, // 1+2
    {0,1,0,0}, // 2
    {0,1,1,0}, // 2+3
    {0,0,1,0}, // 3
    {0,0,1,1}, // 3+4
    {0,0,0,1}, // 4
    {1,0,0,1}  // 4+1
  };
  const int steps = 8;
  unsigned long start = millis();
  while (millis() - start < runtime_ms) {
    for (int s=0; s<steps && (millis()-start < runtime_ms); ++s) {
      setRelay(0, seq[s][0]);
      setRelay(1, seq[s][1]);
      setRelay(2, seq[s][2]);
      setRelay(3, seq[s][3]);
      // gentle LED fade in/out during hold:
      for (int t=0; t<stepMs; t+=50) {
        int pwm = map(t, 0, stepMs-1, 30, 180);
        setLED5PWM(pwm);
        delay(50);
      }
    }
  }
  allOff();
}

// Scene 3: Theater chase (1010 / 0101)
void scene_theater_chase(unsigned long runtime_ms) {
  const unsigned long stepMs = 400;
  unsigned long start = millis();
  while (millis() - start < runtime_ms) {
    // pattern A: 1010
    setAllRelays(true,false,true,false);
    setLED5PWM(0);
    delay(stepMs);
    // pattern B: 0101
    setAllRelays(false,true,false,true);
    setLED5PWM(0);
    delay(stepMs);
  }
  allOff();
}

// Scene 4: Wave gradient (overlap)
void scene_wave_gradient(unsigned long runtime_ms) {
  const int seq[][4] = {
    {1,0,0,0},
    {1,1,0,0},
    {0,1,0,0},
    {0,1,1,0},
    {0,0,1,0},
    {0,0,1,1},
    {0,0,0,1},
    {1,0,0,1}
  };
  const int steps = 8;
  const unsigned long holdMs = 450;
  unsigned long start = millis();
  while (millis() - start < runtime_ms) {
    for (int s=0; s<steps && (millis()-start < runtime_ms); ++s) {
      setRelay(0, seq[s][0]);
      setRelay(1, seq[s][1]);
      setRelay(2, seq[s][2]);
      setRelay(3, seq[s][3]);
      // small LED pulse
      setLED5PWM(120);
      delay(holdMs);
      setLED5PWM(40);
    }
  }
  allOff();
}

// Scene 5: Party random
void scene_party_random(unsigned long runtime_ms) {
  unsigned long start = millis();
  while (millis() - start < runtime_ms) {
    int pick = random(1, 1<<4); // random combo 1..15
    for (int i=0;i<4;i++) {
      bool on = (pick >> i) & 1;
      setRelay(i, on);
    }
    // random LED sparkle
    setLED5PWM(random(0,256));
    unsigned long d = random(150, 700);
    delay(d);
  }
  allOff();
}

// Scene 6: Strobe + LED fast pulse
void scene_strobe(unsigned long runtime_ms) {
  unsigned long start = millis();
  int reps = 0;
  while (millis() - start < runtime_ms) {
    // toggle all relays (moderate strobe)
    setAllRelays(true,true,true,true);
    setLED5PWM(255); // LED fast blink
    delay(200);
    setAllRelays(false,false,false,false);
    setLED5PWM(0);
    delay(200);
    reps++;
    if (reps >= 8) { // limit one burst, then small pause
      delay(500);
      reps = 0;
    }
  }
  allOff();
}

// Apply scene by id (non-blocking choice, but scenes have internal loops)
void applyScene(int id) {
  currentScene = id;
  Serial.print("Applying scene "); Serial.println(id);
  if (id == 0) { allOff(); return; }
  unsigned long runMs = AUTO_SCENE_INTERVAL; // default run time for each scene in auto-cycle
  switch (id) {
    case 1: scene_knight_rider(runMs); break;
    case 2: scene_color_steps(runMs); break;
    case 3: scene_theater_chase(runMs); break;
    case 4: scene_wave_gradient(runMs); break;
    case 5: scene_party_random(runMs); break;
    case 6: scene_strobe(runMs); break;
    default: allOff(); break;
  }
}

// -------------------------------------------------
// Serial helpers
// -------------------------------------------------
String readSerialLine() {
  String s="";
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') break;
    s += c;
    delay(2);
  }
  s.trim();
  return s;
}
void printStatus() {
  Serial.print("AutoCycle: "); Serial.println(autoCycle ? "ON":"OFF");
  Serial.print("CurrentScene: "); Serial.println(currentScene);
  Serial.print("Relays: ");
  for (int i=0;i<4;i++) {
    int rv = digitalRead(RELAY_PINS[i]);
    bool on = RELAY_ACTIVE_HIGH ? (rv==HIGH) : (rv==LOW);
    Serial.print(on ? "1":"0");
    if (i<3) Serial.print(",");
  }
  Serial.print("  LED5 PWM: "); Serial.println(analogRead(LED5_PIN)); // rough
}

// -------------------------------------------------
// Setup & loop
// -------------------------------------------------
void setup() {
  Serial.begin(9600);
  delay(50);
  Serial.println(F("== Lighting Suite: Knight + 5 Scenes =="));
  for (int i=0;i<4;i++) {
    pinMode(RELAY_PINS[i], OUTPUT);
    if (RELAY_ACTIVE_HIGH) digitalWrite(RELAY_PINS[i], LOW);
    else digitalWrite(RELAY_PINS[i], HIGH);
  }
  pinMode(LED5_PIN, OUTPUT);
  setLED5PWM(0);
  randomSeed(analogRead(A0));

  currentScene = 0;
  lastSceneTime = millis();
  autoCycle = true;
  Serial.println(F("Auto-cycle ON. Commands: 1..6, a (auto), s (stop), status"));
}

void loop() {
  // handle serial input
  if (Serial.available()) {
    String cmd = readSerialLine();
    if (cmd.length() == 0) return;
    if (cmd == "a") {
      autoCycle = true;
      lastSceneTime = millis();
      Serial.println("Auto-cycle enabled");
    } else if (cmd == "s") {
      autoCycle = false;
      Serial.println("Auto-cycle disabled");
    } else if (cmd == "status") {
      printStatus();
    } else {
      int n = cmd.toInt();
      if (n >= 0 && n <= 6) {
        autoCycle = false;
        applyScene(n);
        lastSceneTime = millis();
      } else {
        Serial.print("Unknown cmd: "); Serial.println(cmd);
      }
    }
  }

  // auto-cycle
  if (autoCycle) {
    if (millis() - lastSceneTime >= AUTO_SCENE_INTERVAL) {
      lastSceneTime = millis();
      static int idx = 0;
      idx++;
      if (idx > 6) idx = 1;
      applyScene(idx);
    }
  }

  // keep CPU light
  delay(20);
}
