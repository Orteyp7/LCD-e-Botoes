
//  ----------‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾-----------
//               Bibliotecas
//  ----------_⋀_⋀_⋀_⋀_⋀_⋀_⋀_-----------


#include <Wire.h>               // Biblioteca utilizada para fazer a comunicação com o I2C
#include <LiquidCrystal_I2C.h>  // Biblioteca utilizada para fazer a comunicação com o display 20x4
#include <RotaryEncoder.h>      //Biblioteca utilizada para fazer a contagem correta do encoder rotatório


//  ----------‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾-----------
//               Variáveis
//  ----------_⋀_⋀_⋀_⋀_⋀_⋀_-----------


#define pressButton 4
LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long time = 0;
unsigned long timeSerial;
unsigned long timeBounce;
float P = 1.0, I = 0.5, D = 0.0;
int clickButton = 1;
int clickButtonAnter = 1;
int opcaoMenu;
int menu = 1;
int pos;
int posAnter;

RotaryEncoder encoder(02, 03, RotaryEncoder::LatchMode::FOUR3);

void checkPosition() {
  encoder.tick();
}


//  ----------‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾-----------
//             Setup - Inicialização
//  ----------_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_-----------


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


  //  ----------‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾⋁‾-----------
  //              Variáveis Recorrentes
  //  ----------_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_⋀_-----------


  time = millis();
  pos = encoder.getPosition();
  opcaoMenu = (abs(pos % 4));
  clickButton = digitalRead(pressButton);  // Clique do botão | 0 ou 1 |

  //  ----------------------------------------------
  if (menu == 1) {

    if (pressButton == 0 && pressButton != pressButtonAnter && time - timeBounce >= 50) {
      
    }

    if (pos != posAnter) {
      lcd.print(pos);

      posAnter = pos;
    }
  }


  if (time - timeSerial >= 60) {
    Serial.print(opcaoMenu);
    Serial.print("  |  ");
    Serial.println(clickButton);
    atualizarTelaLCD();
  }
}

void atualizarTelaLCD() {
  lcd.setCursor(0, 0);

  // Mostra a seta na linha correspondente
  switch (opcaoMenu) {
    case 0:
      lcd.print("> Iniciar");
      lcd.print("       ");
      break;
    case 1:
      lcd.print("> P: ");
      lcd.print(P);
      lcd.print("       ");
      break;
    case 2:
      lcd.print("> I: ");
      lcd.print(I);
      lcd.print("       ");
      break;
    case 3:
      lcd.print("> D: ");
      lcd.print(D);
      lcd.print("       ");
      break;
  }
}
