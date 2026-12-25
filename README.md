Control Relay module using ESP32.

Link to dashboard : https://tapan-chaudhary.github.io/esp32-internet-relay/

Required:
ESP32 - Wifi enabled.
Relay module.

Setup:
Connect Vcc, Ground to the relay module. 
GPIO Pin : 25 is being used here to send inputs to the relay module.

Directory Structure:
firmware : This directory has .ino files that can be compiled using Arduino IDE and uploaded to ESP32. 
           Different files grant different capabilities.



Initial Capability (v1): 
relay_controller_v1.ino : Turn relay on/off every 2 seconds.

v2: (Control over ESP32's AP)
relay_controller_v2.ino : A simple ESP32-based relay controller that allows you to switch a relay ON and OFF through a web browser over Wi-Fi.

How to Use
Flash the firmware onto the ESP32.
Power on the ESP32.
Connect your phone or computer to the ESP32 Wi-Fi network.
Open a browser and navigate to:
http://192.168.4.1

Use the ON/OFF buttons to control the relay.


v3:  (Control over internet)
# ESP32 Internet-Enabled Relay Controller

An ESP32-based relay controller that enables remote ON/OFF control over the internet using MQTT. The ESP32 connects to a Wi-Fi router and communicates with a browser-based dashboard through an MQTT broker.

## 1. Features

- Internet-based relay control using MQTT.
- Secure MQTT communication over TLS.
- Browser-based dashboard for remote control.
- Real-time relay state reporting.
- ESP32 online/offline status monitoring.
- Automatic Wi-Fi reconnection.
- Automatic MQTT reconnection.
- MQTT Last Will and Testament (LWT) for detecting unexpected disconnections.
- Safe relay initialization: relay defaults to OFF after a power cycle or restart.

## 2. Hardware Requirements

- ESP32 DevKit (ESP32-WROOM-32).
- 5V relay module (Songle SRD-05VDC-SL-C).
- Suitable 5V power supply for the relay module.
- Wi-Fi router with internet connectivity.

### Relay Connections

| Relay Module | ESP32 / Power |
|---|---|
| IN1 | GPIO 25 |
| GND | GND |
| VCC | 5V |
| COM | Common terminal of the controlled circuit |
| NO | Normally open terminal |
| NC | Normally closed terminal |

**Relay logic:** The relay module uses active-LOW control.

- GPIO LOW → Relay ON
- GPIO HIGH → Relay OFF

The relay is initialized to OFF during ESP32 startup.

Ensure the relay supply and ESP32 have an appropriate common ground when required by the module's wiring configuration. Do not assume the optocoupler provides galvanic isolation without verifying the board design.

## 3. System Architecture

```text
                   Internet
                      |
                MQTT Broker
                broker.mqtty.com
                      |
             +--------+--------+
             |                 |
          ESP32             Dashboard
             |                 |
          GPIO 25          MQTT over
             |             WebSockets
        Relay Module           |
             |              Browser
       Controlled Device   (Phone / PC)
```

The ESP32 communicates with the MQTT broker over TLS using port 8883.

The browser dashboard communicates with the same broker using secure WebSockets on port 8884.

## 4. MQTT Broker Configuration

This project uses [MQTTY](https://mqtty.com/) as its MQTT broker.

### Broker details

| Parameter | Value |
|---|---|
| Broker hostname | `broker.mqtty.com` |
| MQTT TLS port | `8883` |
| Secure WebSocket port | `8884` |
| WebSocket path | `/mqtt` |
| WebSocket URL | `wss://broker.mqtty.com:8884/mqtt` |

### MQTT Credentials

Two separate credentials are used.

| Username | Client | Purpose |
|---|---|---|
| `ESP32-Relay` | ESP32 | Device communication |
| `Relay-Dashboard` | Browser dashboard | Dashboard communication |

Both credentials should be restricted to the `home/relay1` topic prefix.


### Creating MQTT Credentials

1. Log in to [MQTTY](https://mqtty.com/).
2. Create an MQTT credential for the ESP32.
3. Set the username to `ESP32-Relay`.
4. Configure the password.
5. Create a second credential for the dashboard.
6. Set its username to `Relay-Dashboard`.
7. Configure its topic prefix as `home/relay1`.
8. Grant only the permissions required for publishing and subscribing.

Recommended topic-level access:

| Credential | Publish | Subscribe / Read |
|---|---|---|
| ESP32-Relay | `home/relay1/state`, `home/relay1/status` | `home/relay1/command` |
| Relay-Dashboard | `home/relay1/command` | `home/relay1/state`, `home/relay1/status` |

The command topic must not use retained messages.

## 5. MQTT Topic Structure

The following topics are used for communication.

| Topic | Direction | Description |
|---|---|---|
| `home/relay1/command` | Dashboard → ESP32 | Sends ON/OFF commands |
| `home/relay1/state` | ESP32 → Dashboard | Reports actual relay state |
| `home/relay1/status` | ESP32 → Dashboard | Reports device connectivity |

### Command Messages

Payloads:

- `ON` – Switch relay ON.
- `OFF` – Switch relay OFF.

Commands are published without MQTT retain enabled.

### State Messages

The ESP32 publishes its actual relay state:

- `ON`
- `OFF`

State messages are retained so that a newly connected dashboard can retrieve the latest reported state.

### Device Status

The ESP32 publishes:

- `online` – Device successfully connected to MQTT and completed its initialization sequence.
- `offline` – Device disconnected unexpectedly, detected through MQTT Last Will and Testament.

The status topic uses retained messages.

## 6. TLS Security

The ESP32 uses `WiFiClientSecure` for encrypted MQTT communication.

TLS certificate verification is configured using the ISRG Root X1 root CA certificate.

The ESP32 synchronizes its clock using NTP before validating the broker's certificate.

This provides:
- Encrypted communication between ESP32 and broker.
- Verification of the broker's certificate chain.
- Authentication of the broker hostname.

MQTT username/password authentication separately authorizes the client.

The browser dashboard uses secure WebSockets (`wss://`).

## 7. Firmware Setup

### Required Software

- Arduino IDE.
- ESP32 Arduino board package.
- PubSubClient library by Nick O'Leary.

### Configuration

Before uploading the firmware, configure:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* MQTT_SERVER = "broker.mqtty.com";
const int MQTT_PORT = 8883;

const char* MQTT_USER = "ESP32-Relay";
const char* MQTT_PASSWORD = "YOUR_MQTT_PASSWORD";
```


### Uploading Firmware

1. Open the `.ino` file from the `firmware/` directory.
2. Select the appropriate ESP32 board.
3. Select the connected COM port.
4. Compile and upload.
5. Open Serial Monitor to inspect connection logs.

## 8. Dashboard Setup and Usage

The browser dashboard is maintained separately under the `docs/` directory.

Expected repository structure:

```text
esp32-internet-relay/
│
├── firmware/
│   └── relay_controller/
│       └── relay_controller.ino
│
├── docs/
│   └── index.html
│
├── README.md
└── .gitignore
```

### Hosting with GitHub Pages

The dashboard can be hosted using GitHub Pages.

Configure the Pages source as:

- Branch: `main`
- Directory: `/docs`

The resulting website URL will be:

`https://YOUR-GITHUB-USERNAME.github.io/esp32-internet-relay/`

### Using the Dashboard

1. Open the dashboard URL in a browser.
2. Enter the password associated with `Relay-Dashboard`.
3. Connect to the MQTT broker.
4. Wait for the ESP32 online status and actual relay state.
5. Use the ON/OFF controls.

The dashboard should update its displayed relay state only after receiving confirmation from the ESP32.

If the ESP32 is offline, the controls should remain disabled.

## 9. Reconnection and Power Failure Behaviour

### Wi-Fi Disconnection

The ESP32 periodically attempts to reconnect to the configured Wi-Fi network.

### MQTT Disconnection

When Wi-Fi is available but MQTT is disconnected, the ESP32 attempts to reconnect to the broker.

After reconnecting, it:
1. Subscribes to the command topic.
2. Publishes its current relay state.
3. Publishes its online status.

### Power Failure / Restart

The relay defaults to OFF after a restart.

The relay GPIO is initialized to its OFF level before network initialization.

After MQTT reconnects, the ESP32 publishes the current OFF state, replacing any stale retained state.

No previous ON command should be replayed after a restart.

## 10. Troubleshooting

| Problem | Things to check |
|---|---|
| ESP32 cannot connect to Wi-Fi | SSID, password and router connectivity |
| MQTT connection fails | Broker hostname, port, credentials and internet access |
| TLS connection fails | NTP synchronization, CA certificate and system time |
| Dashboard cannot connect | WebSocket URL, browser console and dashboard credentials |
| Dashboard shows ESP32 offline | ESP32 MQTT connection and status topic |
| Relay does not switch | GPIO25 wiring, relay supply and active-LOW logic |
| Dashboard state is incorrect | ESP32 state publication and retained MQTT messages |

## 11. Future Improvements

- Improve dashboard authentication and credential handling.
- Add support for multiple relays.
- Add relay operation history and timestamps.
- Add command acknowledgement with unique command IDs.
- Add device uptime and Wi-Fi signal strength reporting.
- Introduce a backend service to avoid exposing MQTT credentials in the browser.

---

**Project:** ESP32 Internet Relay Controller  
**Communication:** MQTT over TLS / Secure WebSockets  
**Broker:** MQTTY  
**Firmware:** Arduino / ESP32  
**Dashboard:** HTML, CSS, JavaScript