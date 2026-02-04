#include <Adafruit_NeoPixel.h>

//init pins and neopixels
int neoPin = 6;
int smokePin = 7;
int fanPin = 8;
int buttonPin = 9;
int onboardPin = 13;
int var = 0;

Adafruit_NeoPixel strip = Adafruit_NeoPixel(24, neoPin, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  pinMode(fanPin, OUTPUT);
  pinMode(smokePin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  strip.begin();
  strip.setBrightness(50);
  strip.show(); // Initialize all pixels to 'off'
  digitalWrite(smokePin, HIGH);
  digitalWrite(fanPin, HIGH);
  Serial.println("Ready Idle"); 
}

void loop() {

  // start idle heartbeat
  int v;
   for (int i = 0; i < 360; i++) {
     v = ((sin(i * 0.0174533) + 1) * 43);
     colorWipe(strip.Color(v, v, v), 1); // 
     strip.show();
  // read button
  int sensorVal = digitalRead(buttonPin);

  // On button Press
  if (sensorVal == LOW) {

    // Smoke on
    Serial.println("Smoke On");
    digitalWrite(smokePin, LOW);
    digitalWrite(fanPin, LOW);

    // Flame on 
    var = 0;
    while(var < 100){
      flame();
      colorWipe(strip.Color(127, 127, 127), 1);
      var++;
    }
    // Lights, Smoke off, Cool Down
    digitalWrite(smokePin, HIGH);
    digitalWrite(fanPin, HIGH);
    Serial.println("Smoke Off");
    Serial.println("Cool Down");
    delay(3000);
    Serial.println("Ready Idle");
  }
 }
}

// Fill the dots one after the other with a color
void colorWipe(uint32_t c, uint8_t wait) {
  for(uint16_t i=0; i<strip.numPixels(); i++) {
    strip.setPixelColor(i, c);
    strip.show();
    delay(wait);
  }
}


void flame() {
  int r = 210;
  int g = 96;
  int b = 12;
  for(int x = 0; x <strip.numPixels(); x++)
  {
    int flicker = random(0,40);
    int r1 = r-flicker;
    int g1 = g-flicker;
    int b1 = b-flicker;
    if(g1<0) g1=0;
    if(r1<0) r1=0;
    if(b1<0) b1=0;
    strip.setPixelColor(x,r1,g1, b1);
  }
  strip.show();
  delay(random(50,150));
}
