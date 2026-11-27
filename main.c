// ===== Semáforo principal (via principal) =====
#define red1 13
#define yellow1 12
#define green1 11


// ===== Semáforo secundário (via secundária + pedestre) =====
#define red2 10
#define yellow2 9
#define green2 8


// ===== Sensor principal (Sensor1) =====
const int trigPin = 7;
const int echoPin = 6;


// ===== Sensor secundário (Sensor2) =====
const int trigPin2 = 5;
const int echoPin2 = 4;


// ===== Botoeira de pedestre =====
const int buttonPin = 3;


// ===== Temporizações (T_Verde, T_Amarelo, T_Vermelho) =====
const unsigned long T_green    = 500;
const unsigned long T_yellow  = 200;
const unsigned long T_red = 100;   // vermelho total (segurança)


// ===== Distância para considerar "carro presente" (cm) =====
const int distLimite = 10;

// ===== Estados da FSM =====
enum Estado {
  ST_GreenRed,    // 000
  ST_YellowRed,   // 001
  ST_RedRed1,     // 010
  ST_RedGreen,    // 011
  ST_RedYellow,   // 100
  ST_RedRed2      // 101
};

Estado estadoAtual = ST_GreenRed;
unsigned long tInicio = 0;      // IniciarTimer
unsigned long tLimite = 0;      // limite selecionado (MUX)

bool sensor1 = false;
bool sensor2 = false;
bool botao   = false;           // memorizado até ser atendido

// ---------- Datapath ----------
void IniciarTimer(unsigned long limite) {
  tInicio = millis();
  tLimite = limite;
}

bool timeout() {
  return (millis() - tInicio) >= tLimite;
}

void setSinais(bool r1, bool y1, bool g1, bool r2, bool y2, bool g2) {
  digitalWrite(red1, r1);
  digitalWrite(yellow1, y1);
  digitalWrite(green1, g1);
  digitalWrite(red2, r2);
  digitalWrite(yellow2, y2);
  digitalWrite(green2, g2);
}

// Entra em um estado: aplica saídas (LEDs) e inicia o timer
void entrarEstado(int e) {
  estadoAtual = (Estado)e;
  switch (estadoAtual) {
    case ST_GreenRed:   setSinais(0,0,1, 1,0,0); IniciarTimer(T_green);    break;
    case ST_YellowRed:  setSinais(0,1,0, 1,0,0); IniciarTimer(T_yellow);  break;
    case ST_RedRed1:    setSinais(1,0,0, 1,0,0); IniciarTimer(T_red); break;
    case ST_RedGreen:   setSinais(1,0,0, 0,0,1); IniciarTimer(T_green);    break;
    case ST_RedYellow:  setSinais(1,0,0, 0,1,0); IniciarTimer(T_yellow);  break;
    case ST_RedRed2:    setSinais(1,0,0, 1,0,0); IniciarTimer(T_red); break;
  }
  Serial.print("Estado: ");
  Serial.println(estadoAtual);
}


void setup(){
  pinMode(red1, OUTPUT);
  pinMode(yellow1, OUTPUT);
  pinMode(green1, OUTPUT);
  pinMode(red2, OUTPUT);
  pinMode(yellow2, OUTPUT);
  pinMode(green2, OUTPUT);


  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(buttonPin, INPUT);


  Serial.begin(9600);
  
  entrarEstado(ST_GreenRed);   // estado padrão: verde principal / vermelho secundário
}

// Retorna true se houver carro à frente do sensor
bool lerSensor(int trig, int echo) { 
  long duration, distance;
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  duration = pulseIn(echo, HIGH);
  distance = (duration * 0.034) / 2;
  
  if (duration == 0) {return false;} 
  if (distance < 10) {return true;}
  else {return false;}
}

void loop() {
  // --- Entradas ---
  sensor1 = lerSensor(trigPin, echoPin);     // carro na via principal
  sensor2 = lerSensor(trigPin2, echoPin2);   // carro na via secundária

  // Botoeira memorizada até ser atendida (ignora enquanto a secundária/pedestre já está aberta)
  if (digitalRead(buttonPin) == HIGH && estadoAtual != ST_RedGreen) {
    botao = true;
  }

  // --- Transições da FSM ---
  switch (estadoAtual) {

    case ST_GreenRed:
      // Principal fica aberta enquanto não houver demanda na secundária/pedestre
      if (timeout() && (sensor2 || botao)) {
        entrarEstado(ST_YellowRed);
      }
      break;

    case ST_YellowRed:
      if (timeout()) entrarEstado(ST_RedRed1);
      break;

    case ST_RedRed1:
      if (timeout()) {
        botao = false;                // pedido de pedestre atendido
        entrarEstado(ST_RedGreen);
      }
      break;

    case ST_RedGreen:
      // Secundária fica aberta enquanto só ela tiver carro; volta se a principal tiver
      // carro esperando ou se a secundária esvaziou
      if (timeout() && (sensor1 || !sensor2)) {
        entrarEstado(ST_RedYellow);
      }
      break;

    case ST_RedYellow:
      if (timeout()) entrarEstado(ST_RedRed2);
      break;

    case ST_RedRed2:
      if (timeout()) entrarEstado(ST_GreenRed);
      break;
  }
}
