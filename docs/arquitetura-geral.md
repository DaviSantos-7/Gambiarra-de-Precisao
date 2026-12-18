# Arquitetura Geral

Documentação da arquitetura geral do veículo **O Rei**, seus principais subsistemas e interfaces.

## 1. Visão geral do projeto:

O projeto consiste no desenvolvimento de um carrinho controlado remotamente, utilizando a estrutura física de um carrinho de controle remoto como base. O sistema emprega um microcontrolador **ESP32**, uma ponte H **L298N**, dois motores CC, baterias e um celular embarcado para captura e transmissão de imagens.

O controle do veículo é realizado por meio de um volante e pedais, permitindo ao piloto comandar os movimentos do carrinho. A comunicação entre o sistema de controle e o ESP32 ocorre pela rede Wi-Fi (`projetoIntegrador`) utilizando o protocolo **MQTT** (`192.168.0.101:1883`), com filtro para o ID da equipe (`car_id = 9`), recebendo comandos em `dados_volante` e publicando telemetria e logs em `carro9/status` e `carro9/log`.

A câmera embarcada, operando com o aplicativo **IP Webcam**, transmite imagens do ambiente para o computador/piloto, auxiliando na condução durante o percurso.

## 2. Principais subsistemas:

### 2.1. Subsistema de controle
- **ESP32:** controlador principal, responsável pelo processamento dos comandos (loop a 100 Hz), suavização/curva de PWM e acionamento dos motores.
- **Volante e pedais:** dispositivos de entrada para controlar direção, aceleração e frenagem/ré.
- **Computador:** recebe os comandos do piloto e publica/encaminha os dados pela rede MQTT para o ESP32.

### 2.2. Subsistema de comunicação
- **Bluetooth:** utilizado para conectar o volante e os pedais ao computador (quando aplicável na estação de controle).
- **Wi-Fi:** conecta o ESP32 à rede `projetoIntegrador` para troca de mensagens com o broker MQTT.
- **MQTT:** protocolo principal utilizado no firmware atual (`06_carrinho_mqtt_sensibilidade_5.0.ino`) para receber comandos (`dados_volante`) e enviar telemetria/logs (`carro9/status` e `carro9/log`).

### 2.3. Subsistema de visão
- **Celular embarcado:** instalado no carrinho para capturar imagens do percurso.
- **Transmissão de vídeo:** realizada por meio do aplicativo **IP Webcam**, enviando o fluxo de vídeo para o computador para que o piloto acompanhe visualmente a pista (com ajuste de resolução/qualidade quando necessário para reduzir o *delay*).

### 2.4. Subsistema de potência
- **Baterias:** responsáveis pelo fornecimento de energia ao sistema. 
- **Ponte H L298N:** aciona os motores de tração (`IN1/IN2/ENA` nos pinos `21/22/23`) e de direção (`IN3/IN4/ENB` nos pinos `25/26/27`), controlando sentidos de rotação e freio ativo.

### 2.5. Subsistema mecânico
- **Chassi:** estrutura física reaproveitada de um carrinho de controle remoto.
- **Motores elétricos:** dois motores CC responsáveis por tração e direção.
- **Rodas:** garantem o deslocamento e as manobras do veículo.
- **Suportes e fixações:** acomodam o ESP32, a ponte H, as baterias e o celular.

## 3. Arquitetura de funcionamento:

O funcionamento do carrinho ocorre pela integração dos subsistemas de controle, comunicação, potência e visão:

1. O piloto atua no volante e nos pedais (conectados ao computador, via Bluetooth quando aplicável).
2. O computador envia os comandos em JSON via **MQTT** no tópico `dados_volante` (com `car_id = 9`).
3. O ESP32 processa os comandos, aplica zonas mortas, suavização e limites de PWM (incluindo o teto atual de direção), e aciona a ponte H **L298N** para movimentar o veículo.
4. Em paralelo, o ESP32 publica telemetria em `carro9/status` (a cada 200 ms) e mensagens em `carro9/log`, enquanto o celular embarcado transmite as imagens via **IP Webcam** para auxiliar o piloto.
5. Em caso de queda de Wi-Fi ou desconexão MQTT, o firmware interrompe os motores por segurança.

**Documentos relacionados:**
- `arquitetura-geral.md`: visão geral do veículo e subsistemas;
- `eletronica.md`: detalhes de alimentação, drivers e conexões elétricas;
- `mecanica.md`: estrutura, direção, montagem e arquivos técnicos (como `mecanica/chassi.pdf`);
- `software-controle.md`: programação do ESP32, comunicação MQTT e lógica de funcionamento;
- `registros.md`: galeria de registros visuais (imagens em `docs/imagens/`) com datas e observações dos testes.
- 
## 4. Integração dos sistemas:

A integração dos subsistemas permite que o carrinho opere de forma coordenada: o controle envia os comandos, o ESP32 processa e publica o status, a ponte H ativa os motores e o celular, via **IP Webcam**, fornece as imagens do percurso. Essa integração foi validada gradualmente nos testes da equipe para preparar o veículo para a competição.
