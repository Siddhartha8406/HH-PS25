#include <SoftwareSerial.h>

#include "DHT.h"



// --- DHT Sensor Configuration ---

#define DHTTYPE DHT11

#define DHTPIN 10



// --- HC-12 Module Configuration ---

// Connect the HC-12 TX pin to Arduino pin 4 (RX)

// Connect the HC-12 RX pin to Arduino pin 5 (TX)

SoftwareSerial hc12(4, 5);  // RX, TX



// Initialize the DHT sensor

DHT dht(DHTPIN, DHTTYPE);



void setup() {

  // Start hardware serial for debugging on the Serial Monitor

  Serial.begin(9600);

  Serial.println("DHT11 Transmitter with HC-12");



  // Start the HC-12 serial port (default baud rate is 9600)

  hc12.begin(9600);
  // Begin the DHT sensor communication

  dht.begin();
}



void loop() {

  // Wait a few seconds between measurements.

  delay(2000);



  float h = dht.readHumidity();

  float t = dht.readTemperature()*10;



  if (isnan(h) || isnan(t)) {

    Serial.println("Failed to read from DHT sensor!");

    return;
  }



  // Create a comma-separated string for easy parsing

  // FORMAT: "temperature,humidity"

  String dataToSend = String(h) + "," + String(t);


  // Send the data over the HC-12 module

  hc12.println(dataToSend);



  // Also print to the local Serial Monitor to confirm what was sent

  Serial.print("Sending: ");

  Serial.println(dataToSend);
}