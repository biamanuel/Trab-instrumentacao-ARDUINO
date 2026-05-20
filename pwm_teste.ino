
#include <Wire.h>
#include "Adafruit_VL53L1X.h"

#define IRQ_PIN 2
#define XSHUT_PIN 3

Adafruit_VL53L1X vl53 = Adafruit_VL53L1X(XSHUT_PIN, IRQ_PIN);


// Define o pino PWM conectado ao gate do MOSFET
const int pinoMosfet = 10;

uint32_t last_read = 0;

// Variável para armazenar o valor do PWM (0 = desligado, 255 = vazão máxima)
int vazaoBomba = 0;

void setup() {

  Serial.begin(115200);
  while (!Serial) delay(10);

  Wire.begin();
 if (! vl53.begin(0x29, &Wire)) {
    Serial.print(F("Error on init of VL sensor: "));
    Serial.println(vl53.vl_status);
    while (1)       delay(10);
  }
  Serial.println(F("VL53L1X sensor OK!"));

  Serial.print(F("Sensor ID: 0x"));
  Serial.println(vl53.sensorID(), HEX);

  if (! vl53.startRanging()) {
    Serial.print(F("Couldn't start ranging: "));
    Serial.println(vl53.vl_status);
    while (1)       delay(10);
  }
  Serial.println(F("Ranging started"));

  // Valid timing budgets: 15, 20, 33, 50, 100, 200 and 500ms!
  vl53.setTimingBudget(500);
  Serial.print(F("Timing budget (ms): "));
  Serial.println(vl53.getTimingBudget());

  // Configura o pino 10 como saída de sinal
  pinMode(pinoMosfet, OUTPUT);
  
  
  // Mensagem inicial no Monitor Serial
  Serial.println("--- Controle de Bomba Iniciado ---");
  Serial.println("Digite um valor de 0 (desligado) a 255 (vazão maxima):");
  
  // Garante que a bomba comece desligada por segurança
  analogWrite(pinoMosfet, 0); 

  
}

void loop() {

  int16_t distance;

  if (vl53.dataReady()) {
    // new measurement for the taking!
    distance = - vl53.distance();
    // if (distance == -1) {
    //   // something went wrong!
    //   Serial.print(F("Couldn't get distance: "));
    //   Serial.println(vl53.vl_status);
    // }
     distance += 220;
    Serial.println(distance);
    
    

    // data is read out, time for another reading!
    vl53.clearInterrupt();

    last_read = millis();
  }
  // Verifica se você digitou algum valor no Monitor Serial
  if (Serial.available() > 0) {
    
    // Lê o número inteiro digitado
    vazaoBomba = Serial.parseInt();
    
    // Limpa o buffer do enter/quebra de linha que possa ter ficado
    while(Serial.available() > 0) {
      Serial.read();
    }

    // A função constrain garante que o valor não passe de 255 nem seja menor que 0
    vazaoBomba = constrain(vazaoBomba, 0, 255);

    // Envia o sinal PWM de 5V (modulado) para o pino 10
    analogWrite(pinoMosfet, vazaoBomba);

    // Confirma no painel o valor aplicado
    Serial.print("Vazão atual ajustada para: ");
    Serial.println(vazaoBomba);
    
  }
  if (millis() > last_read + 5000) {
    digitalWrite(XSHUT_PIN, LOW);
    delay(200);
    digitalWrite(XSHUT_PIN, HIGH);
    vl53.begin();
  }
}