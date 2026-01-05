int PinTrigger = 2;
int PinEcho = 3;

float TempoEcho = 0;
const float VelocidadeSom_mporus = 0.000340; // 340m/s em m/us

void setup() {
  pinMode(PinTrigger, OUTPUT);
  digitalWrite(PinTrigger, LOW);

  pinMode(PinEcho, INPUT);

  Serial.begin(115200); // mais rápido para exportar dados
  delay(100);

  Serial.println("tempo_ms,distancia_m");
}

void loop() {
  DisparaPulsoUltrassonico();

  // mede o tempo em microsegundos
  TempoEcho = pulseIn(PinEcho, HIGH, 30000UL); // timeout de 30ms

  if (TempoEcho == 0) {
    // caso o sensor não leia nada
    Serial.print(millis());
    Serial.println(",NA");
  } else {
    float distancia = CalculaDistancia(TempoEcho);

    // saída em CSV para gráficos
    Serial.print(millis());
    Serial.print(",");
    Serial.println(distancia, 4);
  }

  delay(50); // 20 leituras por segundo
}

void DisparaPulsoUltrassonico() {
  digitalWrite(PinTrigger, LOW);
  delayMicroseconds(2);

  digitalWrite(PinTrigger, HIGH);
  delayMicroseconds(10);

  digitalWrite(PinTrigger, LOW);
}

float CalculaDistancia(float tempo_us) {
  return (tempo_us * VelocidadeSom_mporus) / 2.0;
}
