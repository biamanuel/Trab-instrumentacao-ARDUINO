// Define o pino PWM conectado ao gate do MOSFET
const int pinoMosfet = 10;

// Variável para armazenar o valor do PWM (0 = desligado, 255 = vazão máxima)
int vazaoBomba = 0;

void setup() {
  // Configura o pino 10 como saída de sinal
  pinMode(pinoMosfet, OUTPUT);
  
  // Inicializa a comunicação serial a 9600 bps
  Serial.begin(9600);
  
  // Mensagem inicial no Monitor Serial
  Serial.println("--- Controle de Bomba Iniciado ---");
  Serial.println("Digite um valor de 0 (desligado) a 255 (vazão maxima):");
  
  // Garante que a bomba comece desligada por segurança
  analogWrite(pinoMosfet, 0); 
}

void loop() {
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
}