#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

const byte ROWS = 4;
const byte COLS = 8;
char keys[ROWS][COLS] = {
  {'1','2','3','H',  'A','U','C','D'},
  {'4','5','6','L',  'E','>','G','I'},
  {'7','8','9','W',  'J','K','M','N'},
  {'.','0','\n','R', 'O','P','X','S'}
};

byte rowPins[ROWS] = {13, 12, 14, 27};
byte colPins[COLS] = {26, 25, 33, 32, 19, 18, 5, 17};
Keypad kpd = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String code = "";
int v[10]; 
int tmp = 0; 

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("CPU READY");
  delay(500);
  lcd.clear();
}

void loop() {
  char k = kpd.getKey();
  if (k) {
    if (k == 'R') runCode();
    else if (k == 'X') { code = ""; lcd.clear(); }
    else { code += k; draw(); }
  }
}

void draw() {
  lcd.clear();
  String d = code;
  if (d.length() > 80) d = d.substring(d.length() - 80);
  for (int i = 0; i < 4; i++) {
    lcd.setCursor(0, i);
    if (i * 20 < d.length()) lcd.print(d.substring(i * 20, (i + 1) * 20));
  }
}

void runCode() {
  lcd.clear();
  int acc = 0; 
  
  for (int i = 0; i < code.length(); i++) {
    char c = code[i];

    if (isdigit(c)) {
      String n = "";
      while(i < code.length() && isdigit(code[i])) {
        n += code[i++];
      }
      acc = n.toInt();
      if (i < code.length()) c = code[i];
    }

    switch (c) {
      case 'H': pinMode(acc, OUTPUT); digitalWrite(acc, 1); break;
      case 'L': pinMode(acc, OUTPUT); digitalWrite(acc, 0); break;
      case 'W': delay(acc); break;
      case 'S': delay(acc * 1000); break;
      case 'I': pinMode(acc, INPUT); break;
      case 'O': pinMode(acc, OUTPUT); break;
      case 'A': tmp = analogRead(acc); break;
      case 'M': Serial.println(acc == 0 ? tmp : acc); break;
      case 'V': v[acc % 10] = tmp; break;
      case 'U': tmp = v[acc % 10]; break;
      case 'E': if(tmp != acc) { while(i < code.length() && code[i] != 'N') i++; } break;
      case '>': if(tmp <= acc) { while(i < code.length() && code[i] != 'N') i++; } break;
      case 'G': i = -1; break; 
      case 'C': lcd.clear(); break;
      case 'D': lcd.clear(); lcd.print("T:"); lcd.print(tmp); lcd.setCursor(0,1); lcd.print("A:"); lcd.print(acc); delay(1000); break;
      case 'J': tmp += acc; break; 
      case 'K': tmp -= acc; break; 
    }
    
    if (kpd.getKey() == 'X') { lcd.clear(); lcd.print("STOPPED"); delay(1000); break; }
    yield(); 
  }
  draw();
}
