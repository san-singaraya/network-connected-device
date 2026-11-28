# Network Connected Device using ESP32 and MQTT

## Project Overview

This project is a small network-connected device using an **ESP32** and **DHT22 temperature sensor**.

The ESP32 reads the temperature from the DHT22 sensor and publishes the reading through **MQTT** over Wi-Fi.

The project also handles an unreliable network by:

- Publishing temperature readings when the network is available.
- Reconnecting to Wi-Fi when the connection is lost.
- Reconnecting to MQTT when MQTT connection is lost.
- Storing readings temporarily when the network is unavailable.
- Sending the stored readings after the connection is restored.

## Components Used

- ESP32 DevKit
- DHT22 temperature sensor
- Wokwi simulator
- Wi-Fi
- MQTT
- DHT sensor library
- PubSubClient library

## Circuit Connections

| DHT22 | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA/Data | GPIO 13 |

## Project Files

```text
network-connected-device/
│
├── sketch.ino
├── diagram.json
├── libraries.txt
├── wokwi-project.txt
└── README.md
```

## Libraries

The project uses the following libraries:

```text
DHT sensor library
PubSubClient
ESP-WiFiSettings
```

These libraries are listed in `libraries.txt`.

## MQTT Details

The project uses the following MQTT broker:

```text
Broker: broker.hivemq.com
Port: 1883
Topic: esp32/temperature
```

Temperature readings are published to:

```text
esp32/temperature
```

## How the Program Works

### 1. Start the ESP32

The ESP32 starts the DHT22 sensor and connects to the Wokwi Wi-Fi network.

```text
Wokwi-GUEST
```

After the Wi-Fi connection is successful, the ESP32 connects to the MQTT broker.

### 2. Read Temperature

The DHT22 sensor measures the temperature.

The ESP32 reads the temperature every 5 seconds.

Example:

```text
Temperature: 28
```

### 3. Publish Data

When Wi-Fi and MQTT are connected, the temperature is published to:

```text
esp32/temperature
```

The Serial Monitor displays:

```text
Data published
```

### 4. Handle Network Failure

If Wi-Fi is disconnected, the ESP32 tries to connect again.

If MQTT is disconnected, the ESP32 also tries to reconnect.

This allows the device to recover when the network becomes available again.

### 5. Store Data While Offline

When the network is unavailable, the temperature reading is stored in a buffer.

The project can temporarily store up to **5 readings**.

The Serial Monitor displays:

```text
Data stored offline
```

### 6. Send Stored Data

When the network connection is restored, the stored readings are published to the MQTT topic.

The Serial Monitor displays:

```text
Buffered data sent
```

After sending the stored readings, the buffer is cleared.

## Program Flow

```text
DHT22
   ↓
Read Temperature
   ↓
Check Wi-Fi and MQTT
   ↓
 ┌───────────────┐
 │               │
Connected      Offline
 │               │
 ↓               ↓
Publish       Store Reading
 │               │
 └───────┬───────┘
         ↓
 Connection Restored
         ↓
 Send Buffered Data
```

## Expected Serial Monitor Output

### Normal Operation

```text
WiFi Connected
Connecting MQTT...
MQTT Connected

Temperature: 28
Data published

Temperature: 28
Data published
```

### When Network Is Unavailable

```text
Temperature: 28
Data stored offline

Temperature: 28
Data stored offline
```

### After Reconnection

```text
Buffered data sent
Buffered data sent
Data published
```

## Testing

The project can be tested in Wokwi by running the simulation.

### Test 1: Normal Network

Check that:

- Wi-Fi connects.
- MQTT connects.
- Temperature is read.
- Temperature data is published.

### Test 2: Network Failure

Disconnect or disable the network connection and check that:

```text
Data stored offline
```

appears in the Serial Monitor.

### Test 3: Network Recovery

Restore the network connection and check that previously stored readings are sent.

The Serial Monitor should show:

```text
Buffered data sent
```

## Wokwi Simulation

The project was created and tested using Wokwi.

Wokwi project:

[Open the Wokwi Project](https://wokwi.com/projects/481890833814455297)

## Requirements Covered

| Requirement | Implementation |
|---|---|
| Data published over Wi-Fi/MQTT | MQTT temperature publishing |
| Reconnect logic | Wi-Fi and MQTT reconnection |
| Readings buffered while offline | 5-reading buffer |
| Evidence of data arriving | Serial Monitor and MQTT publishing |
| Public repository | GitHub repository |

## Conclusion

The project demonstrates a simple network-connected ESP32 device that reads temperature data, publishes it using MQTT, reconnects when the network is unavailable, and temporarily stores readings during network failure.

This provides a small and simple implementation of a reliable network-connected IoT device.
