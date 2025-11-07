// Greenhouse Monitoring System (Wokwi / Arduino UNO)
// Modes:
//   - AUTO SIM MODE (default): generates smooth temp/humidity for demo/testing
//   - SENSOR MODE: reads DHT22 (use Wokwi sliders or a real sensor)
// Toggle by holding pushbutton on D2 (LOW = SENSOR MODE).
// LED on D9 shows temperature via PWM brightness (cool = dim, hot = bright).

#include <DHT.h>
#include <math.h>

// ----- Pins -----
#define DHTPIN   3          // DHT22 signal pin
#define DHTTYPE  DHT22
#define BTN_PIN  2          // pushbutton to GND (INPUT_PULLUP)
#define LED_PIN  9          // PWM LED

// ----- Serial -----
#define BAUD     115200

DHT dht(DHTPIN, DHTTYPE);
float t_sim_time = 0.0;     // for AUTO SIM waveform

// Configure mapping range for brightness
const int   TEMP_MIN_C = 20;   // maps to LED 0
const int   TEMP_MAX_C = 40;   // maps to LED 255

void setup() {
  Serial.begin(BAUD);
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();
  Serial.println(F("Greenhouse Monitoring System"));
  Serial.println(F("Hold button (D2) -> SENSOR MODE, release -> AUTO SIM MODE"));
}

void loop() {
  const bool sensorMode = (digitalRead(BTN_PIN) == LOW);  // pressed -> SENSOR
  float tempC = NAN, hum = NAN;

  if (sensorMode) {
    // --- SENSOR MODE: read real DHT22 (or Wokwi sliders) ---
    tempC = dht.readTemperature();
    hum   = dht.readHumidity();

    if (isnan(tempC) || isnan(hum)) {
      Serial.println(F("SENSOR MODE | DHT read failed (check wiring/sliders)"));
      delay(800);
      return;
    }
  } else {
    // --- AUTO SIM MODE: generate smooth changing environment ---
    tempC = 30.0 + 10.0 * sin(t_sim_time / 8.0);   // ~20–40 °C
    hum   = 55.0 + 25.0 * cos(t_sim_time / 10.0);  // ~30–80 %
    t_sim_time += 1.0;
  }

  // Map temperature to LED brightness
  int led = map((int)tempC, TEMP_MIN_C, TEMP_MAX_C, 0, 255);
  led = constrain(led, 0, 255);
  analogWrite(LED_PIN, led);

  // Telemetry over UART
  if (sensorMode) Serial.print(F("SENSOR MODE | "));
  else            Serial.print(F("AUTO SIM MODE | "));

  Serial.print(F("Temp: "));      Serial.print(tempC, 2); Serial.print(F(" °C,  "));
  Serial.print(F("Humidity: "));  Serial.print(hum, 1);   Serial.print(F(" %,  "));
  Serial.print(F("LED Brightness: ")); Serial.println(led);

  delay(800);
}
