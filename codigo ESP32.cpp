#include <Bluepad32.h>

ControllerPtr myControllers[BP32_MAX_GAMEPADS];

int velIzq = 0;
int velDer = 0;
unsigned long ultimoEnvioNano = 0;

void onConnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl;
      break;
    }
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr;
      break;
    }
  }
  velIzq = 0;
  velDer = 0;
}

void procesarControl(ControllerPtr ctl) {
  int avanceRaw = ctl->axisY();
  int giroRaw = (abs(ctl->axisRX()) > abs(ctl->axisX())) ? ctl->axisRX() : ctl->axisX();

  if (abs(avanceRaw) < 45) avanceRaw = 0;
  if (abs(giroRaw) < 45)   giroRaw = 0;

  int avance = map(avanceRaw, -512, 511, 100, -100);
  int giro   = map(giroRaw, -512, 511, -100, 100);

  velIzq = constrain(avance + giro, -100, 100);
  velDer = constrain(avance - giro, -100, 100);
}

void setup() {
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.forgetBluetoothKeys();
}

void loop() {
  bool dataUpdated = BP32.update();
  bool hayControlConectado = false;

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    ControllerPtr ctl = myControllers[i];
    if (ctl && ctl->isConnected()) {
      hayControlConectado = true;
      if (dataUpdated && ctl->hasData() && ctl->isGamepad()) {
        procesarControl(ctl);
      }
    }
  }

  if (!hayControlConectado) {
    velIzq = 0;
    velDer = 0;
  }

  if (millis() - ultimoEnvioNano >= 50) {
    Serial2.print('<');
    Serial2.print(velIzq);
    Serial2.print(',');
    Serial2.print(velDer);
    Serial2.println('>');
    ultimoEnvioNano = millis();
  }
}