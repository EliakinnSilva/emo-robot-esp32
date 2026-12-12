# Esquema de ligação — EMO Robot (ESP32)

Diagrama corrigido. Diferente dos diagramas gerados por IA que circulam no
Instagram, aqui **nenhum pino tem duas funções** e os pinos de boot do ESP32
(GPIO 0, 2, 5, 12 e 15) foram evitados de propósito.

## Tabela de ligações

| Componente | Pino do componente | ESP32 | Observação |
|---|---|---|---|
| OLED SSD1306 0,96" | SDA | GPIO 21 | I2C, endereço 0x3C |
| OLED SSD1306 0,96" | SCL | GPIO 22 | |
| OLED SSD1306 0,96" | VCC / GND | 3V3 / GND | |
| Servo SG90 (pan, gira) | Sinal (laranja) | GPIO 13 | Alimentação 5V, **nunca** do 3V3 |
| Servo SG90 (tilt, inclina) | Sinal (laranja) | GPIO 14 | Alimentação 5V |
| LEDs WS2812B (x4) | DIN | GPIO 18 | Resistor de 330 Ω em série no DIN |
| LEDs WS2812B | 5V / GND | 5V / GND | Capacitor 1000 µF entre 5V e GND |
| Sensor de toque TTP223 | OUT | GPIO 27 | VCC no 3V3 |
| Buzzer ativo | + | GPIO 25 | – no GND |
| DFPlayer Mini | TX | GPIO 16 (RX2) | |
| DFPlayer Mini | RX | GPIO 17 (TX2) | Resistor de 1 kΩ em série |
| DFPlayer Mini | VCC / GND | 5V / GND | Alto-falante 3W nos pinos SPK1/SPK2 |
| Bateria (leitura) | Divisor 100k/100k | GPIO 34 | Só entrada, ideal para ADC |

## Alimentação

```
Bateria 18650 (3,7V)
      │
   TP4056 (com proteção) ── carrega via USB
      │ OUT+ / OUT-
   Chave liga/desliga
      │
   MT3608 (boost ajustado para 5,0V) ──► trilho 5V
      │                                    ├─► ESP32 (pino VIN)
      │                                    ├─► Servos SG90 (x2)
      │                                    ├─► DFPlayer Mini
      │                                    └─► LEDs WS2812B
      └─ GND comum para tudo
```

Regras que evitam queimar placa:

1. **Ajuste o MT3608 para 5,0V com o multímetro antes** de ligar qualquer coisa nele.
2. Servo consome pico de corrente: alimente os servos pelo trilho 5V, nunca pelo pino 3V3 do ESP32, e coloque o capacitor de 1000 µF perto deles.
3. GND de tudo interligado (bateria, ESP32, servos, DFPlayer, LEDs).
4. Não ligue o USB do computador e a bateria ao mesmo tempo durante os testes iniciais; grave o código primeiro, monte depois.
5. Bateria 18650 só com TP4056 **com proteção** (o módulo com dois CIs). Nunca carregue célula sem proteção.

## Cartão microSD do DFPlayer (opcional)

Formate em FAT32 e coloque os sons na raiz com nomes `0001.mp3`, `0002.mp3`...
O código toca o `0001.mp3` ao receber carinho. Sem cartão, o robô usa só o buzzer.
