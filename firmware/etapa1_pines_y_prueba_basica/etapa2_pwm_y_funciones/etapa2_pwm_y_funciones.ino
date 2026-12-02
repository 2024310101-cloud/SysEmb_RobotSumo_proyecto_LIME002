// ETAPA 2: Control de velocidad con PWM y funciones moverMotor / actualizarMotores
// Objetivo: manejar cada motor con un valor de -100 a 100 (signo = sentido, magnitud = velocidad).

// Pines del driver DRV8833 (todos con PWM)
const int IZQ_A = 3;   // D3
const int IZQ_B = 11;  // D11
const int DER_A = 5;   // D5
const int DER_B = 6;   // D6

// velocidad: -100 (atras maximo) ... 0 (paro) ... 100 (adelante maximo)
void moverMotor(int pinA, int pinB, int velocidad) {
  int pwm = map(abs(velocidad), 0, 100, 0, 255);

  if (velocidad > 0) {
    analogWrite(pinA, pwm);
    digitalWrite(pinB, LOW);
  } else if (velocidad < 0) {
    digitalWrite(pinA, LOW);
    analogWrite(pinB, pwm);
  } else {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, LOW);
  }
}

void actualizarMotores(int izq, int der) {
  moverMotor(IZQ_A, IZQ_B, izq);
  moverMotor(DER_A, DER_B, der);
}

void setup() {
  pinMode(IZQ_A, OUTPUT);
  pinMode(IZQ_B, OUTPUT);
  pinMode(DER_A, OUTPUT);
  pinMode(DER_B, OUTPUT);

  actualizarMotores(0, 0);
}

void loop() {
  // Secuencia de prueba (ruedas en el aire)
  actualizarMotores(50, 50);     // adelante a media velocidad
  delay(2000);
  actualizarMotores(100, 100);   // adelante a toda velocidad
  delay(2000);
  actualizarMotores(100, -100);  // giro sobre su eje (derecha)
  delay(1500);
  actualizarMotores(-100, 100);  // giro sobre su eje (izquierda)
  delay(1500);
  actualizarMotores(-60, -60);   // reversa
  delay(2000);
  actualizarMotores(0, 0);       // paro
  delay(2000);
}
