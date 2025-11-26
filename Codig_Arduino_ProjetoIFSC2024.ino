#include <DHT.h>//Inclui a biblioteca DHT Sensor Library
#define DHTPIN 2//Pino digital 2 conectado ao DHT11
#define DHTTYPE DHT11//DHT 11
int i = 0;//contador
int ledLDR = 3;
int sensorLDR = A0; //Porta do Sensor LDR
int sensorUmid = A1; //Porta do Sensor Capacitivo de Umidade do solo
int medida = 600; //medida usada como base para acender o led do sensor LDR
int medida1 = 600; //medida base para acender o led do sensor de umidade

DHT dht(DHTPIN, DHTTYPE);//Inicializando o objeto dht do tipo DHT passando como parâmetro o pino (DHTPIN) e o tipo do sensor (DHTTYPE)

void setup() {
  pinMode(sensorLDR, INPUT_PULLUP);//inicializando a porta do LDR
  pinMode(sensorUmid, INPUT_PULLUP);//inicializando a porta do Sensor Capacitivo
  pinMode(ledLDR, OUTPUT); //inicializa a porta do led
  Serial.begin(9600);//Inicializa a comunicação serial
  dht.begin();//Inicializa o sensor DHT11
}

void loop() {
  delay(3000);//Intervalo de um segundo entre as medições

  float h = dht.readHumidity();//lê o valor da umidade e armazena na variável h do tipo float
  int t = dht.readTemperature();//lê o valor da temperatura e armazena na variável t do tipo int

  if (isnan(h) || isnan(t)) {//Verifica se a umidade ou temperatura são ou não um número
    return;//Caso não seja, retorna
  }

  Serial.print("Umidade: ");//Imprime no monitor serial a mensagem "Umidade: "
  Serial.print(h);//Imprime na serial o valor da umidade
  Serial.println("%");//Imprime na serial o caractere "%" e salta para a próxima linha
  Serial.print("Temperatura: ");//Imprime no monitor serial a mensagem "Temperatura: "
  Serial.print(t);//Imprime na serial o valor da temperatura
  Serial.println("°C ");//Imprime no monitor serial "ºC" e salta para a próxima linha
  Serial.println("=============================");
  medida = analogRead(sensorLDR);
  Serial.println("Sensor LDR: " + medida); //printando o valor do sensor LDR
  if(medida > 600){
    digitalWrite(ledLDR, HIGH); //se ficar escuro, led acende
  } else {
    digitalWrite(ledLDR, LOW);//se não, apaga
  }
  Serial.println("=============================");
  medida1 = analogRead(sensorUmid);
  Serial.println("Sensor de umidade do solo: " + medida1); //printando o valor do sensor de capacitivo umidade 
  if(medida1 > 650){
    digitalWrite(ledLDR, HIGH); //se ficar seco, led acende
  } else {
    digitalWrite(ledLDR, LOW);//se não, apaga
  }
  Serial.println("=============================");
  Serial.print("Leitura: ");
  Serial.println(i);//quantidade de leituras realizadas
  i++;//incremento do contador
  Serial.println("=============================");
}
