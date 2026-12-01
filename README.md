# ardubot

Robot controlado desde una página web (`index.html`) por Bluetooth (BLE), con un
Arduino + módulo JDY-23/HM-10 (`ardubot_web.ino`).

## Cableado

```
Driver IN1..IN4 -> D8, D9, D10, D11
HC-SR04 TRIG -> D6, ECHO -> D7
JDY-23  TXD -> D2, RXD -> D3
```

## Cómo abrir el mando

La página usa la Web Bluetooth API del navegador, así que:

- **Debe abrirse por `https://` o desde un servidor local** (GitHub Pages
  vale). Abrirla haciendo doble clic en el archivo (`file://...`) no
  funciona: el navegador bloquea el Bluetooth en ese caso.
- **Solo funciona en Chrome o Edge** (Windows, Mac, Linux o Android).

### iPhone / iPad: no funciona en Safari ni en Chrome

Apple no ha implementado Web Bluetooth en ningún navegador de iOS, ni
siquiera en Chrome para iPhone (usa el motor de Safari por debajo). No es un
fallo de esta página: es una limitación del sistema.

Para usarlo desde un iPhone, instala la app gratuita **Bluefy – Web BLE
Browser** (App Store) y abre la misma URL de GitHub Pages dentro de Bluefy
en vez de Safari/Chrome.

## Si el botón "Conectar" no encuentra el robot

- Comprueba que el Arduino esté encendido y el módulo JDY-23 tenga su LED
  parpadeando (significa que está anunciándose, listo para conectar).
- El módulo solo acepta una conexión a la vez: si ya está conectado a otro
  móvil o a una app, cierra esa conexión primero.
- En Android, si el selector de dispositivos aparece vacío, revisa que la
  ubicación (localización) esté activada: Android la exige para escanear
  Bluetooth.
