// Definição dos pinos de controle (endereço) do Multiplexador CD74HC4067
// O CD74HC4067 usa 4 pinos (S0, S1, S2, S3) para 16 canais (0 a 15).
const int S0 = D5; // D5 (GPIO14) - Bit 0
const int S1 = D6; // D6 (GPIO12) - Bit 1
const int S2 = D7; // D7 (GPIO13) - Bit 2
const int S3 = D8; // D8 (GPIO15) - Bit 3 (NOVO PINO!)

// Array com os pinos de seleção para facilitar o endereçamento.
const int pinosSelecao[] = {S0, S1, S2, S3};
const int NUM_PINOS_SELECAO = 4;

// Pino de entrada analógica da NodeMCU.
const int pinoAnalogicoNodeMCU = A0; 

// Definição dos canais do multiplexador onde os sensores estão conectados (Cx).
const int CANAL_GASES = 0;   // C0
const int CANAL_UMIDADE = 1; // C1

void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.println("\nIniciando leitura de sensores via multiplexador CD74HC4067...");

  // Configura os 4 pinos de controle do multiplexador como saída
  for (int i = 0; i < NUM_PINOS_SELECAO; i++) {
    pinMode(pinosSelecao[i], OUTPUT);
  }

  // Configura o pino A0 da NodeMCU (entrada analógica)
  pinMode(pinoAnalogicoNodeMCU, INPUT);
}

void loop() {
  // 1. Leitura do Sensor de Gases
  int valorGases = lerCanalMultiplexador(CANAL_GASES);
  
  // 2. Leitura do Sensor de Umidade
  int valorUmidade = lerCanalMultiplexador(CANAL_UMIDADE);

  // 3. Imprime os resultados no Serial Monitor
  Serial.print("Leitura do Sensor de Gases (C");
  Serial.print(CANAL_GASES);
  Serial.print("): ");
  Serial.println(valorGases);

  Serial.print("Leitura do Sensor de Umidade (C");
  Serial.print(CANAL_UMIDADE);
  Serial.print("): ");
  Serial.println(valorUmidade);

  // Adiciona um atraso para não sobrecarregar o Serial Monitor
  delay(2000); 
}

// Função que configura os pinos S0-S3 para selecionar o canal desejado e lê o valor.
int lerCanalMultiplexador(int canal) {
  // Define o estado (HIGH/LOW) dos 4 pinos de seleção com base no número do canal
  for (int i = 0; i < NUM_PINOS_SELECAO; i++) {
    // Usa bitRead para obter o i-ésimo bit (0, 1, 2, ou 3) do número do canal
    digitalWrite(pinosSelecao[i], bitRead(canal, i));
  }
  
  // Pequeno atraso para o multiplexador se estabilizar
  delayMicroseconds(5); 

  // Faz a leitura analógica no pino A0 da NodeMCU
  return analogRead(pinoAnalogicoNodeMCU);
}