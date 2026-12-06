/* =========================================================
   8-Digit 7-Segment Controller
   Arduino UNO + GAL22V10 (Segmente)
   + GAL16V8 (3→8 Digit-Dekoder)
   50 Hz pro Digit, rotierender Multiplex
   ========================================================= */

String serialBuffer = "";

#define DIGITS 8

// -------- GAL22V10 Datenleitungen (Segmente) --------
const byte bcdPins[4] = {2, 3, 4, 5};   // BCD0..BCD3 (LSB..MSB)
const byte dpPin      = 6;
const byte mode0Pin   = 7;
const byte mode1Pin   = 8;

// -------- Digit-Selektion (3 Bit → GAL16V8) --------
const byte digSelPins[3] = {9, 10, 11}; // D0, D1, D2

// -------- MODE --------
#define MODE_BCD   0
#define MODE_MINUS 1
#define MODE_ERROR 2
#define MODE_BLANK 3

// -------- Timing --------
#define DIGIT_TIME_MS   1    // ~50 Hz pro Digit bei 5 Digits
#define BLANK_DELAY_US  2     // GAL settling time

// -------- Anzeige-Puffer --------
struct Digit {
  byte value;   // 0–9
  byte mode;    // MODE_*
  bool dp;
};

Digit display[DIGITS];

// =========================================================
// Low-Level Hardware
// =========================================================

void setBCD(byte v) {
  for (byte i = 0; i < 4; i++)
    digitalWrite(bcdPins[i], (v >> i) & 1);
}

void setMode(byte m) {
  digitalWrite(mode0Pin, m & 1);
  digitalWrite(mode1Pin, (m >> 1) & 1);
}

void selectDigit(byte d) {
  digitalWrite(digSelPins[0], d & 1);
  digitalWrite(digSelPins[1], (d >> 1) & 1);
  digitalWrite(digSelPins[2], (d >> 2) & 1);
}

void blankAllDigits() {
  setMode(MODE_BLANK);
}

// =========================================================
// Anzeige-Logik
// =========================================================

void clearDisplay() {
  for (byte i = 0; i < DIGITS; i++) {
    display[i].mode  = MODE_BLANK;
    display[i].value = 0;
    display[i].dp    = false;
  }
}

void showString(String s) {

  clearDisplay();
  s.trim();
  if (s.length() == 0) return;

  int pos = DIGITS - 1;
  bool dpNext = false;

  for (int i = s.length() - 1; i >= 0; i--) {
    char c = s[i];

    if (c == '.') {
      dpNext = true;
      continue;
    }

    if (pos < 0) break;

    if (c == '-') {
      display[pos].mode = MODE_MINUS;
    }
    else if (c >= '0' && c <= '9') {
      display[pos].mode  = MODE_BCD;
      display[pos].value = c - '0';
    }
    else {
      display[pos].mode = MODE_ERROR;
    }

    display[pos].dp = dpNext;
    dpNext = false;
    pos--;
  }
}

// =========================================================
// Serial Handling
// =========================================================

void processInput(String line) {

  int eqPos  = line.indexOf('=');
  int endPos = line.indexOf('$');

  if (eqPos < 0 || endPos < 0 || endPos <= eqPos)
    return;

  String numberPart = line.substring(eqPos + 1, endPos);
  numberPart.trim();

  float value   = numberPart.toFloat();
  long rounded  = lround(value);

  showString(String(rounded));
}

void handleSerial() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '$') {
      serialBuffer += c;
      processInput(serialBuffer);
      serialBuffer = "";
    }
    else if (c >= 32 && c <= 126) {
      serialBuffer += c;
      if (serialBuffer.length() > 50)
        serialBuffer = "";
    }
  }
}

// =========================================================
// Setup
// =========================================================

void setup() {

  for (byte i = 0; i < 4; i++)
    pinMode(bcdPins[i], OUTPUT);

  pinMode(dpPin, OUTPUT);
  pinMode(mode0Pin, OUTPUT);
  pinMode(mode1Pin, OUTPUT);

  for (byte i = 0; i < 3; i++)
    pinMode(digSelPins[i], OUTPUT);

  blankAllDigits();
  clearDisplay();

  Serial.begin(115200);
  Serial.println(F("GAL 5-Digit Display ready"));
}

// =========================================================
// Main Loop – ROTIERENDER MULTIPLEX
// =========================================================


void loop() {

  static byte currentDigit = 0;

  handleSerial();

  // 1. Segmente AUS (harte Blank-Phase)
  setMode(MODE_BLANK);
  delayMicroseconds(5);   // sehr wichtig!

  // 2. Digit auswählen
  selectDigit(currentDigit);
  delayMicroseconds(5);   // Decoder settling

  // 3. Segmentdaten setzen
  setBCD(display[currentDigit].value);
  digitalWrite(dpPin, display[currentDigit].dp);
  setMode(display[currentDigit].mode);

  // 4. Leuchtdauer
  delay(DIGIT_TIME_MS);

  // 5. nächstes Digit
  currentDigit++;
  if (currentDigit >= DIGITS)
    currentDigit = 0;
}

