/*###################################
 *  Bibliotecas
 *###################################*/
#include <Wire.h> // Biblioteca utilizada para fazer a comunicação com o I2C
#include <LiquidCrystal_I2C.h> // Biblioteca utilizada para fazer a comunicação com o display 20x4 

/*###################################
 *  Variáveis
 *###################################*/
#define pressButton 4
#define detectButton 6
#define turnButton 7
LiquidCrystal_I2C lcd(0x27, 16, 2);
unsigned long time = 0;
unsigned long timeSerial;
int CLK = 1;
int DT = 1;
float pulso = 1;
int estadoAnteriorCLK;


/*###################################
 *  Inicialização
 *###################################*/
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.clear();
}


void loop() {
  time = millis();
  CLK = digitalRead(turnButton);
  DT = digitalRead(detectButton);

  if(CLK != estadoAnteriorCLK)  {
    if(CLK != DT) {
      pulso++;
    }
    else {
      pulso--;
    }
  }

  lcd.setCursor(1, 0); lcd.print("Rotacao: "); lcd.print(pulso); lcd.print("     ");


  if(time - timeSerial >= 50) {

    Serial.print("Pulsos = ");
    Serial.println(pulso);
    timeSerial = time;
  }

  estadoAnteriorCLK = CLK;
}
