// The output_handler is handle the output of the Machine learning model
// It uses the Arduino's built-in LED to visually represent the output of the model (y_value)
// by adjusting the LED's brightness.

#include<algorithm>  // Used for general-purpose C++ functionality (std::min, std::max)

#include "Arduino.h" // Used for Arduino-specific functionality (pinMode, analogWrite...)
#include "constants.h"
#include "output_handler.h"
#include "tensorflow/lite/micro/micro_log.h"

// The pin of the Arduino's built-in LED
int led = LED_BUILTIN;

// Flag used to prevent redundant initialization(setup) of hardware or resoureces in this case the built-in LED
bool initialized = false;

void HandleOutput(float x_value, float y_value){

  //Do this only once
  if(!initialized){
    // Set the LED pin to output
    pinMode(led, OUTPUT);
    initialized = true;
  }

  // Calculate the brightness of the LED
  int brightness = (int)(127.5f * (y_value + 1));

  // Clamp the brightness value
  int brightness_clamped = std::min(255, std::max(0, brightness));

  // Set the brightness of the LED
  analogWrite(led, brightness_clamped);

  // Log the current x_value and brightness value
  MicroPrintf("x_value: %f;  brightness: %d\n", x_value, brightness);
  delay(100);
}
