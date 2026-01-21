from flask import Flask, jsonify
from flask_cors import CORS
import subprocess
import os
import sys

app = Flask(__name__)
CORS(app)  # <--- CRITICAL FIX: Enables frontend to talk to backend

@app.route("/solve")
def solve():
    # Detect OS to choose correct executable name
    executable = "solver.exe" if os.name == 'nt' else "./solver"
    
    # Check if file exists before running
    if not os.path.exists(executable) and not os.path.exists("solver.exe"):
        return jsonify({"error": "Solver executable not found. Please compile solver.cpp first."}), 500

    try:
        # Run the C++ executable
        out = subprocess.check_output([executable]).decode().strip().split("\n")
        
        path = []
        for line in out:
            parts = list(map(int, line.split()))
            if len(parts) >= 3:
                path.append({"M": parts[0], "C": parts[1], "B": parts[2]})
        
        return jsonify(path)

    except Exception as e:
        return jsonify({"error": str(e)}), 500

if __name__ == "__main__":
    app.run(debug=True, port=5000)