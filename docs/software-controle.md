# Software e controle:
A programação do carrinho está sendo desenvolvida na Arduino IDE, utilizando o microcontrolador ESP32. O desenvolvimento é realizado por etapas, começando pelos testes individuais dos componentes e avançando para a implementação do sistema de controle do veículo.

Inicialmente, foram desenvolvidos códigos para testar o acionamento dos motores DC por meio da ponte H (L298N), responsável pelo controle dos motores. Esses testes envolvem os comandos de movimento para frente e para trás, a variação de velocidade e o acionamento do sistema de direção.

Paralelamente, estão sendo realizados testes de comunicação entre o celular e o ESP32, com o objetivo de permitir o controle remoto do carrinho. A integração entre os comandos de comunicação, tração e direção faz parte do desenvolvimento do sistema de controle do veículo.

## 1. Teste inicial da ponte H:
O primeiro código foi desenvolvido para testar o acionamento de um motor DC utilizando o driver L298N, responsável por controlar o sentido de rotação e a velocidade do motor. O programa utiliza os pinos GPIO 21 e GPIO 22 do ESP32 para definir o sentido de rotação, enquanto o GPIO 23 é utilizado para controlar a velocidade por meio do sinal PWM.

Durante a execução, o motor realiza os movimentos de avanço e ré, aumentando gradualmente a velocidade até o valor máximo configurado e, em seguida, reduzindo-a até parar. Esse procedimento permite observar o comportamento do motor nos dois sentidos de rotação.

**Arquivo:** `01_Teste_PonteH_ESP32.ino`

## 2. Teste da ponte H com funções de controle:

Após o teste inicial, foi desenvolvido um segundo código para organizar o acionamento dos motores em funções específicas. Essa estrutura facilita a reutilização dos comandos de movimento e a evolução da programação do carrinho.

O código permite organizar as ações de avanço, ré e parada, utilizando os pinos de controle do ESP32 conectados à ponte H L298N. Essa etapa contribui para tornar o programa mais organizado e facilitar a integração com outros sistemas.

**Arquivo:** `02_PonteH_Funcoes_.ino`

## 3. Desenvolvimento do sistema de direção:

O sistema de direção foi desenvolvido como uma etapa separada, com o objetivo de permitir o controle da orientação do carrinho. Nessa fase, foram organizados os comandos e as conexões necessários para controlar o mecanismo de direção por meio do ESP32.

A separação entre os testes de tração e de direção facilita a identificação de possíveis falhas antes da integração dos sistemas.

**Arquivo:** `03_Direcao_.ino`

## 4. Controle do carrinho via Bluetooth:

Após os testes individuais, foi desenvolvido um código para integrar os comandos de tração e direção com a comunicação Bluetooth. A proposta é permitir que o usuário envie comandos pelo celular, que são recebidos pelo ESP32 e interpretados pelo programa para controlar os movimentos do carrinho.

O código utiliza a biblioteca `BluetoothSerial.h` e configura o nome Bluetooth do dispositivo como `O_Rei_BT`.

Os comandos são organizados por letras, permitindo selecionar movimentos como avanço, ré, esquerda, direita e parada. O sistema também prevê comandos combinados para controlar a movimentação do veículo.

A integração permite reunir, em um único programa, a comunicação com o celular e o acionamento dos sistemas de tração e direção.

**Arquivo:** `04_Controle_Bluetooth_ESP32.ino`

## 5. Testes e validação:

O desenvolvimento foi realizado de forma progressiva, começando pelos testes de acionamento dos motores e avançando para a integração dos sistemas de controle.

Entre as etapas registradas estão os testes da ponte H, os testes do sistema de direção, a comunicação Bluetooth entre o celular e o ESP32 e o primeiro teste de movimentação do carrinho no chão, utilizando baterias.

Os testes permitem observar o funcionamento dos componentes e identificar ajustes necessários para melhorar a resposta do veículo aos comandos.

A validação completa do sistema depende da continuidade dos testes de tração, direção, comunicação e dirigibilidade.

## 6. Controle do carrinho via MQTT:

Após os testes individuais dos motores e do sistema de direção, foi desenvolvido um código para integrar os sistemas de tração e direção por meio da comunicação MQTT. Nessa etapa, o ESP32 recebe os comandos enviados pelo sistema de controle, interpreta os valores do volante, acelerador e realiza o acionamento dos motores de acordo com as informações recebidas.

A comunicação é realizada por meio da rede Wi-Fi, utilizando as bibliotecas WiFi.h, PubSubClient.h e ArduinoJson.h. O ESP32 conecta-se ao broker MQTT e recebe as mensagens publicadas no tópico dados_volante, contendo informações como o identificador do veículo (car_id), a posição do volante, do acelerador.

O controle da tração é realizado por meio da ponte H L298N, utilizando os pinos GPIO 21, 22 e 23 do ESP32 para controlar o motor traseiro. O sistema permite controlar o movimento para frente e para trás, variar a velocidade de acordo com a posição do acelerador e realizar a frenagem do veículo.

Já o sistema de direção utiliza os pinos GPIO 25, 26 e 27, responsáveis pelo acionamento do motor dianteiro. O programa interpreta os valores recebidos do volante para determinar o sentido da direção, permitindo movimentos para a esquerda e para a direita. Também foram implementados ajustes de sensibilidade, zona morta e suavização dos comandos, buscando melhorar a resposta do veículo durante a condução.

Outro recurso implementado foi o controle da velocidade dos motores por meio de sinais PWM. Na tração, a intensidade do acionamento varia conforme o comando do acelerador, enquanto a direção utiliza um valor de PWM configurado para manter a força de acionamento. O programa também possui uma lógica de controle para evitar a inversão imediata entre os movimentos de avanço e ré.

Além do recebimento dos comandos, o código possui um sistema de telemetria que envia informações de funcionamento para o sistema de visualização. Esses dados incluem os valores recebidos do volante, acelerador e freio, o estado da direção, os valores de PWM dos motores e a intensidade do sinal Wi-Fi. As informações são publicadas em tópicos MQTT específicos do veículo.

Também foi implementado um mecanismo de segurança que interrompe o acionamento dos motores quando ocorre a desconexão da comunicação MQTT ou da rede Wi-Fi. Dessa forma, o sistema reúne os principais comandos de movimentação e permite acompanhar informações do funcionamento do veículo durante os testes.

**Arquivo:** `06_carrinho_mqtt_sensibilidade_5.0.ino`

## 7.  Testes e validação:

Após a implementação do controle via MQTT, foram realizados testes de movimentação para avaliar a integração entre os sistemas de direção, tração e comunicação. Durante essa etapa, foram identificadas necessidades de ajustes na sensibilidade do volante, na resposta do acelerador e na intensidade do acionamento dos motores.

Os testes também envolveram a verificação do funcionamento da direção nos dois sentidos, a resposta do veículo aos comandos de aceleração e frenagem e a estabilidade da comunicação entre o sistema de controle e o ESP32.

Essas verificações permitem identificar falhas mecânicas e eletrônicas, realizar ajustes na programação e aprimorar a dirigibilidade do carrinho.
