#include <BleKeyboard.h>
#include "BluetoothSerial.h"

BleKeyboard bleKeyboard("Laptop Unlocker");
BluetoothSerial SerialBT;

#define BUTTON_PIN 15
const char* PASSWORD = "2201";

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  bleKeyboard.begin();
  SerialBT.begin("ESP32_Jarvis");  // Device name for phone Bluetooth
}

void loop() {
  // ---- Push button unlock ----
  if (digitalRead(BUTTON_PIN) == LOW && bleKeyboard.isConnected()) {
    delay(50); // debounce
    if (digitalRead(BUTTON_PIN) == LOW) {
      unlockLaptop();
    }
  }

  // ---- Voice commands via Bluetooth ----
  if (SerialBT.available()) {
    String command = SerialBT.readStringUntil('\n');
    command.trim(); // remove spaces/newline

    if (command.equalsIgnoreCase("Jarvis unlock") && bleKeyboard.isConnected()) {
      unlockLaptop();
    }
    else if (command.equalsIgnoreCase("Jarvis open youtube") && bleKeyboard.isConnected()) {
      openYoutube();
    }
    else if (command.equalsIgnoreCase("Jarvis open brave") && bleKeyboard.isConnected()) {
      openApp("brave");
    }
    else if (command.equalsIgnoreCase("Jarvis open steam") && bleKeyboard.isConnected()) {
      openApp("steam");
    }
  }
}

// --------- Functions ---------

void unlockLaptop() {
  // Press Enter before typing
  bleKeyboard.write(KEY_RETURN);
  delay(300);

  bleKeyboard.print(PASSWORD);
  bleKeyboard.write(KEY_RETURN);
  delay(2000); // prevent retrigger
}

void openYoutube() {
  // Step 1: Open Start menu
  bleKeyboard.press(KEY_LEFT_GUI);
  bleKeyboard.releaseAll();
  delay(600);

  // Step 2: Type "chrome"
  bleKeyboard.print("chrome");
  delay(500);
  bleKeyboard.write(KEY_RETURN); 
  delay(4000); // wait for Chrome to open

  // Step 3: Focus the address bar (Ctrl+L)
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press('l');
  bleKeyboard.releaseAll();
  delay(600);

  // Step 4: Type "youtube.com"
  bleKeyboard.print("youtube.com");
  delay(300);
  bleKeyboard.write(KEY_RETURN);
  delay(2000);
}

void openApp(String appName) {
  // Step 1: Open Start menu
  bleKeyboard.press(KEY_LEFT_GUI);
  bleKeyboard.releaseAll();
  delay(600);

  // Step 2: Type the app name
  bleKeyboard.print(appName);
  delay(500);

  // Step 3: Press Enter to launch
  bleKeyboard.write(KEY_RETURN);
  delay(4000); // wait for app to open
}
