// ETAPA 4: Integracion de recepcion serial + control de motores
// Los valores recibidos en <izq,der> ahora mueven los motores.
// Falta: la seguridad que frena el robot si se pierde la senal (se agrega en la etapa 5).
// PRECAUCION: sin esa seguridad, el ultimo comando queda activo. Probar con ruedas en el aire.

// Pines del driver DRV8833 (todos con PWM)
const int IZQ_A = 3;   // D3
const int IZQ_B = 11;  // D11
const int DER_A = 5;   // D5
const int DER_B = 6;   // D6

int velIzq = 0;
int velDer = 0;

char buffer[24];
byte indice = 0;
bool recibiendo = false;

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
  Serial.begin(115200);
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '<') {
      recibiendo = true;
      indice = 0;
    } else if (c == '>' && recibiendo) {
      buffer[indice] = '\0';
      recibiendo = false;

      int izq = 0, der = 0;
      if (sscanf(buffer, "%d,%d", &izq, &der) == 2) {
        velIzq = constrain(izq, -100, 100);
        velDer = constrain(der, -100, 100);
        actualizarMotores(velIzq, velDer);
      }
    } else if (recibiendo) {
      if (indice < sizeof(buffer) - 1) {
        buffer[indice++] = c;
      } else {
        recibiendo = false;
      }
    }
  }
}
