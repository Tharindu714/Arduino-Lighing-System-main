# 🔆 Arduino Lighting System 🌈

<img width="1749" height="1023" alt="image" src="https://github.com/user-attachments/assets/52b757b4-512c-413a-bab0-cfad7cce8b2a" />


**Project:** Arduino-Lighing-System-main

> A compact, relay-driven lighting controller for creative lighting scenes. Made for an Arduino UNO + 4-relay module + one PWM LED (for smooth effects). This README explains the repo, wiring, scenes (Knight Rider + 5 more), how to upload, and how to test. ✨

---

## 📁 Project structure (what's in the repo)

* `Lighting_system_advance_main.ino` — Main Arduino sketch with the lighting scenes and serial control. 🔧
* `quick_hardware_checking_code/quick_hardware_checking_code.ino` — This code is for Quick Hardware Checking 🔆
* `First_test_relay_code/First_test_relay_code.ino` — Arduino Component connectivity test code 🔧
* `README.md` — (this file) Project description and wiring instructions. 📘
* `LICENSE` — MIT license. 📝

> If you add images or a diagram, drop them in the repo and reference them here (I'll update README to include visuals).

---

## 🎯 What this does (high-level)

* Controls **4 relays** (D2, D3, D4, D5) to switch 4 separate lighting channels (colors).
* Uses **one PWM pin (D6)** to drive a 5th lighting element (smooth fades/strobes).
* Implements **6 attractive scenes**: Knight Rider sweep + 5 creative lighting patterns (color steps, theater chase, wave, party random, and strobe). 🕺
* Serial commands let you pick a scene or start/stop auto-cycling. 💻

---

## 🔌 Wiring (exact)

> **Assumes you use the small 4-relay modules that have VCC, GND, IN1..IN4 and a JD-VCC jumper.**

**Power & relay module setup (single 5V source)**

* Put the JD-VCC (5V-EN) jumper **ON** (use single 5V supply). 🔀
* Connect **Arduino 5V → Relay VCC** (the module input labeled VCC).
* Connect **Arduino GND → Relay GND** (common ground).
* Leave the module’s `5V` regulator output pin unconnected when the jumper is on.

**Control pins**

* `IN1` → **D2** (Relay 1)
* `IN2` → **D3** (Relay 2)
* `IN3` → **D4** (Relay 3)
* `IN4` → **D5** (Relay 4)
* Extra PWM LED (soft effects) → **D6** (through **220Ω** resistor → LED anode; LED cathode → GND)

**Lighting loads wiring (low-voltage LED example)**

* Relay COM → +V (e.g., Arduino 5V or external +V for LED strips)
* Relay NO → resistor → LED anode
* LED cathode → GND

> ⚠️ If you switch mains AC with relays, follow electrical safety rules and use a licensed electrician.

---

## 🧠 Pin summary (quick)

* `D2` → Relay 1 (color 1)
* `D3` → Relay 2 (color 2)
* `D4` → Relay 3 (color 3)
* `D5` → Relay 4 (color 4)
* `D6` → PWM LED (color 5)
* `TX/RX` unaffected — use USB serial for control & debug.

---

## 🚀 How to upload & test

1. Open `Lighting_system_advance_main.ino` in the Arduino IDE.
2. Select **Board → Arduino Uno**, and correct **Port**.
3. Upload the sketch.
4. Open **Serial Monitor** at **9600 baud**.
5. The sketch auto-cycles scenes by default. Use the Serial Monitor to send commands:

   * `1`..`6` → run that scene immediately
   * `a` → enable auto-cycle
   * `s` → stop auto-cycle
   * `status` → print controller state

Listen for relays clicking — that confirms coil power and activation. 🔊

---

## 🎛️ Scenes (what each one does)

* **Scene 1 — Knight Rider**: classic sweep (1→2→3→4→3→2) with center glow. 🏎️
* **Scene 2 — Smooth color steps**: stepwise combos to simulate color blending. 🌈
* **Scene 3 — Theater chase**: marquee-style alternating pattern (1010 / 0101). 🎭
* **Scene 4 — Wave gradient**: overlapping combos create a moving wave. 🌊
* **Scene 5 — Party random**: chaotic combos + LED sparkle — short bursts. 🎉
* **Scene 6 — Strobe + pulse**: dramatic strobe with PWM LED for high-speed effect. ⚡

> Relays are mechanical; the code avoids very high-frequency switching to protect them. Fast effects use the PWM LED.

---

## 🧪 Quick troubleshooting

* **No relay clicks** → check JD-VCC jumper, power (5V→VCC), and common GND. Ensure relay coil power is present.
* **Relays click but lights don’t** → verify COM/NO wiring and LED polarity/resistor.
* **External LED blinking only on D13** → D13 is the board LED. Move your external LED to **D6** as per wiring above.
* **Relays active state inverted** → some modules are active-LOW. Edit the `RELAY_ACTIVE_HIGH` flag in the sketch accordingly.

---

## ✨ Tips & future upgrades

* For smooth fades on real RGB strips, use MOSFETs instead of relays. Relays are for switching, not PWM fading. 🔧
* Add a web UI or Bluetooth control for remote scene selection. 🌐📱
* Add images or a wiring diagram to `README.md` — I can generate and embed one if you upload photos.

---

## 📜 License

MIT © Tharindu714

* Add screenshots and a wiring diagram image to this README. 📸
* Produce a one-page printable wiring sheet for the mechanics. 🖨️
* Convert the blocking scene implementations to a fully non-blocking scheduler. ⏱️

Tell me which and I’ll update the README in the repo. 👇
