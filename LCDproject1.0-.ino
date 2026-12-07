
/*###################################
 *  Bibliotecas
 *###################################*/
#include <Wire.h> // Biblioteca utilizada para fazer a comunicação com o I2C
#include <LiquidCrystal_I2C.h> // Biblioteca utilizada para fazer a comunicação com o display 20x4
#include <RotaryEncoder.h>  //Biblioteca utilizada para fazer a contagem correta do encoder rotatório

/*###################################
 *  Variáveis
 *###################################*/
#define pressButton 4
LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long time = 0;
unsigned long timeSerial;
int pos;
int posAnter;

RotaryEncoder encoder(02, 03, RotaryEncoder::LatchMode::FOUR3);

void checkPosition()  {
  encoder.tick();
}

/*###################################
 *  Inicialização
 *###################################*/
void setup() {
  Serial.begin(9600);

  attachInterrupt(digitalPinToInterrupt(02), checkPosition, CHANGE);
  attachInterrupt(digitalPinToInterrupt(03), checkPosition, CHANGE);  
  pinMode(pressButton, INPUT_PULLUP);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.print("Rotacao: ");
}


void loop() {
  time = millis();
  pos = encoder.getPosition();

  if(pos != posAnter)  {
    posAnter = pos;
    lcd.setCursor(9, 0);  lcd.print(pos); lcd.print("      ");
  }
}
