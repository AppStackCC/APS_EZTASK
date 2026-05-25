/*
  APS_EZTASK — Basic example
  Blink the built-in LED every 500 ms and print a heartbeat every 2 seconds,
  without using delay(). Call run() in loop().
*/
#include <aps_eztask.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 2  // many ESP32 dev boards expose the on-board LED on GPIO2
#endif

// Up to 4 tasks.
APS_EZTASK tasks(4);

void blink() {
  static bool on = false;
  on = !on;
  digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
}

void heartbeat() {
  Serial.print("uptime ms: ");
  Serial.println(millis());
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);

  tasks.add(blink, 500);            // every 0.5 s (enabled by default)
  tasks.add(heartbeat, 2000);       // every 2 s
  // intervals are uint32_t, so long periods work too, e.g. 600000 = 10 min.

  tasks.start();
}

void loop() {
  tasks.run();   // dispatches any due tasks; never blocks
}
