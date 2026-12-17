# Gambiarra-de-Precisao

# Projeto Integrador — Competição de Carrinhos

## Equipe

**Nome da equipe:** Gambiarra de Precisão
**Veículo:** O Rei
**Turma:** Mecatrônica - IFRN Parnamirim
**Professor / Orientador:** Breno Moura

### Integrantes e áreas de atuação:

| Integrante    | Área principal | Responsabilidades                                             |
| ------------- | -------------- | ------------------------------------------------------------- |
| Davi Lucas    | Piloto         | Testes de dirigibilidade, calibração e operação               |
| José Douglas  | Mecânica       | Chassi, direção, transmissão e montagem física                |
| Lucas Gabriel | Projetista     | Arquitetura, desenhos, organização da documentação            |
| Maria Vitória | Eletricista    | Alimentação, drivers, motores, diagramas elétricos e conexões |
| Lilian Anny   | Programadora   | Código do ESP32, controle PWM soft-start e telemetria UDP     |

---

## 1. Objetivo do projeto:

Desenvolver o veículo "O Rei" para participação na Competição de Carrinhos do Projeto Integrador, percorrendo a pista conforme o regulamento e respondendo aos comandos de controle remoto.

## 2. Conceito da solução:

O veículo utiliza uma arquitetura de tração baseada em dois motores CC com acionamento diferencial, permitindo o deslocamento e o controle da direção por meio do controle independente dos motores. O ESP32 atua como controlador principal, recebendo os comandos do sistema da organização e acionando os motores conforme os comandos recebidos.

- **Arquitetura de tração:** diferencial com dois motores CC;

- **Direção:** diferencial, por controle independente dos motores;

- **Controlador principal:** ESP32;

- **Driver de motores:** módulo ponte H;

- **Câmera embarcada:** sistema de câmera instalado no veículo;

- **Estratégia de alimentação:** bateria utilizada para alimentação dos sistemas;

- **Comunicação:** comunicação sem fio com o sistema de controle da organização;

- **Recursos de automação:** controle eletrônico dos motores e processamento dos comandos pelo ESP32.
  
  ---

## 3. Arquitetura geral:

O sistema do carrinho é composto por diferentes subsistemas que trabalham em conjunto para permitir sua movimentação e controle remoto.

```text


### Esquema de funcionamento

```text
        Volante e pedais
               |
          Bluetooth
               |
               v
           Computador
               |
             Wi-Fi
               |
               v
             ESP32
               |
          Ponte H L298N
               |
          +----+----+
          |         |
       Motor 1   Motor 2

       Celular embarcado
               |
               v
       Transmissão de vídeo
               |
               v
          Computador
