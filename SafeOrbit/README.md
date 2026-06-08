# 🛰️ SafeOrbit — Ground Station Antenna Tracker

**Braço Robótico de Rastreamento de Satélite via Comandos Seriais**

> Parte do projeto **SafeOrbit** — Plataforma de Coordenação de Resgate em Áreas Remotas via Constelação Satelital  
> Disciplina: **Project-Based Maker Lab (PBML)**

---

## 👥 Integrantes

| Nome Completo | RM |
|---|---|
| [Breno Silva Rubio] | RM 97864 |
| [Enrico Marquez] | RM 99325 |
| [Gustavo Dias] | RM 550820 |
| [Joel Barros] | RM 550378 |
| [Leonardo Moreira] | RM 550988 |

---

## 🔗 Link do Simulador

> **Wokwi (acesso público):** https://wokwi.com/projects/466222033721658369  

---

## 🎯 Contexto do Projeto

No ecossistema SafeOrbit, quando uma vítima em área remota dispara um sinal de socorro, o sinal é retransmitido por satélites LEO (Low Earth Orbit). Para que a estação terrestre receba esse sinal com máxima intensidade, a antena precisa **apontar para o satélite** enquanto ele passa pelo céu — processo chamado de *tracking*.

Este braço robótico simula exatamente esse mecanismo: dois servomotores controlam o **azimute** (rotação horizontal) e a **elevação** (inclinação vertical) da antena, enquanto um LED indica o estado do sinal (standby, em movimento, ou lock ativo).

---

## 🧰 Componentes do Circuito

| Componente | Quantidade | Especificação |
|---|---|---|
| Arduino Uno | 1 | ATmega328P |
| Servomotor | 2 | SG90 / 9g, 180° |
| LED | 1 | 5mm, qualquer cor |
| Resistor | 1 | 220Ω |
| Fonte de bancada (simulada) | 1 | **5V** (configurada no simulador) |
| Jumpers | ~10 | macho-macho |
| Protoboard | 1 | padrão 400 pontos |

---

## ⚡ Especificações Técnicas

### Tensão da Fonte
- **5V** — configurada na fonte de bancada do simulador (Wokwi)
- Os servos são alimentados **diretamente pela fonte** (VCC e GND da fonte → VCC e GND dos servos)
- O GND da fonte deve ser **comum** com o GND do Arduino
- O Arduino é alimentado via USB (simulado)

### Pinagem do Arduino

| Pino Arduino | Componente | Função |
|---|---|---|
| **9** | Servo 1 (Azimute) | Sinal PWM — rotação horizontal (0°–180°) |
| **10** | Servo 2 (Elevação) | Sinal PWM — inclinação vertical (0°–180°) |
| **13** | LED (+ resistor 220Ω) | Status do sistema |
| **GND** | GND comum | Terra compartilhado com a fonte |

---

## 💻 Como Usar — Guia de Operação

### 1. Abrir o Monitor Serial

1. Abra o simulador pelo link acima (ou pelo Wokwi com o arquivo `.ino` carregado)
2. Clique em **"Start Simulation"** (botão ▶)
3. Clique no ícone do **Monitor Serial** (parte inferior ou lateral do simulador)
4. Configure o baud rate para **9600**
5. Você verá a mensagem de boas-vindas do SafeOrbit

### 2. Comandos Disponíveis

Digite o comando no campo de texto do Monitor Serial e pressione **Enter**:

| Comando | Ação | Detalhes |
|---|---|---|
| `U` | **Elevação UP** ↑ | Aumenta o ângulo de elevação em 10° |
| `D` | **Elevação DOWN** ↓ | Diminui o ângulo de elevação em 10° |
| `R` | **Azimute RIGHT** → | Gira a antena 10° para a direita |
| `L` | **Azimute LEFT** ← | Gira a antena 10° para a esquerda |
| `O` | **Open / Ativar** | Abre o feed da antena — LED acende fixo (Lock ON) |
| `C` | **Close / Travar** | Fecha o feed — LED pisca lento (Standby) |
| `H` | **Home** | Retorna ambos os servos para 90° (posição central) |
| `S` | **Status** | Exibe os ângulos atuais e estado da antena no Serial |

