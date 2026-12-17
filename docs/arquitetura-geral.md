# Arquitetura geral:

Documentação da arquitetura geral do veículo, seus principais subsistemas e interfaces


## 1. Visão geral do Projeto:
O projeto consiste no desenvolvimento de um carrinho controlado remotamente, utilizando a estrutura física de um carrinho de controle remoto como base.
O sistema utiliza um microcontrolador ESP32, uma ponte H L298N, motores elétricos, baterias e uma câmera para captura e transmissão de imagens.

O controle do carrinho será realizado por meio de um volante, que permitirá ao operador comandar os movimentos do veículo. A comunicação entre a interface de controle e o carrinho acontecerá utilizando o protocolo MQTT, permitindo o envio e recebimento de informações pela rede.

A câmera será responsável por transmitir imagens do ambiente, possibilitando que o operador acompanhe visualmente o percurso do carrinho.

## 2. Principais Subsistemas

### 2.1. Subsistema de Controle
- **ESP32:** responsável pelo processamento dos comandos e pelo controle geral do carrinho.
- **Volante e pedais:** utilizado como dispositivo de entrada para controlar a direção e a movimentação do veículo.
- **Computador:** Recebe os comandos enviados pela interface de controle por meio da comunicação MQTT.

### 2.2. Subsistema de Comunicação
- **Bluetooth:** utilizado para conectar o volante e os pedais ao computador.

- **Wi-Fi:** utilizado para estabelecer a comunicação entre o computador e o ESP32.

- **MQTT e UDP:** utilizados na comunicação do sistema, conforme a configuração dos programas desenvolvidos.

### 2.3. Subsistema de Visão
- **Celular embarcado:** instalado no carrinho para capturar e transmitir imagens.

- **Transmissão de vídeo:** permite que o piloto acompanhe visualmente o percurso durante a condução.

### 2.4. Subsistema de Potência
- **Baterias de 3 V:** responsáveis pelo fornecimento de energia ao sistema.
- **Ponte H L298N:** responsável pelo acionamento dos motores, permitindo controlar seus sentidos de rotação.

### 2.5. Subsistema Mecânico
- **Chassi:** estrutura física reaproveitada de um carrinho de controle remoto.
- **Motores elétricos:** responsáveis pela movimentação do veículo.
- **Rodas:** permitem o deslocamento do carrinho.
- **Suportes e fixações:** utilizados para acomodar os componentes eletrônicos e o celular.

## 3. Arquitetura de Funcionamento

O funcionamento do carrinho ocorre por meio da integração dos sistemas de controle, comunicação, potência e transmissão de vídeo.

O piloto realiza os comandos utilizando o volante e os pedais, que estão conectados ao computador via Bluetooth. Em seguida, o computador transmite os comandos ao ESP32 por meio da rede Wi-Fi.

O ESP32 processa as informações recebidas e controla a ponte H L298N, que realiza o acionamento dos dois motores DC, permitindo a movimentação do veículo.

Paralelamente, o celular instalado no carrinho transmite imagens para o computador, auxiliando o piloto durante a condução.

O funcionamento geral do sistema ocorre da
- `software-controle.md`: programação e lógica de funcionamento.
- `materiais.md`: lista de materiais utilizados.
- `testes.md`: procedimentos e resultados dos testes.

## 4. Integração dos Sistemas

A integração dos subsistemas permite que o carrinho funcione de maneira coordenada. O sistema de controle envia os comandos, o ESP32 realiza o processamento, a ponte H aciona os motores e o celular fornece as imagens do percurso.

Essa integração foi desenvolvida e verificada durante os testes realizados pela equipe, contribuindo para a preparação do veículo para a competição.



