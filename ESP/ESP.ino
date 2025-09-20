#include <HardwareSerial.h>

// --- HC-12 Module Configuration ---
// We'll use the ESP32's second hardware serial port (UART2)
// Default pins for UART2 on many ESP32 boards are 16 (RX) and 17 (TX)
#define RX2_PIN 16
#define TX2_PIN 17

// Initialize an object for the second hardware serial port (UART2)
HardwareSerial hc12(2);

void setup() {
  // Start the main USB serial port for debugging.
  // ESP32 can handle much faster speeds, like 115200.
  Serial.begin(115200);
  Serial.println("ESP32 HC-12 Receiver");

  // Start the HC-12 serial port on the specified pins.
  // The baud rate MUST match your transmitter (9600).
  hc12.begin(9600, SERIAL_8N1, RX2_PIN, TX2_PIN);
}

void loop() {
  // Check if there is data available from the HC-12
  if (hc12.available()) {
    // Read the incoming string until a newline character is received
    String receivedData = hc12.readStringUntil('\n');
    receivedData.trim(); // Clean up any extra whitespace

    // Find the position of the comma
    int commaIndex = receivedData.indexOf(',');
    
    // Make sure the comma exists before trying to parse
    if (commaIndex > 0) {
      // Extract the temperature and humidity strings
      String tempString = receivedData.substring(0, commaIndex);
      String humString = receivedData.substring(commaIndex + 1);
      
      // Convert the strings back to float values
      float t = tempString.toFloat();
      float h = humString.toFloat();

      // Print the received and parsed data to the Serial Monitor
      Serial.println("--------------------");
      Serial.print("Data Received: ");
      Serial.println(receivedData);
      Serial.print("Temperature: ");
      Serial.print(t);
      Serial.println(" *C");
      Serial.print("Humidity: ");
      Serial.print(h);
      Serial.println(" %");
    }
  }
}