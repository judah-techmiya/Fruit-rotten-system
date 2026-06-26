#define S0 5   // D1
#define S1 4   // D2
#define S2 0   // D3
#define S3 2   // D4
#define sensorOut 14 // D5

// ------------------ LEDs ------------------
#define LED_UNRIPE 12   // D6
#define LED_MIDRIPE 13  // D7
#define LED_RIPE 15     // D8
#define LED_DISEASED 16 // D0

// ------------------ Gas Sensors (Analog Reads) ------------------
#define MQ7_A A0    // Analog Pin shared
#define MQ135_A A0  // (We read alternatingly)

int redValue, greenValue, blueValue;
int mq7Value, mq135Value;

void setup() {
  Serial.begin(115200);

  pinMode(S0, OUTPUT); pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT); pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  pinMode(LED_UNRIPE, OUTPUT);
  pinMode(LED_MIDRIPE, OUTPUT);
  pinMode(LED_RIPE, OUTPUT);
  pinMode(LED_DISEASED, OUTPUT);

  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.println("Fruit Ripeness + Disease Detection System Ready ✅");
}

void loop() {

  // ------- Read Color -------
  redValue = readColor(LOW, LOW);
  greenValue = readColor(HIGH, HIGH);
  blueValue = readColor(LOW, HIGH);

  // ------- Read Gases -------
  mq7Value = analogRead(MQ7_A);
  delay(5);
  mq135Value = analogRead(MQ135_A);

  Serial.print("RGB: ");
  Serial.print(redValue); Serial.print(",");
  Serial.print(greenValue); Serial.print(",");
  Serial.print(blueValue);

  Serial.print("  | MQ7: ");
  Serial.print(mq7Value);
  Serial.print("  | MQ135: ");
  Serial.println(mq135Value);

  classifyFruit(redValue, greenValue, blueValue, mq7Value, mq135Value);
  Serial.println("--------------------------------");

  delay(1000);
}

int readColor(int s2State, int s3State) {
  digitalWrite(S2, s2State);
  digitalWrite(S3, s3State);
  delay(50);
  return pulseIn(sensorOut, LOW);
}

void classifyFruit(int r, int g, int b, int mq7, int mq135) {

  digitalWrite(LED_UNRIPE, LOW);
  digitalWrite(LED_MIDRIPE, LOW);
  digitalWrite(LED_RIPE, LOW);
  digitalWrite(LED_DISEASED, LOW);

  // ---------- Disease Detection ----------
  if (mq7 > 450 || mq135 > 400) {
    Serial.println("🚨 DISEASED: Rot/Mold gases detected!");
    digitalWrite(LED_DISEASED, HIGH);
    return;
  }

  // ---------- Ripeness Detection ----------
  if (g < r && g < b) {
    Serial.println("✅ UNRIPE (Green)");
    digitalWrite(LED_UNRIPE, HIGH);
  }
  else if (r < g && g < b) {
    Serial.println("🍋 MID-RIPE (Yellowish)");
    digitalWrite(LED_MIDRIPE, HIGH);
  }
  else if (r < g && r < b) {
    Serial.println("🍎 RIPE (Reddish)");
    digitalWrite(LED_RIPE, HIGH);
  }
  else {
    Serial.println("❓ UNKNOWN → Move closer / Adjust light");
  }
}
