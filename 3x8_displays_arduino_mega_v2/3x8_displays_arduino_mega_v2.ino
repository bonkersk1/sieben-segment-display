/* =========================================================
   Triple 8-Digit 7-Segment Controller
   Arduino MEGA 2560
   GAL22V10 (Segments) + GAL16V8 (Digit Decoder)
   Double Buffered, ID-sorted output
   ========================================================= */

#define DIGITS 8
#define DISPLAYS 3

// ===================== MODES =====================
#define MODE_BCD   0
#define MODE_MINUS 1
#define MODE_ERROR 2
#define MODE_BLANK 3

// ===================== TIMING =====================
#define DIGIT_TIME_US  300 //US!
#define BLANK_US       8

// ===================== DIGIT STRUCT =====================
struct Digit {
  byte value;
  byte mode;
  bool dp;
};

// ===================== DISPLAY BUFFERS =====================
Digit front[DISPLAYS][DIGITS];
Digit back [DISPLAYS][DIGITS];
volatile bool swapReq[DISPLAYS] = {false, false, false};

// ===================== SERIAL =====================
char serialBuffer[64];
byte serialPos = 0;


// ===================== ID STORAGE =====================
struct Entry {
  long id;
  long value;
  bool valid;
};

Entry entries[DISPLAYS];

// ===================== DISPLAY 1 =====================
const byte bcd1[4] = {2,3,4,5};
const byte dp1 = 6;
const byte mode1a = 7, mode1b = 8;
const byte digSel1[3] = {9,10,11};

// ===================== DISPLAY 2 =====================
const byte bcd2[4] = {25,27,29,31};
const byte dp2 = 33;
const byte mode2a = 35, mode2b = 37;
const byte digSel2[3] = {39,41,43};

// ===================== DISPLAY 3 =====================
const byte bcd3[4] = {24,26,28,30};
const byte dp3 = 32;
const byte mode3a = 34, mode3b = 36;
const byte digSel3[3] = {38,40,42};

// =========================================================
// LOW LEVEL
// =========================================================

void setBCD(const byte *p, byte v){
  for(byte i=0;i<4;i++) digitalWrite(p[i], (v>>i)&1);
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
    buf[i].value = 0;
    buf[i].mode  = MODE_BLANK;
    buf[i].dp    = false;

  }
}

void showString(Digit *buf, const char *s){
  clearBuf(buf);

  int len = strlen(s);
  int pos = DIGITS - 1;
  bool dpNext = false;

  for(int i = len - 1; i >= 0 && pos >= 0; i--){
    char c = s[i];

    if(c == '.'){ dpNext = true; continue; }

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
// ID SORTING + BUFFER UPDATE
// =========================================================

void updateDisplays(){
  // sort entries by ID
  for(byte i=0;i<DISPLAYS-1;i++){
    for(byte j=i+1;j<DISPLAYS;j++){
      if(entries[j].valid && (!entries[i].valid || entries[j].id < entries[i].id)){
        Entry tmp = entries[i];
        entries[i] = entries[j];
        entries[j] = tmp;
      }
    }
  }

  for(byte d=0; d<DISPLAYS; d++){
    if(entries[d].valid){
      char tmp[12];
      ltoa(entries[d].value, tmp, 10);
      showString(back[d], tmp);

    } else {
      clearBuf(back[d]);
    }
    swapReq[d] = true;
  }
}



// =========================================================
// SERIAL PARSER
// =========================================================

void processLine(char *l){
  char *at = strchr(l, '@');
  char *eq = strchr(l, '=');

  if(!at || !eq || eq <= at) return;

  long id = atol(at + 1);
  float f = atof(eq + 1);
  long val = lroundf(f);

  // update or insert entry
  for(byte i=0;i<DISPLAYS;i++){
    if(entries[i].valid && entries[i].id == id){
      entries[i].value = val;
      updateDisplays();
      return;
    }
  }

  for(byte i=0;i<DISPLAYS;i++){
    if(!entries[i].valid){
      entries[i] = {id, val, true};
      updateDisplays();
      return;
    }
  }

  byte maxIdx = 0;
  for(byte i=1;i<DISPLAYS;i++)
    if(entries[i].id > entries[maxIdx].id) maxIdx = i;

  entries[maxIdx] = {id, val, true};
  updateDisplays();
}




void handleSerial(){
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '$') {
      serialBuffer[serialPos] = 0;
      processLine(serialBuffer);
      serialPos = 0;
    }
    else if (c >= 32 && c <= 126) {
      if (serialPos < sizeof(serialBuffer) - 1)
        serialBuffer[serialPos++] = c;
    }
  }
}



// =========================================================
// SETUP
// =========================================================

void setup(){
  Serial.begin(115200);

  byte pins[] = {
    2,3,4,5,6,7,8,9,10,11,
    25,27,29,31,33,35,37,39,41,43,
    24,26,28,30,32,34,36,38,40,42
  };
  
  for (byte i = 0; i < sizeof(pins) / sizeof(pins[0]); i++) {
    pinMode(pins[i], OUTPUT);
  }


  for(byte d=0; d<DISPLAYS; d++){
    clearBuf(front[d]);
    clearBuf(back[d]);
    entries[d].valid = false;
  }

  Serial.println(F("3x8 Digit Display ready"));
}

// =========================================================
// MAIN LOOP (MUX ENGINE)
// =========================================================

void loop(){
  static byte digit = 0;

  handleSerial();

  for(byte d=0; d<DISPLAYS; d++){
    if(swapReq[d]){
      memcpy(front[d], back[d], sizeof(front[d]));
      swapReq[d] = false;
    }
  }

  // DISPLAY 1
  setMode(mode1a,mode1b,MODE_BLANK);
  delayMicroseconds(BLANK_US);
  selectDigit(digSel1, digit);
  delayMicroseconds(BLANK_US);
  setBCD(bcd1, front[0][digit].value);
  digitalWrite(dp1, front[0][digit].dp);
  setMode(mode1a,mode1b, front[0][digit].mode);

  // DISPLAY 2
  setMode(mode2a,mode2b,MODE_BLANK);
  delayMicroseconds(BLANK_US);
  selectDigit(digSel2, digit);
  delayMicroseconds(BLANK_US);
  setBCD(bcd2, front[1][digit].value);
  digitalWrite(dp2, front[1][digit].dp);
  setMode(mode2a,mode2b, front[1][digit].mode);

  // DISPLAY 3
  setMode(mode3a,mode3b,MODE_BLANK);
  delayMicroseconds(BLANK_US);
  selectDigit(digSel3, digit);
  delayMicroseconds(BLANK_US);
  setBCD(bcd3, front[2][digit].value);
  digitalWrite(dp3, front[2][digit].dp);
  setMode(mode3a,mode3b, front[2][digit].mode);

  delayMicroseconds(DIGIT_TIME_US);

  digit++;
  if(digit >= DIGITS) digit = 0;
}
