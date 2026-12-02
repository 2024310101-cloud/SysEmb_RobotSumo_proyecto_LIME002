// ETAPA 1: Definicion de pines del driver DRV8833 y prueba basica de giro
// Objetivo: comprobar que el cableado es correcto y que cada motor gira en ambos sentidos.
// IMPORTANTE: hacer la prueba con las ruedas en el aire.

// Pines del driver DRV8833 (todos con PWM)
const int IZQ_A = 3;   // D3
const int IZQ_B = 11;  // D11
const int DER_A = 5;   // D5
const int DER_B = 6;   // D6

void setup() {
  pinMode(IZQ_A, OUTPUT);
  pinMode(IZQ_B, OUTPUT);
  pinMode(DER_A, OUTPUT);
  pinMode(DER_B, OUTPUT);

  // Arranque seguro: todo apagado
  digitalWrite(IZQ_A, LOW);
  digitalWrite(IZQ_B, LOW);
  digitalWrite(DER_A, LOW);
  digitalWrite(DER_B, LOW);
}

void loop() {
  // Motor izquierdo adelante 2 s
  digitalWrite(IZQ_A, HIGH);
  digitalWrite(IZQ_B, LOW);
  delay(2000);

  // Motor izquierdo atras 2 s
  digitalWrite(IZQ_A, LOW);
  digitalWrite(IZQ_B, HIGH);
  delay(2000);

  // Motor izquierdo parado
  digitalWrite(IZQ_A, LOW);
  digitalWrite(IZQ_B, LOW);
  delay(1000);

  // Motor derecho adelante 2 s
  digitalWrite(DER_A, HIGH);
  digitalWrite(DER_B, LOW);
  delay(2000);

  // Motor derecho atras 2 s
  digitalWrite(DER_A, LOW);
  digitalWrite(DER_B, HIGH);
  delay(2000);

  // Motor derecho parado
  digitalWrite(DER_A, LOW);
  digitalWrite(DER_B, LOW);
  delay(1000);
}