### 3. Sequência de operação típica (simular rastreamento de satélite)

```
H       → leva ao home (90°, 90°)
L       → começa a varrer para esquerda
L       → continua varrendo
U       → levanta elevação (satélite subindo)
O       → sinal encontrado! LED acende fixo
S       → verifica ângulos atuais
D       → acompanha satélite descendo
D
C       → satélite passou, fecha feed
H       → retorna ao home
```

### 4. Comportamento do LED

| Estado do LED | Significado |
|---|---|
| Pisca lento (1 s) | Standby — aguardando sinal |
| Pisca rápido (3x) | Servo em movimento |
| Aceso fixo | Lock ativo — antena rastreando satélite |

---

## 📁 Estrutura do Repositório

```
SafeOrbit-PBML/
│
├── src/
│   └── SafeOrbit_AntenaTracker.ino   ← Código-fonte do Arduino
│
├── model/
│   ├── SafeOrbit_AntennaArm.scad     ← Projeto nativo OpenSCAD
│   └── SafeOrbit_AntennaArm.stl      ← Exportação para impressão 3D
│
├── images/
│   ├── circuito_simulador.png        ← Print do circuito no Wokwi
│   └── modelo_3d_render.png          ← Render do modelo 3D
│
└── README.md                         ← Este arquivo
```

---

## 🖨️ Software de Modelagem 3D

- **Software:** [OpenSCAD](https://openscad.org/) (versão 2021.01 ou superior)
- **Arquivo nativo:** `model/SafeOrbit_AntennaArm.scad`
- **Exportação:** `model/SafeOrbit_AntennaArm.stl`

### Como abrir e exportar o modelo

1. Instale o OpenSCAD em [openscad.org](https://openscad.org/downloads.html)
2. Abra o arquivo `SafeOrbit_AntennaArm.scad`
3. Pressione **F5** para pré-visualizar
4. Para exportar o STL: menu **File → Export → Export as STL**

### Ajustando o tamanho das peças

No topo do arquivo `.scad`, altere a variável `escala`:

```openscad
escala = 1.0;   // 1.0 = tamanho real | 0.5 = metade | 1.5 = 50% maior
```

Todas as dimensões se ajustam automaticamente.

---

## 🔌 Como Montar o Circuito no Wokwi

1. Acesse [wokwi.com](https://wokwi.com) e crie um novo projeto **Arduino Uno**
2. Adicione: 2× Servo SG90, 1× LED, 1× Resistor 220Ω
3. **Conexões:**
   - Servo Azimute: sinal → pino 9, VCC → 5V (fonte), GND → GND
   - Servo Elevação: sinal → pino 10, VCC → 5V (fonte), GND → GND
   - LED: anodo → pino 13 → resistor 220Ω → GND
4. Cole o código do arquivo `src/SafeOrbit_AntenaTracker.ino`
5. Configure a fonte de bancada (Power Supply) para **5V**
6. Clique em **Save** e mude para **público** nas configurações

---

## 🌍 Conexão com a Global Solution

Este módulo representa a **camada física de recepção de sinais** da plataforma SafeOrbit:

```
Vítima com beacon → Satélite LEO → [ESTA ESTAÇÃO] → Nuvem SafeOrbit → Equipe de resgate
```

A estação terrestre precisa rastrear o satélite com precisão para maximizar a janela de comunicação — que em LEO dura apenas 5–10 minutos por passagem. O braço robótico de antena torna esse processo automatizável e controlável remotamente.

**ODS relacionados:** ODS 9 (Inovação e Infraestrutura), ODS 10 (Redução de Desigualdades), ODS 11 (Cidades Inteligentes)

---

*Projeto desenvolvido para a Global Solution 2025 — FIAP*