```

### Principais subsistemas

- **Mecânica:** chassi, rodas, motores e estrutura de fixação dos componentes.
- **Eletrônica:** ESP32, ponte H L298N, baterias e conexões elétricas.
- **Software:** programação responsável pelo processamento dos comandos e controle dos motores.
- **Controle:** volante e pedais conectados ao computador por Bluetooth.
- **Comunicação:** conexão Wi-Fi entre o computador e o ESP32.
- **Transmissão de vídeo:** celular instalado no carrinho, utilizado para transmitir imagens e auxiliar o piloto durante a condução.


---

### Sistema de controle e comunicação

O sistema de pilotagem utiliza um volante e pedais conectados
ao computador por meio de Bluetooth. O computador recebe os
comandos realizados pelo piloto e os transmite ao ESP32 por
meio da rede Wi-Fi disponibilizada pela escola.

O ESP32, conectado à mesma rede Wi-Fi, recebe e processa os
comandos enviados pelo computador. Em seguida, controla o
acionamento dos motores por meio do módulo ponte H L298N,
permitindo a movimentação do veículo.

Além disso, o carrinho possui um celular embarcado, utilizado
como câmera para transmitir imagens durante a pilotagem,
auxiliando o piloto na visualização do percurso.

## 4. Estado atual do desenvolvimento

O carrinho encontra-se com sua montagem e integração praticamente finalizadas. Os principais sistemas foram instalados e testados em conjunto, permitindo o controle do veículo por meio do volante e dos pedais, além da transmissão de vídeo pelo celular embarcado.

### Concluído:

- [x] Definição da arquitetura geral
- [x] Desenvolvimento da estrutura mecânica
- [x] Montagem do sistema eletrônico
- [x] Controle dos motores por meio do ESP32 e da ponte H
- [x] Integração dos componentes mecânicos e eletrônicos
- [x] Instalação e configuração das baterias
- [x] Conexão do volante e dos pedais ao computador via Bluetooth
- [x] Comunicação entre o computador e o ESP32 pela rede Wi-Fi
- [x] Instalação do celular para transmissão de vídeo
- [x] Testes integrados dos sistemas de controle e vídeo
- [x] Correção dos problemas identificados durante os testes

### Etapa final:

- Realização dos últimos treinos de pilotagem;
- Participação na Competição de Carrinhos do Projeto Integrador;
- Registro dos resultados e das observações após a competição.


### Em desenvolvimento:

- Atividades em andamento:

### Pendências principais:

- Finalizar a integração dos componentes mecânicos e eletrônicos do veículo;
- Ajustar o controle dos motores e a resposta aos comandos do volante;
- Realizar e aprimorar os testes de deslocamento e dirigibilidade;
- Finalizar a integração e os testes da câmera embarcada;
- Validar a comunicação entre o veículo e o sistema da organização;
- Realizar testes integrados para identificar e corrigir falhas;
- Registrar os resultados dos testes e atualizar a documentação técnica.
---

## 5. Planejamento e acompanhamento:

- [Planejamento do projeto](PLANEJAMENTO.md)
- [Registro de progresso](PROGRESSO.md)
- [Cronograma detalhado](https://drive.google.com/file/d/17hfmQDEQwMn1P48ckapg5prJT3HRXAut/view?usp=sharing)

---

## 6. Documentação técnica:

A documentação técnica do projeto está organizada na pasta `docs/`, reunindo informações sobre a arquitetura, a mecânica, a eletrônica, o software e os testes realizados.

### Documentos disponíveis:

- [Arquitetura geral](docs/arquitetura-geral.md)
- [Projeto mecânico](docs/mecanica.md)
- [Documentação eletrônica](docs/eletronica.md)
- [Software e sistema de controle](docs/software-controle.md)
- [Lista de materiais](docs/materiais.md)
- [Registros de testes](docs/testes.md)

O repositório também contém os códigos utilizados no desenvolvimento do carrinho, disponíveis na pasta `src/`.


- Arquitetura geral: ____________________
- Projeto mecânico: ____________________
- Diagrama elétrico:(https://u.easyeda.com/join?type=project&key=e7620001347fd4d8e738d9c9beec880d&inviter=182e9372f1b24b3597dec516159d0122)
- Documentação do software: ____________________
- Lista de materiais: ____________________
- Registros de testes: ____________________

---

## 7. Materiais e componentes:

| Item | Quantidade | Função |
|---|---:|---|
| ESP32 | 1 | Controlador principal do carrinho |
| Motores DC | 2 | Responsáveis pela movimentação do veículo |
| Ponte H L298N | 1 | Controla o acionamento dos motores |
| Baterias | 1 conjunto | Alimentação elétrica do carrinho |
| Celular | 1 | Transmissão de vídeo durante a pilotagem |
| Suporte para celular | 1 | Fixação do celular no carrinho |
| Volante e pedais | 1 conjunto | Controle da direção e aceleração |
| Computador | 1 | Recebimento dos comandos do piloto e comunicação com o ESP32 |
| Fios e cabos | Diversos | Conexões elétricas e montagem do sistema |

Os componentes foram utilizados durante as etapas de montagem, integração e testes do veículo.

---

## 8. Comunicação e controle do carrinho:

O sistema de controle do carrinho funciona por meio da comunicação entre o volante, os pedais, o computador e o ESP32.

O volante e os pedais são conectados ao computador via Bluetooth. A partir dos comandos realizados pelo piloto, o computador envia as informações ao ESP32 por meio da rede Wi-Fi da escola.

O ESP32 recebe e processa os comandos, controlando os motores por meio da ponte H L298N.

Além disso, o celular instalado no carrinho realiza a transmissão de vídeo para o computador, permitindo que o piloto acompanhe o percurso durante a condução.

### Etapas da comunicação:

1. O piloto realiza os comandos pelo volante e pelos pedais.
2. Os comandos são enviados ao computador via Bluetooth.
3. O computador transmite os comandos ao ESP32 pela rede Wi-Fi.
4. O ESP32 controla os motores por meio da ponte H.
5. O celular embarcado transmite as imagens para auxiliar na pilotagem.


### Comandos:

- Protocolo: UDP unicast
- Porta: 5000
- Formato: JSON em UTF-8
- Frequência nominal: 60 Hz

Formato esperado:

```json
{
  "sequencia": 123,
  "volante": 0,
  "aceleracao": 0,
  "habilitado": true
}
```

### Telemetria:

- Protocolo: MQTT 3.1.1 sobre TCP
- Porta: 1883
- Tópico previsto: `carrinhos/<equipe>/telemetria`

Os campos definitivos de telemetria serão definidos pela equipe em conjunto com os professores.

---

## 9. Testes realizados:

Os testes foram realizados ao longo do desenvolvimento do projeto, começando pelo acionamento dos motores e avançando para a integração dos sistemas de controle, comunicação e transmissão de vídeo.

| Período | Teste ou atividade | Resultado |
|---|---|---|
| 22/09/2026 | Testes dos códigos da ponte H com o kit disponibilizado pela COLAB | Acionamento inicial dos motores realizado |
| 29/09/2026 | Testes do sistema de direção | Funcionamento do sistema de direção verificado |
| 05/10/2026 | Teste de comunicação via Bluetooth entre celular e ESP32 | Comunicação testada |
| 06/10/2026 | Primeiro teste de movimentação no chão utilizando as baterias | Carrinho realizou seus primeiros movimentos sem fonte externa |
| 21/10 a 27/10/2026 | Verificação e correção das conexões elétricas | Problemas nas conexões foram corrigidos, melhorando o funcionamento do carrinho |
| 28/10 a 03/11/2026 | Testes gerais de funcionamento | Verificação da fiação e do código, com ajustes quando necessário |
| 11/11 a 17/11/2026 | Testes e adaptações na estrutura | Estrutura ajustada para acomodar melhor os componentes |
| 18/11 a 24/11/2026 | Instalação do suporte para celular e teste de vídeo | Transmissão de vídeo realizada com boa visualização |
| 25/11 a 01/12/2026 | Testes do volante, pedais e comunicação Wi-Fi | Conexão do controle ao computador e comunicação com o ESP32 estabelecidas |
| 02/12 a 08/12/2026 | Testes integrados de controle e transmissão de vídeo | Funcionamento dos sistemas em conjunto verificado |
| 09/12 a 15/12/2026 | Montagem final e correção de problemas | Ajustes realizados na fiação, conexão do controle e transmissão de vídeo |

Os testes permitiram identificar falhas, realizar correções e aprimorar o funcionamento dos diferentes sistemas do carrinho.

---

## 10. Observações:

- O projeto encontra-se em desenvolvimento e poderá sofrer alterações durante as etapas de montagem, integração e testes.
- As decisões técnicas e alterações realizadas ao longo do desenvolvimento serão registradas no repositório.
- Os resultados dos testes serão utilizados para orientar os ajustes no veículo e atualizar a documentação.
- O planejamento poderá ser atualizado conforme o andamento do projeto, com as alterações devidamente registradas no `PROGRESSO.md`.
- A equipe priorizará a validação gradual dos subsistemas antes dos testes integrados e da preparação final para a competição.


## 11. Considerações finais

O desenvolvimento do carrinho "O Rei" envolveu diferentes etapas de planejamento, montagem, programação, integração e testes.

Durante o projeto, a equipe enfrentou alguns desafios relacionados às conexões elétricas, à comunicação entre os dispositivos e ao funcionamento conjunto dos sistemas. Esses problemas foram sendo identificados e corrigidos ao longo do desenvolvimento.

A integração do volante e dos pedais com o ESP32, juntamente com a transmissão de vídeo pelo celular embarcado, permitiu concluir a montagem e preparar o veículo para a competição.

Este repositório reúne os registros do desenvolvimento, os códigos utilizados, o planejamento e a documentação técnica do projeto. Ele também poderá ser atualizado com os resultados e as experiências obtidas durante a competição.



