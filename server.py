import json
import os
import subprocess
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer

BINARIES = {
    "bt1": "/tmp/bt1",
    "bt2": "/tmp/bt2",
    "bb1": "/tmp/bb1",
    "bb2": "/tmp/bb2"
}


class AquariumHandler(SimpleHTTPRequestHandler):
    def do_POST(self):
        if self.path != "/api/solve":
            self.send_error(404, "Endpoint not found")
            return

        content_length = int(self.headers.get("Content-Length", 0))
        body = self.rfile.read(content_length).decode("utf-8")
        payload = json.loads(body)

        algo = payload.get("algo", "bt1")
        puzzle = payload.get("puzzle", {})
        binary_path = BINARIES.get(algo)

        if not binary_path or not os.path.isfile(binary_path):
            self.send_json(400, {
                "error": f"C++ binary '{binary_path}' not found. Compile that teammate's .cpp file first!"
            })
            return

        # Format puzzle into standard stdin for C++ cin
        n = puzzle["size"]
        lines = [str(n)]
        for row in puzzle["tanks"]:
            lines.append(" ".join(map(str, row)))
        lines.append(" ".join(map(str, puzzle["rowClues"])))
        lines.append(" ".join(map(str, puzzle["colClues"])))
        stdin_data = "\n".join(lines) + "\n"

        try:
            proc = subprocess.run(
                [binary_path],
                input=stdin_data,
                text=True,
                capture_output=True,
                timeout=10
            )
            if proc.returncode != 0:
                self.send_json(500, {"error": f"C++ runtime error: {proc.stderr}"})
                return

            result = json.loads(proc.stdout)
            self.send_json(200, result)
        except json.JSONDecodeError:
            self.send_json(500, {"error": f"Invalid JSON from C++ stdout:\n{proc.stdout}"})
        except Exception as e:
            self.send_json(500, {"error": str(e)})

    def send_json(self, status_code, data):
        response = json.dumps(data).encode("utf-8")
        self.send_response(status_code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(response)))
        self.end_headers()
        self.wfile.write(response)

if __name__ == "__main__":
    port = 8000
    print(f"Aquarium C++ Bridge running at http://localhost:{port}/HomePage.html")
    ThreadingHTTPServer(("localhost", port), AquariumHandler).serve_forever()
