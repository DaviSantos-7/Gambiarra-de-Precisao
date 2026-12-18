
# Eletrônica
## 1. Visão geral
O sistema eletrônico do carrinho é responsável pelo processamento dos comandos, pelo acionamento dos motores e pela alimentação dos componentes necessários ao seu funcionamento.

O circuito utiliza um ESP32 como controlador principal e uma ponte H L298N para controlar os dois motores DC.

## 2. Principais componentes

- **ESP32:** microcontrolador responsável por receber e processar os comandos enviados pelo computador.
- Ponte H L298N: módulo responsável pelo acionamento dos motores e pelo controle do sentido de rotação.
- Motores DC: responsáveis pela movimentação do carrinho.
- Baterias: fornecem a energia necessária para o funcionamento do sistema.
- Fios e conexões: realizam a ligação elétrica entre os componentes.

## 3. Diagrama elétrico:

O diagrama elétrico representa as conexões entre os componentes do carrinho, mostrando a integração do ESP32, da ponte H L298N, das baterias e dos motores.

### Diagrama do circuito:

[Visualizar diagrama elétrico (PDF)](eletronica/diagrama-eletrico.pdf)

## 4. Funcionamento do sistema

O ESP32 recebe os comandos enviados pelo computador e realiza o processamento das informações.

Em seguida, os sinais de controle são enviados à ponte H L298N, que controla o acionamento dos motores DC. Dessa forma, é possível controlar a movimentação do carrinho.

As baterias fornecem a alimentação elétrica necessária para o funcionamento dos componentes do veículo.

## 5. Montagem e testes

Durante a montagem, foram realizadas as conexões entre o ESP32, a ponte H, os motores e o sistema de alimentação.

Ao longo dos testes, também foram identificados e corrigidos problemas nas conexões elétricas, contribuindo para melhorar a estabilidade do funcionamento do carrinho.




