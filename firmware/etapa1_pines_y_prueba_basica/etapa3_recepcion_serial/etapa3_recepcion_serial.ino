// ETAPA 3: Recepcion de datos por Serial con el protocolo <izq,der>
// Ejemplo de mensaje: <50,-30>  -> izquierdo 50, derecho -30
// Objetivo: validar el parseo SIN mover los motores.
// Prueba: abrir el Monitor Serie a 115200 y enviar mensajes como <50,-30>
// NOTA: los Serial.print son solo para esta etapa de prueba; en la version final se quitan
//       porque el mismo puerto serial se usa para recibir los datos del ESP32.

int velIzq = 0;
int velDer = 0;

char buffer[24];
byte indice = 0;
bool recibiendo = false;

void setup() {
  Serial.begin(115200);
  Serial.println("Etapa 3 lista. Envia <izq,der>");
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '<') {                       // inicio de mensaje
      recibiendo = true;
      indice = 0;
    } else if (c == '>' && recibiendo) {  // fin de mensaje
      buffer[indice] = '\0';
      recibiendo = false;

      int izq = 0, der = 0;
      if (sscanf(buffer, "%d,%d", &izq, &der) == 2) {
        velIzq = constrain(izq, -100, 100);
        velDer = constrain(der, -100, 100);
        Serial.print("izq = ");
        Serial.print(velIzq);
        Serial.print("  der = ");
        Serial.println(velDer);
      } else {
        Serial.println("Mensaje invalido");
      }
    } else if (recibiendo) {              // guardar caracteres del mensaje
      if (indice < sizeof(buffer) - 1) {
        buffer[indice++] = c;
      } else {
        recibiendo = false;               // mensaje demasiado largo: se descarta
      }
    }
  }
}
