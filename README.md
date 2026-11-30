# esp8266-mqtt-iot-monitor

An end-to-end IoT telemetry prototype that publishes temperature readings from an esp8266 over Wi-Fi using MQTT. A Mosquitto broker routes messages to Node-RED, where the incoming data is processed, visualized on a dashboard, and logged to a CSV file.

> **Project status:** The current esp8266 sketch generates simulated temperature values for end-to-end testing. Physical sensor integration is a planned extension, not a completed feature.

## Architecture

```text
esp8266 (Wi-Fi, MQTT publisher)
          |
          | MQTT / TCP, port 1883 (local test setup)
          v
Mosquitto MQTT broker
          |
          | Topic: home/temperature
          v
Node-RED (MQTT subscriber and flow processing)
          |
          +--------------------+
          |                    |
          v                    v
Node-RED Dashboard        CSV file logger
Live gauge and chart      Timestamped readings
```

## Dashboard Visualization

![Node-RED Dashboard](node-red_dashboard.png)


## Node-RED Workflow

![Node-RED Workflow](node-red_flow.png)

## Features

- esp8266 Wi-Fi connectivity.
- MQTT publish/subscribe messaging using the PubSubClient Arduino library.
- Mosquitto as the MQTT message broker.
- Topic-based telemetry using `home/temperature`.
- Node-RED flow-based message processing.
- Live dashboard visualization using a gauge and time-series chart.
- Timestamped CSV data logging through a Node-RED file node.
- Modular design that can later be extended with physical sensors or a cloud MQTT broker.

## Technology stack

| Component | Technology | Responsibility |
|---|---|---|
| Embedded device | esp8266 | Generates and publishes telemetry |
| Network | Wi-Fi, TCP/IP | Device-to-broker connectivity |
| Messaging protocol | MQTT | Lightweight publish/subscribe messaging |
| MQTT broker | Eclipse Mosquitto | Routes messages between clients |
| Firmware environment | Arduino IDE | Builds and uploads esp8266 firmware |
| MQTT client library | PubSubClient | MQTT connectivity from esp8266 |
| Flow orchestration | Node-RED | Subscribes, transforms and routes messages |
| Visualization | Node-RED Dashboard | Live gauge and chart |
| Data storage | CSV | Local time-stamped telemetry log |

## Repository structure

```text
esp8266-mqtt-iot-monitor/
├── esp8266/
│   └── esp8266_fake_temperature.ino
├── mosquitto/
│   └── mosquitto.conf.example
├── node-red/
│   └── README.md
├── .gitignore
└── README.md
```

Export your actual Node-RED flow from **Menu → Export → JSON** and save it in `node-red/` (for example, `flow.json`). The flow is not included in this starter package because it must be exported from your own working Node-RED instance.

## Hardware and software requirements

### Hardware
- esp8266 development board
- Wi-Fi network
- Windows/Linux laptop or PC to run Mosquitto and Node-RED

### Software
- Arduino IDE with esp8266 board support
- Node.js (required by Node-RED)
- Node-RED
- Eclipse Mosquitto MQTT broker
- PubSubClient Arduino library

## Setup and execution

### 1. Configure the MQTT broker

Install Mosquitto and configure a listener on TCP port `1883`.

For a local-network learning setup, see `mosquitto/mosquitto.conf.example`. Anonymous access is shown only to reproduce the initial test setup. Do not expose this broker to the public internet. For a real deployment, configure authentication, topic access control (ACLs), and TLS.

Start Mosquitto on Windows (adjust the path if your installation differs):

```cmd
mosquitto -c D:\mosquitto\mosquitto.conf -v
```

Keep the broker terminal open.

### 2. Configure and upload the esp8266 firmware

Open `esp8266/esp8266_fake_temperature.ino` in Arduino IDE.

Update:
- `WIFI_SSID` with your Wi-Fi network name.
- `WIFI_PASSWORD` with your Wi-Fi password.
- `MQTT_HOST` with the laptop's LAN IPv4 address (the machine running Mosquitto).

Install the **PubSubClient** library through Arduino IDE Library Manager, select your esp8266 board and port, then upload the sketch. Open Serial Monitor at `115200` baud.

The esp8266 publishes a simulated temperature value every five seconds to:

```text
home/temperature
```

### 3. Verify MQTT messages

On the laptop, open another terminal:

```cmd
mosquitto_sub -h localhost -t home/temperature -v
```

You should see messages similar to:

```text
home/temperature 24.70
home/temperature 28.10
```

### 4. Start Node-RED

In another terminal:

```cmd
node-red
```

Open the editor:

```text
http://localhost:1880
```

Configure an MQTT input node:
- Broker host: `localhost` (when Node-RED and Mosquitto run on the same laptop)
- Port: `1883`
- Topic: `home/temperature`

Connect the MQTT input to your processing function and then to the dashboard gauge and chart. Add a Debug node in parallel if you want to inspect incoming messages.


### 5. Log readings to CSV

Create a folder for the log, for example:

```text
D:\iot_data
```

In Node-RED, route the incoming temperature messages to a file-writing branch. Format each message as a timestamp and temperature value, then use a **File** node configured to append to:

```text
D:/iot_data/temperature.csv
```

Create the header row once:

```csv
timestamp,temperature
```

Keep the CSV file closed in spreadsheet applications while Node-RED is writing to it.

### 6. Open the dashboard

Open the dashboard URL configured by your installed Node-RED Dashboard package. For the Dashboard 2.0 setup used in this project, the usual path is:

```text
http://localhost:1880/dashboard
```

## MQTT message specification

| Field | Value |
|---|---|
| Broker | Mosquitto running on the local laptop |
| Port | `1883` (unencrypted local test listener) |
| Topic | `home/temperature` |
| Publisher | esp8266 |
| Subscribers | Node-RED MQTT-in node; optional `mosquitto_sub` terminal |
| Payload | Numeric temperature represented as text, e.g. `25.60` |
| Publish interval | 5 seconds |

## Security considerations

The initial prototype uses a local MQTT listener and may use anonymous access for setup testing. This is **not a production security configuration**.

Before deploying beyond a trusted lab network:
- Disable anonymous MQTT access.
- Configure MQTT username/password and topic ACLs.
- Use TLS (commonly MQTT over TLS on port `8883`) and validate the broker certificate.
- Do not port-forward MQTT port `1883` to the public internet.
- Protect the Node-RED editor with authentication and restrict network access.
- Keep Wi-Fi credentials, MQTT passwords, private keys and certificates out of Git.
- Use unique credentials per device where practical.

## Limitations and future improvements

- Replace simulated readings with a physical temperature sensor (for example, a DHT22 or DS18B20).
- Add humidity or other telemetry topics.
- Publish structured JSON payloads containing device ID, measurement, and timestamp.
- Add MQTT authentication, ACLs and TLS.
- Store long-term time-series data in SQLite or InfluxDB.
- Deploy the broker and Node-RED on a cloud VM or managed MQTT platform.
- Add alerts, device status monitoring, and offline detection.

## Learning outcomes

- Embedded Wi-Fi networking with esp8266.
- MQTT publisher, subscriber, broker, and topic concepts.
- Local network addressing and broker configuration.
- Node-RED flow-based integration and dashboard development.
- Time-stamped telemetry logging and CSV data handling.
- Basic IoT security considerations.

## License

MIT License
Copyright(c) 2026 friendlyflame

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

