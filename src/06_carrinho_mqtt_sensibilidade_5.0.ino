#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>   // ArduinoJson versao 7

// ==========================================
// 1. CONFIGURACOES WI-FI E BROKER MQTT
const char* ssid = "projetoIntegrador";
const char* password = "integrador";

const char* mqtt_server = "192.168.0.101";
const int mqtt_port = 1883;

const char* topicoVolante = "dados_volante";
const int CAR_ID_ESPERADO = 9;

// Topicos de saida
String topicoStatus;
String topicoLog;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long ultimaTentativaMQTT = 0;
bool mqttEstavaConectado = false;

// ==========================================
// 2. PINOS DOS MOTORES

// TRACAO - MOTOR TRASEIRO
const int IN1 = 21;
const int IN2 = 22;
const int ENA = 23;

// DIRECAO - MOTOR DIANTEIRO
const int IN3 = 25;
const int IN4 = 26;
const int ENB = 27;

// ==========================================
// 3. PARAMETROS AJUSTAVEIS

// --- Volante ---
const float GANHO_VOLANTE = 5.0f;  // volante chega ao comando maximo em +0.14 ou -0.14
const float DZ_DIRECAO_LIGA = 0.04f;
const float DZ_DIRECAO_DESLIGA = 0.025f;
const float EXPO_DIRECAO = 1.4f;
const int PWM_DIRECAO_MIN = 240;  // direcao sempre em PWM maximo
const int PWM_DIRECAO_MAX = 240;
const float TAU_VOLANTE_MS = 50.0f;

// --- Pedais ---
const float DZ_ACELERADOR = 0.04f;
const float DZ_FREIO = 0.04f;
const int PWM_TRACAO_MIN = 100;
const int PWM_FRENTE_MAX = 255;   // aumentado de 168
const int PWM_RE_MAX = 255;
const float EXPO_ACELERADOR = 1.2f;
const float TAU_ACEL_SOBE_MS = 90.0f;
const float TAU_ACEL_DESCE_MS = 40.0f;
const float TAU_FREIO_MS = 25.0f;

// --- Re pelo pedal de freio ---
const bool RE_PELO_FREIO = true;
const unsigned long TEMPO_PARADA_MS = 600;
const unsigned long PAUSA_INVERSAO_MS = 120;

// --- Loop de controle ---
const unsigned long PASSO_CONTROLE_MS = 10;  // 100 Hz

// NAO HA TIMEOUT POR AUSENCIA DE MENSAGEM MQTT.
// Os ultimos valores recebidos permanecem ativos ate chegar um novo comando.
// A parada por desconexao MQTT continua habilitada.

// Debug no Serial
const bool DEBUG_SERIAL = true;
unsigned long ultimoPrintSerial = 0;

// Telemetria
const unsigned long INTERVALO_STATUS = 200;
unsigned long ultimoStatus = 0;
float ultimoVolante = 0;
float ultimoAcelerador = 0;
float ultimoFreio = 0;
int pwmTracao = 0;       // positivo = frente, negativo = re
int pwmFreio = 0;
int pwmDirecao = 0;      // positivo = direita, negativo = esquerda
int estadoDirecao = 0;   // -1 esquerda, 0 parado, 1 direita

// Estado interno do controle
float alvoVolante = 0, alvoAcelerador = 0, alvoFreio = 0;
float volanteSuave = 0, acelSuave = 0, freioSuave = 0;
bool direcaoAtiva = false;
int sentidoAtual = 0;    // 1 frente, -1 re, 0 nenhum
unsigned long inversaoAte = 0;
unsigned long ultimoAvancoMs = 0;
unsigned long ultimoMovMs = 0;
bool reArmado = false;
unsigned long ultimoPasso = 0;

// ==========================================
// 4. LOG (Serial + MQTT)
void logMQTT(const String& msg) {
  Serial.println(msg);
  if (client.connected()) {
    client.publish(topicoLog.c_str(), msg.c_str());
  }
}

// ==========================================
// 5. FUNCOES DE MOVIMENTO

void frente(int pwm) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, constrain(pwm, 0, 255));
  pwmTracao = constrain(pwm, 0, 255);
  pwmFreio = 0;
}

void re(int pwm) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, constrain(pwm, 0, 255));
  pwmTracao = -constrain(pwm, 0, 255);
  pwmFreio = 0;
}

