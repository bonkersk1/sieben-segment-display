/* =========================================================
   Dual 8-Digit 7-Segment Controller
   Arduino MEGA 2560
   GAL22V10 (Segmente) + GAL16V8 (Digit-Dekoder)
   Double Buffer Display Engine
   Serial: @id/index=value$
   kleinere ID -> Display 1
   größere  ID -> Display 2
   ========================================================= */

#define DIGITS 8

// ===================== MODES =====================
#define MODE_BCD   0
#define MODE_MINUS 1
#define MODE_ERROR 2
#define MODE_BLANK 3

// ===================== TIMING =====================
#define DIGIT_TIME_MS  1
#define BLANK_US       5

// ===================== DISPLAY STRUCT =====================
struct Digit {
  byte value;
  byte mode;
  bool dp;
};

Digit front1[DIGITS], back1[DIGITS];
Digit front2[DIGITS], back2[DIGITS];

volatile bool swap1 = false;
volatile bool swap2 = false;

// ===================== SERIAL =====================
String serialBuffer = "";

long idLow = 0, idHigh = 0;
long valLow = 0, valHigh = 0;
bool haveLow = false, haveHigh = false;

// ===================== DISPLAY 1 PINS =====================
const byte bcd1[4]    = {2,3,4,5};
const byte dp1        = 6;
const byte mode1a     = 7;
const byte mode1b     = 8;
const byte digSel1[3] = {9,10,11};

// ===================== DISPLAY 2 PINS =====================
const byte bcd2[4]    = {25,27,29,31};
const byte dp2        = 33;
const byte mode2a     = 35;
const byte mode2b     = 37;
const byte digSel2[3] = {39,41,43};
// =========================================================
// LOW LEVEL
// =========================================================

void setBCD(const byte *p, byte v){
  for(byte i=0;i<4;i++)
    digitalWrite(p[i], (v >> i) & 1);
}

void setMode(byte a, byte b, byte m){
  digitalWrite(a, m & 1);
  digitalWrite(b, (m >> 1) & 1);
}

void selectDigit(const byte *p, byte d){
  digitalWrite(p[0], d & 1);
  digitalWrite(p[1], (d >> 1) & 1);
  digitalWrite(p[2], (d >> 2) & 1);
}

// =========================================================
// DISPLAY LOGIC
// =========================================================

void clearBuf(Digit *buf){
  for(byte i=0;i<DIGITS;i++){
    buf[i].mode  = MODE_BLANK;
    buf[i].value = 0;
    buf[i].dp    = false;
  }
}

void showString(Digit *buf, String s){
  clearBuf(buf);
  s.trim();
  if(s.length() == 0) return;

  int pos = DIGITS - 1;
  bool dpNext = false;

  for(int i = s.length() - 1; i >= 0 && pos >= 0; i--){
    char c = s[i];

    if(c == '.'){
      dpNext = true;
      continue;
    }

    if(c == '-'){
      buf[pos].mode = MODE_MINUS;
    }
    else if(c >= '0' && c <= '9'){
      buf[pos].mode  = MODE_BCD;
      buf[pos].value = c - '0';
    }
    else {
      buf[pos].mode = MODE_ERROR;
    }

    buf[pos].dp = dpNext;
    dpNext = false;
    pos--;
  }
}

// =========================================================
// SERIAL PARSER
// =========================================================

void processLine(String l){
  int at  = l.indexOf('@');
  int eq  = l.indexOf('=');
  int dol = l.indexOf('$');

  if(at < 0 || eq < 0 || dol < 0 || eq <= at) return;

  long id   = l.substring(at + 1, eq).toInt();
  float f  = l.substring(eq + 1, dol).toFloat();
  long val = lround(f);

  if(!haveLow){
    idLow = id;
    valLow = val;
    haveLow = true;
    showString(back1, String(valLow));
    swap1 = true;
    return;
  }

  if(id == idLow){
    valLow = val;
    showString(back1, String(valLow));
    swap1 = true;
    return;
  }

  if(!haveHigh){
    idHigh = id;
    valHigh = val;
    haveHigh = true;
  }
  else if(id == idHigh){
    valHigh = val;
  }
  else if(id < idLow){
    idHigh = idLow; valHigh = valLow;
    idLow  = id;    valLow  = val;
  }
  else if(id > idHigh){
    idHigh = id;    valHigh = val;
  }

  showString(back1, String(valLow));
  showString(back2, String(valHigh));
  swap1 = swap2 = true;
}

void handleSerial(){
  while(Serial.available()){
    char c = Serial.read();

    if(c == '$'){
      serialBuffer += c;
      processLine(serialBuffer);
      serialBuffer = "";
    }
    else if(c >= 32 && c <= 126){
      serialBuffer += c;
      if(serialBuffer.length() > 64)
        serialBuffer = "";
    }
  }
}

// =========================================================
// SETUP
// =========================================================

void setup(){
  byte pins[] = {
    2,3,4,5,6,7,8,9,10,11,
    25,27,29,31,33,35,37,39,41,43
  };

  for(byte i=0;i<sizeof(pins);i++)
    pinMode(pins[i], OUTPUT);

  clearBuf(front1); clearBuf(back1);
  clearBuf(front2); clearBuf(back2);

  Serial.begin(115200);
  Serial.println(F("Dual 8-Digit Display ready"));
}

// =========================================================
// MAIN LOOP – ROTIERENDER MULTIPLEX
// =========================================================

void loop(){
  static byte d = 0;

  handleSerial();

  if(swap1){ memcpy(front1, back1, sizeof(front1)); swap1 = false; }
  if(swap2){ memcpy(front2, back2, sizeof(front2)); swap2 = false; }

  // ---------- DISPLAY 1 ----------
  setMode(mode1a, mode1b, MODE_BLANK);
  delayMicroseconds(BLANK_US);
  selectDigit(digSel1, d);
  delayMicroseconds(BLANK_US);
  setBCD(bcd1, front1[d].value);
  digitalWrite(dp1, front1[d].dp);
  setMode(mode1a, mode1b, front1[d].mode);

  // ---------- DISPLAY 2 ----------
  setMode(mode2a, mode2b, MODE_BLANK);
  delayMicroseconds(BLANK_US);
  selectDigit(digSel2, d);
  delayMicroseconds(BLANK_US);
  setBCD(bcd2, front2[d].value);
  digitalWrite(dp2, front2[d].dp);
  setMode(mode2a, mode2b, front2[d].mode);

  delay(DIGIT_TIME_MS);

  d++;
  if(d >= DIGITS) d = 0;
}
