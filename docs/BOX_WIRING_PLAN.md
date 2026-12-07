# Compact Box Wiring Plan

Tumhare final demo box me ye parts rahenge:

- ESP32
- Arduino UNO
- 2-channel relay module
- Future devices ke liye output pin header

## Main Demo Mapping

Class demo ke liye box ke andar sirf 2 relay channels connected rahenge:

| Dashboard Device | Arduino Pin | Relay Channel |
|---|---|---|
| Bedroom Light | D2 | Relay IN1 |
| Fan | D3 | Relay IN2 |

## ESP32 to Arduino UNO

ESP32 Firebase se command lega aur Arduino UNO ko serial command bhejega.

| ESP32 | Arduino UNO |
|---|---|
| GPIO17 TX2 | RX Pin 0 |
| GND | GND |

Important:

- Arduino code upload karte time ESP32 GPIO17 se Arduino RX Pin 0 wala wire hata dena.
- Upload ke baad wire wapas connect kar dena.
- ESP32 aur Arduino ka GND common hona chahiye.

## Arduino UNO to 2-Channel Relay

| Arduino UNO | 2-Channel Relay |
|---|---|
| D2 | IN1 |
| D3 | IN2 |
| 5V | VCC |
| GND | GND |

## Future Expansion Header

Box ke bahar ek header strip de do. Isse future me extra relay module/device connect ho sakte hain.

Recommended header order:

```text
GND | 5V | D4 | D5 | D6 | D7 | D8 | D9 | D10 | D11
```

Future mapping:

| Header Label | Arduino Pin | Use |
|---|---|---|
| OUT3 | D4 | Future relay/device |
| OUT4 | D5 | Future relay/device |
| OUT5 | D6 | Future relay/device |
| OUT6 | D7 | Future relay/device |
| OUT7 | D8 | Future relay/device |
| OUT8 | D9 | Future relay/device |
| OUT9 | D10 | Future relay/device |
| OUT10 | D11 | Future relay/device |
| 5V | 5V | Relay module power |
| GND | GND | Common ground |

## Relay Output Terminals

2-channel relay ke har channel me generally ye 3 terminals hote hain:

```text
COM
NO
NC
```

Normal OFF, relay ON hone par appliance ON:

```text
Live input  -> COM
Live output -> NO
Neutral     -> Direct appliance ko
```

## Safer Class Demo Option

AC mains avoid karna ho to low-voltage LED se demo karo:

```text
5V positive  -> Relay COM
Relay NO     -> LED resistor positive
LED negative -> GND
```

## Box Layout

```text
[ESP32]       [Arduino UNO]       [2CH Relay]
   |              |                  |
   | GPIO17 ---- RX0                 |
   | GND ------- GND --------------- GND
                  D2 -------------- IN1
                  D3 -------------- IN2
                  5V -------------- VCC
```

Outside box:

```text
Relay 1 COM/NO/NC
Relay 2 COM/NO/NC
Future Header: GND, 5V, D4-D11
USB access for ESP32 and Arduino
```
