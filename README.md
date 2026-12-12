# 🤖 EMO Robot — robô de mesa com ESP32

Robô de mesa inspirado no EMO, feito com ESP32: olhos animados em display
OLED, cabeça que gira e inclina com servos, LEDs RGB, sensor de toque para
"carinho na cabeça", buzzer e sons em MP3 pelo DFPlayer Mini. Funciona com
bateria recarregável 18650.

Projeto de **Eliakinn Enoque** — profissional de TI (infraestrutura, redes e
segurança da informação) de Recife/PE.

> ⚠️ Os diagramas desse robô que circulam no Instagram são gerados por IA e
> têm pinos repetidos e ligações erradas. O esquema deste repositório foi
> corrigido e revisado: ver [docs/ligacoes.md](docs/ligacoes.md).

## O que ele faz (v1)

- 👀 Olhos animados no OLED: pisca, olha ao redor, sorri
- 🗣️ Cabeça com pan/tilt (2 servos SG90) que acompanha o olhar
- 💡 LEDs WS2812B mudam de cor conforme o "humor"
- ✋ Sensor de toque: carinho na cabeça deixa ele feliz, com som
- 🔊 Buzzer + DFPlayer Mini para sons em MP3 (cartão microSD)
- 🔋 Bateria 18650 com carregador TP4056 e leitura de nível

## Lista de peças (preços de referência no Brasil, dez/2026)

| Peça | Qtd | Preço aprox. |
|---|---|---|
| ESP32 DevKit V1 (WROOM-32) | 1 | R$ 38–45 |
| Display OLED SSD1306 0,96" I2C | 1 | R$ 20–30 |
| Módulo MP3 DFPlayer Mini | 1 | R$ 12,50 |
| Micro servo SG90 9g | 2 | R$ 15,90 cada |
| Carregador TP4056 com proteção | 1 | R$ 4 |
| Conversor boost MT3608 | 1 | ~R$ 10 |
| LEDs WS2812B (tira ou anel, 4 LEDs) | 1 | ~R$ 10 |
| Sensor de toque TTP223 | 1 | ~R$ 6 |
| Buzzer ativo 5V | 1 | ~R$ 5 |
| Alto-falante 3W | 1 | ~R$ 12 |
| Bateria 18650 + suporte | 1 | ~R$ 31 |
| Chave liga/desliga, fios, resistores, capacitor 1000 µF | — | ~R$ 25 |
| Cartão microSD (opcional, para os sons) | 1 | ~R$ 25 |
| **Total estimado** | | **R$ 230–280** |

Carcaça: impressão 3D (arquivos em breve) ou reaproveitar uma caixinha.
Preços pesquisados em lojas maker brasileiras (Eletrogate, Mercado Livre);
podem variar.

## Como montar

1. Confira o esquema completo em [docs/ligacoes.md](docs/ligacoes.md).
2. Ajuste o MT3608 para **5,0V** com multímetro antes de ligar qualquer coisa.
3. Monte primeiro na protoboard, teste módulo por módulo, depois solde.

## Como gravar o código

Com [PlatformIO](https://platformio.org/) (VS Code):

```bash
pio run -t upload
pio device monitor
```

As bibliotecas (Adafruit SSD1306/GFX/NeoPixel, ESP32Servo, DFRobotDFPlayerMini)
são baixadas automaticamente pelo `platformio.ini`.

## Estrutura

```
src/main.cpp       código principal (olhos, humor, servos, sons)
docs/ligacoes.md   esquema de ligação corrigido e regras de alimentação
platformio.ini     configuração do projeto e bibliotecas
```

## Próximos passos

- [ ] Carcaça impressa em 3D (cabeça + corpo com pezinhos)
- [ ] Sensor ultrassônico para detectar presença e "acordar"
- [ ] Relógio e alarmes via Wi-Fi (NTP)
- [ ] Comandos pelo celular (página web no próprio ESP32)
- [ ] Reconhecimento de voz simples

## Licença

MIT — ver [LICENSE](LICENSE).
