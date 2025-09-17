# 🐍 Snake Game v3.2s (Experimental Web Console)

## 📌 Overview
Snake Game v3.2s is an **experimental branch** of the Snake Game project where the ESP8266 is extended into a **Web Gaming Console**.  
This version allows players to control the Snake Game using both:
- **IR Remote Control**  
- **Web-based Console** (via browser, using WebSocket + Web Speech API for voice commands)

The main game logic remains on the ESP8266, while network features extend interactivity.

---

## 🚀 Features
- 🎮 Dual input methods: **IR remote** and **Web Console**  
- 🌐 ESP8266 acts as a **Web Server** hosting the console UI  
- 🗣️ Integrated **SpeechRecognition API** for voice-based commands (UP, DOWN, LEFT, RIGHT, PLAY, PAUSE, START, MUTE, SOUND)  
- 📟 Display output on **SH1106 OLED (128x64)**  
- 🔊 Event-driven sound effects via active buzzer (PWM)  
- ⚡ Optimized ESP8266 GPIO usage:  
  - D1 (GPIO5) → I²C SCL  
  - D2 (GPIO4) → I²C SDA  
  - D5 (GPIO14) → IR input  
  - D6 (GPIO12) → Buzzer output  

---

## 🛠️ Hardware Used
- **ESP8266 NodeMCU**  
- **SH1106 OLED Display (128x64, I²C)**  
- **IR Receiver Module**  
- **Active Piezo Buzzer**  
- **IR Remote**  
- Optional: Smartphone/PC browser for Web Console  

---

## 📂 Project Structure

/SnakeGame-v3.2s
│── src/
│ ├── main.cpp # Core game logic & hardware integration
│ ├── webserver.cpp # WebSocket server + HTML host
│ └── buzzer.cpp # Sound effect routines
│ ├── ir_control.cpp # IR receiver & handling
│ ├── web_control.cpp # Wi-Fi + web UI / HTTP / WebSocket handlers
│ ├── buzzer.cpp # Buzzer tones & patterns
│ ├── display.cpp # OLED init, drawing, gameplay rendering & animations
│ └── game.cpp # Snake game logic (movement, collisions, scoring)
│ ├── ir_control.h # IR receiver & handling
│ ├── web_control.h # Wi-Fi + web UI / HTTP / WebSocket handlers
│ ├── buzzer.h # Buzzer tones & patterns
│ ├── logo.h # PROGMEM bitmaps / sprite data (single header)
│ ├── display.h # OLED init, drawing, gameplay rendering & animations
│ ├── game.h # Snake game logic (movement, collisions, scoring)
│ └── config.h # Pin numbers, constants, feature toggles
│
│── data/
│ └── index.html # Web Console UI (HTML/CSS/JS with SpeechRecognition API)
│
│── platformio.ini # PlatformIO configuration
│── README.md # Project documentation


---

## 🎯 Gameplay
- Use **IR Remote** or **Web Console buttons** to control the snake.  
- Web Console also supports **voice commands** via browser.  
- HUD displays **Score, Level, and Game Status** on OLED.  
- Sound effects: startup beeps, food collection beep, game over tone.  

---

## ⚠️ Notes
- This is an **experimental branch**; network modules will officially be integrated in **v5.0**.  
- Web Console performance depends on WiFi stability and browser support.  
- IR remote remains fully functional as a fallback.  

---

## 📅 Timeline Placement
- **v1.x** → ESP32 baseline (HUD, buzzer, touchpad).  
- **v2.x** → Display/UI refinements, animations.  
- **v3.x** → ESP8266 migration, IR control.  
- **v3.1 (this branch)** → Experimental Web Console.  
- **v4.x** → Planned hardware/software migration refinements.  
- **v5.x** → Future network-enabled features.  

---

## 📜 License
This project is part of the **Snake Game R&D experimental track** and intended for educational, hobbyist, and prototyping purposes.
