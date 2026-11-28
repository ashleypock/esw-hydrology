volatile double volume;

// IRAM_ATTR allows stored data to be read from internal ram rather than flash memory, 
// which is important when retrieving the volume instantaneously. 
void IRAM_ATTR pulse()   // measure the quantity of square wave pulses
{
  volume += 1.0 / 150.0; // 150 pulses = 1L (refer to product specification）
}

void setup() {
  Serial.begin(115200);  
  volume = 0; 
  pinMode(25, INPUT_PULLUP); 
  attachInterrupt(digitalPinToInterrupt(25), pulse, RISING);  // DIGITAL Pin D25: Interrupt 0
}

void loop() {
  Serial.print("Volume:");
  Serial.print(volume);
  Serial.println("   L");
  delay(500);
}
