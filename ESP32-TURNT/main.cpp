#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

// Define motor driver control pins (matching your MD20A or motor setup)
const int MOTOR_PWM_PIN = 5;
const int MOTOR_DIR_PIN = 6;

// Structure to match the incoming data packet from esp32-REMT
typedef struct struct_message {
    bool buttonState;
    int encoderValue;
} struct_message;

struct_message incomingReadings;

// Callback function executed when data is received via ESP-NOW
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
    memcpy(&incomingReadings, incomingData, sizeof(incomingReadings));
    
    Serial.print("Bytes received: ");
    Serial.println(len);
    Serial.print("Button State: ");
    Serial.println(incomingReadings.buttonState ? "PRESSED" : "RELEASED");
    Serial.print("Encoder Value: ");
    Serial.println(incomingReadings.encoderValue);

    // Fire up motor output based on remote button press
    if (incomingReadings.buttonState) {
        digitalWrite(MOTOR_DIR_PIN, HIGH);
        analogWrite(MOTOR_PWM_PIN, 180); // Run motor at moderate speed
        Serial.println("Motor Running (Forward)");
    } else {
        analogWrite(MOTOR_PWM_PIN, 0);   // Stop motor
        Serial.println("Motor Stopped");
    }
}

void setup() {
    Serial.begin(115200);

    // Configure motor control pins as outputs
    pinMode(MOTOR_PWM_PIN, OUTPUT);
    pinMode(MOTOR_DIR_PIN, OUTPUT);
    analogWrite(MOTOR_PWM_PIN, 0); // Ensure motor starts off

    // Set device as a Wi-Fi Station
    WiFi.mode(WIFI_STA);

    // Initialize ESP-NOW
    if (esp_now_init() != ESP_OK) {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    // Register the recv callback function
    esp_now_register_recv_cb(OnDataRecv);
    Serial.println("Turntable Receiver Ready and Listening...");
}

void loop() {
    // Main loop remains clean; all motor actions are triggered via ESP-NOW callback
}