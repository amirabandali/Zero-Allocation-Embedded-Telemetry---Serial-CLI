#include <Arduino.h>
#include <array> 
#include <cstddef>
#include <string_view>
#include <charconv>
#include "RingBuffer.hpp" 

constexpr uint8_t POT_PIN = 34;
constexpr uint8_t LED_PIN = 12; 

uint32_t lastSampleTime = 0;
uint32_t sampleInterval = 250;

RingBuffer<int, 16> history;
std::array<char, 32> cmdBuffer{};
std::size_t cmdIndex = 0;
bool cmdOverflow = false;

enum class Mode {
  Idle,
  Sampling,
  Alert
};

Mode currentMode = Mode::Sampling;

constexpr const char* modeToString(Mode input) {
  switch (input) {
    case Mode::Idle:     return "Idle";
    case Mode::Sampling: return "Sampling";
    case Mode::Alert:    return "Alert";
  }
  return "Unknown";
}


void handleCommand(std::string_view cmd) {
  if (cmd == "DUMP") {
    int value = 0;
    while (history.pop(value)) {
      Serial.println(value);
    }}
  else if (cmd == "LED ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED IS ON");
  }
  else if (cmd == "LED OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED IS OFF");
  }
  else if (cmd == "START") {
    currentMode = Mode::Sampling;
    Serial.println("SAMPLING STARTED");
  }
  else if (cmd == "STOP") {
    currentMode = Mode::Idle;
    digitalWrite(LED_PIN, LOW);
    Serial.println("SAMPLING STOPPED");
  }
  else if (cmd == "STATUS") {
    Serial.println(modeToString(currentMode));
    Serial.println(history.size());
    Serial.println(sampleInterval);
  }
  else if (cmd.substr(0, 5) == "RATE ") {
    std::string_view arg = cmd.substr(5);
    uint32_t newRate = 0;
    auto [ptr, ec] = std::from_chars(arg.data(), arg.data() + arg.size(), newRate);
    if (ec == std::errc{} && ptr == arg.data() + arg.size() && newRate >= 50) {
      sampleInterval = newRate;
      Serial.println("RATE UPDATED");
    }
    else {
      Serial.println("INVALID RATE");
    }
  }
  else {
    Serial.println("UNKNOWN COMMAND");
  }
}

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  uint32_t now = millis();
  if ((now-lastSampleTime) >= sampleInterval) {
    lastSampleTime = now;
    if (currentMode != Mode::Idle) {
      int value = analogRead(POT_PIN);
      //Serial.println(value);
      history.push(value);
      //Serial.println(history.size());
      if (value >= 2048){
        currentMode = Mode::Alert;
        digitalWrite(LED_PIN, HIGH);
      }
      else {
        currentMode = Mode::Sampling;
        digitalWrite(LED_PIN, LOW);
      }
    }
  }
  while (Serial.available() > 0) {
    char c = static_cast<char>(Serial.read());
    if ((c == '\n')||(c == '\r')) {
      if (cmdOverflow) {
        Serial.println("ERROR: COMMAND TOO LONG");
        cmdIndex = 0;
        cmdOverflow = false;
      }
      else if (cmdIndex > 0) {
        std::string_view cmd(cmdBuffer.data(), cmdIndex);
        handleCommand(cmd);
        cmdIndex = 0;
      }
    }
    else if (cmdIndex < cmdBuffer.size() - 1) {
      cmdBuffer[cmdIndex++] = c;
    }
    else { 
      cmdOverflow = true; 
      }
  }
}