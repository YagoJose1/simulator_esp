#!/usr/bin/env python3
# simulador_sensor.py
# Simula um sensor e publica JSON em um broker MQTT.

import time
import json
import random
import argparse
import paho.mqtt.client as mqtt

parser = argparse.ArgumentParser()
parser.add_argument('--broker', default='test.mosquitto.org', help='MQTT broker')
parser.add_argument('--port', type=int, default=1883)
parser.add_argument('--topic', default='casa/sala/sensor1', help='tópico MQTT')
parser.add_argument('--interval', type=float, default=1.0, help='intervalo em segundos')
args = parser.parse_args()

client = mqtt.Client(client_id="simulador_sensor_py")
client.connect(args.broker, args.port, 60)

try:
    while True:
        # monte o JSON de simulação — adapte campos conforme seu sistema
        payload = {
            "device": "simulador_01",
            "timestamp": int(time.time()),
            "temperature": round(20 + random.uniform(-2.5, 2.5), 2),
            "humidity": round(40 + random.uniform(-5, 5), 1),
            "analog": random.randint(0, 1023)
        }
        msg = json.dumps(payload)
        client.publish(args.topic, msg, qos=0)
        print(f"Publicado em {args.topic}: {msg}")
        time.sleep(args.interval)
except KeyboardInterrupt:
    print("Simulador interrompido.")
    client.disconnect()
