/*
150 digital pulses = 1 L
measure period between each pulses
and then get flow rate (pulse / period)

attachInterrupt(digitalPinToInterrupt(pin), ISR, mode)
ISR - call the function
mode - when to trigger interupt, in this case at RISING (low to high)
*/
const int inputPin = 25; // using pin 25 on ESP32
volatile double waterFlow = 0;  
volatile double measuredWaterFlowRate = 0; 
volatile unsigned long previousTime = 0;
unsigned long currentTime = 0;
unsigned long previousPeriodTime; 

// measure time interval between current pulse and previous pulse
// liters / time interval = flow rate
// measure the previous pulse flow rate every time except for the first pulse
void IRAM_ATTR ISR() {
  waterFlow += 1.0 / 150.0;
  currentTime = millis();
  previousPeriodTime = currentTime - previousTime;
  if ((previousTime != 0) && (previousPeriodTime > 0)){
    measuredWaterFlowRate = (1.0 / 150.0) / previousPeriodTime;
  }

  previousTime = currentTime;
}

void setup() {
  Serial.begin(115200); 
  pinMode(inputPin, INPUT_PULLUP); 
  attachInterrupt(digitalPinToInterrupt(inputPin), ISR, RISING); 
}

void loop() { 
  // if no pulses arrive for more than 1 second, reset measuredWaterFlowRate. 
  if (millis() - previousTime > 1000) {
    measuredWaterFlowRate = 0;
  }

  Serial.print("Water Flow: "); 
  Serial.print(measuredWaterFlowRate, 6); // rounds value to 6 decimal places.  
  Serial.println(" L/ms"); 
  delay(500); 
}




