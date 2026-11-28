import http.server
import socketserver
import urllib.parse
import json
import math
import time
import os

PORT = 8000
BASE_DIR = os.path.dirname(os.path.abspath(__file__))

state = {
    "rp": 1.20, "ri": 0.15, "rd": 0.020, "rff": 0.50,
    "pp": 1.50, "pi": 0.20, "pd": 0.030, "pff": 0.60,
    "yp": 0.80, "yi": 0.10, "yd": 0.000, "yff": 0.30,
    "pin_l": 4, "pin_r": 5, "pin_yaw": 0, "pin_m": 6,
    "pin_led": 7, "led_on": 150, "led_off": 850
}

alt_offset = 0.0

STATIC_FILES = {
    "/": ("index.html", "text/html"),
    "/style.css": ("style.css", "text/css"),
    "/app.js": ("app.js", "application/javascript"),
}

class MockESP32Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        global alt_offset
        parsed = urllib.parse.urlparse(self.path)

        if parsed.path in STATIC_FILES:
            fname, mime = STATIC_FILES.get(parsed.path)
            with open(os.path.join(BASE_DIR, fname), "rb") as f:
                content = f.read()
            self.send_response(200)
            self.send_header("Content-type", mime)
            self.end_headers()
            self.wfile.write(content)

        elif parsed.path == "/get":
            self.send_response(200)
            self.send_header("Content-type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps(state).encode("utf-8"))

        elif parsed.path == "/telemetry":
            t = time.time()
            raw_alt = 42.5 + math.sin(t * 0.4) * 1.8
            ch = [
                int(1500 + math.sin(t * 1.5) * 400),
                int(1500 + math.cos(t * 1.2) * 350),
                int(1000 + (math.sin(t * 0.5) + 1.0) * 500),
                int(1500 + math.sin(t * 0.8) * 300),
                1000 if int(t) % 6 < 3 else 2000,
                1500,
                1000,
                2000
            ]
            telem = {
                "roll":  math.sin(t * 1.2) * 28.0,
                "pitch": math.cos(t * 0.9) * 14.0,
                "yaw":   (t * 12.0) % 360.0,
                "alt":   raw_alt - alt_offset,
                "press": 1013.25 - (raw_alt * 0.12),
                "bat":   11.68 + math.sin(t * 0.2) * 0.05,
                "ch":    ch
            }
            self.send_response(200)
            self.send_header("Content-type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps(telem).encode("utf-8"))

        elif parsed.path == "/zero_alt":
            t = time.time()
            alt_offset = 42.5 + math.sin(t * 0.4) * 1.8
            print(f"\n[BARO ZEROED] Offset: {alt_offset:.2f} m")
            self.send_response(200)
            self.send_header("Content-type", "text/plain")
            self.end_headers()
            self.wfile.write(b"Altitude zeroed!")

        elif parsed.path == "/set":
            params = dict(urllib.parse.parse_qsl(parsed.query))
            int_keys = ("pin_l", "pin_r", "pin_yaw", "pin_m", "pin_led", "led_on", "led_off")
            for key in state:
                if key in params:
                    val = params.get(key)
                    state[key] = int(float(val)) if key in int_keys else float(val)
            action = "Saved to Flash!" if params.get("save") == "1" else "Applied to RAM!"
            print(f"\n[{action}]\n{json.dumps(state, indent=2)}")
            self.send_response(200)
            self.send_header("Content-type", "text/plain")
            self.end_headers()
            self.wfile.write(action.encode("utf-8"))

        elif parsed.path == "/reboot":
            print("\n[REBOOT TRIGGERED] Simulating ESP.restart()...")
            self.send_response(200)
            self.send_header("Content-type", "text/plain")
            self.end_headers()
            self.wfile.write(b"Rebooting ESP32-C3...")

        else:
            self.send_response(404)
            self.end_headers()

    def log_message(self, format, *args):
        pass

if __name__ == "__main__":
    socketserver.TCPServer.allow_reuse_address = True
    with socketserver.TCPServer(("", PORT), MockESP32Handler) as httpd:
        print(f"Server running at http://localhost:{PORT}")
        httpd.serve_forever()
