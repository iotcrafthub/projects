"""How many bytes does one reading cost? Application-layer bytes only, connection already open."""
body = b'{"temp":21.6}'
topic = b"home/garden/temp"

http = (b"POST /api/readings HTTP/1.1\r\n"
        b"Host: 192.168.1.10\r\n"
        b"Content-Type: application/json\r\n"
        b"Content-Length: " + str(len(body)).encode() + b"\r\n\r\n" + body)

# MQTT 3.1.1 PUBLISH, QoS 0: type, remaining length, topic length (2), topic, payload
rest = len(topic).to_bytes(2, "big") + topic + body
mqtt = bytes([0x30, len(rest)]) + rest

# WebSocket text frame, client to server: 2-byte header, 4-byte mask, masked payload
mask = b"\x01\x02\x03\x04"
ws = bytes([0x81, 0x80 | len(body)]) + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(body))

for name, packet in (("HTTP POST", http), ("MQTT publish", mqtt), ("WebSocket frame", ws)):
    print(f"{name:16} {len(packet):4} bytes")