// Freio ativo: IN1 e IN2 em HIGH
void freiar(int pwm) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, constrain(pwm, 0, 255));
  pwmTracao = 0;
  pwmFreio = constrain(pwm, 0, 255);
}

void pararTracao() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
  pwmTracao = 0;
  pwmFreio = 0;
}

void esquerda(int pwm) {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, constrain(pwm, 0, 255));
}

void direita(int pwm) {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, constrain(pwm, 0, 255));
}

void pararDirecao() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);
}

void pararTudo() {
  pararTracao();
  pararDirecao();

  estadoDirecao = 0;
  pwmDirecao = 0;
  ultimoVolante = 0;
  ultimoAcelerador = 0;
  ultimoFreio = 0;

  alvoVolante = 0;
  alvoAcelerador = 0;
  alvoFreio = 0;

  volanteSuave = 0;
  acelSuave = 0;
  freioSuave = 0;

  direcaoAtiva = false;
  sentidoAtual = 0;
  inversaoAte = 0;
  reArmado = false;

  ultimoAvancoMs = millis();
  ultimoMovMs = millis();
  ultimoPasso = millis();
}

// ==========================================
// 6. CONTROLE DO CARRO

float suavizar(float atual, float alvo, float dtMs,
               float tauSobe, float tauDesce) {
  float tau = (fabs(alvo) > fabs(atual)) ? tauSobe : tauDesce;
  return atual + (alvo - atual) * (dtMs / (tau + dtMs));
}

// Remove a zona morta e reescala o restante para 0..1
float aplicarZonaMorta(float v, float zona) {
  float a = fabs(v);
  if (a <= zona) {
    return 0.0f;
  }
  return constrain((a - zona) / (1.0f - zona), 0.0f, 1.0f);
}

// norm 0..1 -> PWM entre pwmMin e pwmMax com curva expo
int curvaPwm(float norm, int pwmMin, int pwmMax, float expo) {
  if (norm <= 0.0f) {
    return 0;
  }
  return (int)round(pwmMin + powf(norm, expo) * (pwmMax - pwmMin));
}

int converterParaPwm(float valorNormalizado) {
  float limitado = constrain(fabs(valorNormalizado), 0.0f, 1.0f);
  return (int)round(limitado * 255.0f);
}

// Chamado quando chega mensagem valida: atualiza os valores-alvo
void receberControles(float volante, float acelerador, float freio) {
  ultimoVolante = volante;
  ultimoAcelerador = acelerador;
  ultimoFreio = freio;

  alvoVolante = constrain(volante * GANHO_VOLANTE, -1.0f, 1.0f);
  alvoAcelerador = constrain(acelerador, -1.0f, 1.0f);
  alvoFreio = constrain(freio, 0.0f, 1.0f);
}

// DIRECAO: proporcional ao volante, com suavizacao, curva e histerese
void atualizarDirecao(float dtMs) {
  volanteSuave = suavizar(volanteSuave, alvoVolante,
                          dtMs, TAU_VOLANTE_MS, TAU_VOLANTE_MS);

  float av = fabs(volanteSuave);

  if (direcaoAtiva) {
    if (av < DZ_DIRECAO_DESLIGA) {
      direcaoAtiva = false;
    }
  } else if (av > DZ_DIRECAO_LIGA) {
    direcaoAtiva = true;
  }

  if (!direcaoAtiva) {
    pararDirecao();
    estadoDirecao = 0;
    pwmDirecao = 0;
    return;
  }

  float norm = aplicarZonaMorta(volanteSuave, DZ_DIRECAO_DESLIGA);
  int pwm = curvaPwm(norm, PWM_DIRECAO_MIN,
                     PWM_DIRECAO_MAX, EXPO_DIRECAO);

  if (volanteSuave < 0.0f) {
    esquerda(pwm);
    estadoDirecao = -1;
    pwmDirecao = -pwm;
  } else {
    direita(pwm);
    estadoDirecao = 1;
    pwmDirecao = pwm;
  }
}

