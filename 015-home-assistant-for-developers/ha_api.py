"""Read one entity and call one action through the Home Assistant REST API."""
import json, os, urllib.request

URL = "http://homeassistant.local:8123/api"
HEADERS = {"Authorization": f"Bearer {os.environ['HA_TOKEN']}",   # long-lived access token
           "Content-Type": "application/json"}

def call(path, data=None):
    body = json.dumps(data).encode() if data is not None else None
    req = urllib.request.Request(URL + path, data=body, headers=HEADERS)
    with urllib.request.urlopen(req, timeout=5) as r:
        return json.load(r)

print(call("/states/sensor.garden_temperature")["state"])
call("/services/switch/turn_on", {"entity_id": "switch.garden_heater"})