// TRACAO: acelerador, freio e re
void atualizarTracao(float dtMs, unsigned long agora) {
  acelSuave = suavizar(acelSuave, alvoAcelerador,
                       dtMs, TAU_ACEL_SOBE_MS, TAU_ACEL_DESCE_MS);
  freioSuave = suavizar(freioSuave, alvoFreio,
                        dtMs, TAU_FREIO_MS, TAU_FREIO_MS);

  float acel = aplicarZonaMorta(acelSuave, DZ_ACELERADOR);
  float freio = aplicarZonaMorta(freioSuave, DZ_FREIO);

  bool praFrente = (acelSuave > 0.0f) && (acel > 0.0f);
  bool praTras = (acelSuave < 0.0f) && (acel > 0.0f);

  // Arma a re apos o carro ficar parado e o freio ser liberado
  if (praFrente) {
    ultimoAvancoMs = agora;
    reArmado = false;
  } else if (freio == 0.0f &&
             (agora - ultimoAvancoMs) > TEMPO_PARADA_MS) {
    reArmado = true;
  }

  int alvoPwm = 0;  // positivo = frente, negativo = re

  if (freio > 0.0f) {
    bool reComFreio = RE_PELO_FREIO && reArmado &&
                      !praFrente && !praTras;

    if (reComFreio) {
      alvoPwm = -curvaPwm(freio, PWM_TRACAO_MIN,
                          PWM_RE_MAX, EXPO_ACELERADOR);
    } else {
      freiar(converterParaPwm(freio));
      sentidoAtual = 0;
      return;
    }
  } else if (praFrente) {
    alvoPwm = curvaPwm(acel, PWM_TRACAO_MIN,
                       PWM_FRENTE_MAX, EXPO_ACELERADOR);
  } else if (praTras) {
    alvoPwm = -curvaPwm(acel, PWM_TRACAO_MIN,
                        PWM_RE_MAX, EXPO_ACELERADOR);
  }

  int sentidoDesejado = (alvoPwm > 0) - (alvoPwm < 0);

  if (sentidoDesejado == 0) {
    pararTracao();
    if (agora - ultimoMovMs > TEMPO_PARADA_MS) {
      sentidoAtual = 0;
    }
    return;
  }

  // Pausa curta ao inverter frente <-> re
  if (sentidoAtual != 0 && sentidoDesejado != sentidoAtual) {
    sentidoAtual = 0;
    inversaoAte = agora + PAUSA_INVERSAO_MS;
  }

  if ((long)(inversaoAte - agora) > 0) {
    pararTracao();
    return;
  }

  sentidoAtual = sentidoDesejado;
  ultimoMovMs = agora;

  if (alvoPwm > 0) {
    frente(alvoPwm);
  } else {
    re(-alvoPwm);
  }
}

// Roda a 100 Hz, mesmo entre mensagens MQTT.
// Os ultimos valores recebidos ficam mantidos ate chegar outro comando.
void atualizarControle(unsigned long agora) {
  if (agora - ultimoPasso < PASSO_CONTROLE_MS) {
    return;
  }

  float dtMs = (float)(agora - ultimoPasso);
  if (dtMs > 50.0f) {
    dtMs = 50.0f;
  }
  ultimoPasso = agora;

  atualizarDirecao(dtMs);
  atualizarTracao(dtMs, agora);
}

// ==========================================
// 7. RECEBIMENTO E PARSE DO JSON MQTT

void callback(char* topic, byte* payload, unsigned int length) {
  if (strcmp(topic, topicoVolante) != 0) {
    return;
  }

  JsonDocument doc;
  DeserializationError erro = deserializeJson(doc, payload, length);

  if (erro) {
    static unsigned long ultimoLogErro = 0;
    if (millis() - ultimoLogErro > 1000) {
      ultimoLogErro = millis();
      logMQTT(String("Erro JSON em dados_volante: ") + erro.c_str());
    }
    return;
  }

  // Le car_id como numero ou texto.
  // Se o campo nao existir, assume que a mensagem e para este carro.
  int carId = CAR_ID_ESPERADO;
  JsonVariant campoId = doc["car_id"];

  if (campoId.is<int>()) {
    carId = campoId.as<int>();
  } else if (campoId.is<const char*>()) {
    carId = atoi(campoId.as<const char*>());
  } else if (campoId.is<float>()) {
    carId = (int)campoId.as<float>();
  }

  if (carId != CAR_ID_ESPERADO) {
    static unsigned long ultimoLogIgnorado = 0;
    if (millis() - ultimoLogIgnorado > 2000) {
      ultimoLogIgnorado = millis();
      Serial.print("Mensagem para car_id ");
      Serial.print(carId);
      Serial.print(" ignorada (o meu e ");
      Serial.print(CAR_ID_ESPERADO);
      Serial.println(")");
    }
    return;
  }

  float volante = doc["volante"] | 0.0f;
  float acelerador = doc["acelerador"] | 0.0f;
  float freio = doc["freio"] | 0.0f;

  if (DEBUG_SERIAL && millis() - ultimoPrintSerial > 250) {
    ultimoPrintSerial = millis();
    Serial.print("car_id: ");
    Serial.print(carId);
    Serial.print(" | volante: ");
    Serial.print(volante, 3);
    Serial.print(" | acelerador: ");
    Serial.print(acelerador, 3);
    Serial.print(" | freio: ");
    Serial.println(freio, 3);
  }

  receberControles(volante, acelerador, freio);
}

// ==========================================
// 8. TELEMETRIA PARA O CELULAR

float arredondar(float v) {
  return roundf(v * 1000.0f) / 1000.0f;
}

void publicarStatus() {
  if (!client.connected()) {
    return;
  }

  if (millis() - ultimoStatus < INTERVALO_STATUS) {
    return;
  }
  ultimoStatus = millis();

  JsonDocument doc;
  doc["car_id"] = CAR_ID_ESPERADO;
  doc["volante"] = arredondar(ultimoVolante);
  doc["acelerador"] = arredondar(ultimoAcelerador);
  doc["freio"] = arredondar(ultimoFreio);
  doc["direcao"] = estadoDirecao;
  doc["pwm_tracao"] = pwmTracao;
  doc["pwm_freio"] = pwmFreio;
  doc["pwm_direcao"] = pwmDirecao;
  doc["timeout"] = false;  // timeout por ausencia de mensagem desativado
  doc["rssi"] = WiFi.RSSI();
  doc["uptime_s"] = millis() / 1000;

  char buffer[320];
  serializeJson(doc, buffer, sizeof(buffer));
  client.publish(topicoStatus.c_str(), buffer);
}

// ==========================================
// 9. CONEXAO WI-FI E MQTT

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a rede Wi-Fi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  espClient.setNoDelay(true);

  Serial.println("\nWi-Fi conectado com sucesso!");
  Serial.print("Endereco IP do ESP32 (carro ");
  Serial.print(CAR_ID_ESPERADO);
  Serial.print("): ");
  Serial.println(WiFi.localIP());
}

void conectarMQTT() {
  if (client.connected()) {
    return;
  }

  if (millis() - ultimaTentativaMQTT < 5000) {
    return;
  }

  ultimaTentativaMQTT = millis();
  Serial.print("Conectando ao Broker MQTT...");

  String clientId = "ESP32-Carro" + String(CAR_ID_ESPERADO) + "-";
  clientId += String(random(0xffff), HEX);

  if (client.connect(clientId.c_str())) {
    Serial.println(" Conectado!");
    client.subscribe(topicoVolante);

    logMQTT("ESP32 carro " + String(CAR_ID_ESPERADO) +
            " conectado | IP " + WiFi.localIP().toString() +
            " | inscrito em " + String(topicoVolante));
  } else {
    Serial.print(" Falha MQTT, codigo rc=");
    Serial.print(client.state());
    Serial.println(". Tentando novamente em 5 segundos...");
  }
}

// ==========================================
// 10. SETUP E LOOP

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  pararTudo();

  topicoStatus = "carro" + String(CAR_ID_ESPERADO) + "/status";
  topicoLog = "carro" + String(CAR_ID_ESPERADO) + "/log";

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  client.setBufferSize(512);

  Serial.println("Sistema iniciado!");
}

void loop() {
  // Se o MQTT cair depois de estar conectado, para os motores.
  // Ao reconectar, aguarda novos comandos para voltar a movimentar.
  if (mqttEstavaConectado && !client.connected()) {
    pararTudo();
    Serial.println("MQTT desconectado. Motores parados!");
  }
  mqttEstavaConectado = client.connected();

  if (WiFi.status() == WL_CONNECTED) {
    conectarMQTT();
    client.loop();
  } else {
    // Sem Wi-Fi, tambem interrompe os motores.
    pararTudo();
  }

  unsigned long agora = millis();

  atualizarControle(agora);
  publicarStatus();
}
