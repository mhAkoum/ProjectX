#!/bin/bash
# Quick Start Script for Raspberry Pi ArUco Detection
# Run this script on your Raspberry Pi via SSH

echo "=========================================="
echo "Raspberry Pi ArUco Detection Setup"
echo "=========================================="
echo ""

# Navigate to project directory
PROJECT_DIR="$HOME/Desktop/EPITA/sem9/projetX/fullProj/rasberyPI"
if [ ! -d "$PROJECT_DIR" ]; then
    echo "[ERROR] Project directory not found at: $PROJECT_DIR"
    echo "Please update PROJECT_DIR in this script"
    exit 1
fi

cd "$PROJECT_DIR"
echo "[INFO] Changed to directory: $(pwd)"
echo ""

# Check camera
echo "[1/5] Checking camera status..."
CAMERA_STATUS=$(vcgencmd get_camera 2>/dev/null)
if [ $? -eq 0 ]; then
    echo "Camera status: $CAMERA_STATUS"
else
    echo "[WARNING] Could not check camera status"
fi
echo ""

# Check dependencies
echo "[2/5] Checking dependencies..."
if ! python3 -c "import cv2" 2>/dev/null; then
    echo "[INFO] Installing OpenCV..."
    pip3 install opencv-python
else
    echo "[OK] OpenCV installed"
fi

if ! python3 -c "import numpy" 2>/dev/null; then
    echo "[INFO] Installing NumPy..."
    pip3 install numpy
else
    echo "[OK] NumPy installed"
fi

if ! python3 -c "from picamera2 import Picamera2" 2>/dev/null; then
    echo "[INFO] Installing picamera2..."
    sudo apt install -y python3-picamera2
else
    echo "[OK] picamera2 installed"
fi
echo ""

# Test camera
echo "[3/5] Testing camera access..."
if [ -f "test_camera.py" ]; then
    python3 test_camera.py
    CAMERA_TEST=$?
else
    echo "[WARNING] test_camera.py not found"
    CAMERA_TEST=1
fi
echo ""

# Test detection
if [ $CAMERA_TEST -eq 0 ]; then
    echo "[4/5] Testing ArUco detection..."
    echo "[INFO] Press Ctrl+C to stop"
    echo ""
    python3 detect_aruco.py -v picamera --output-commands
else
    echo "[4/5] Skipping detection test (camera test failed)"
fi
echo ""

echo "[5/5] Setup complete!"
echo ""
echo "To run detection manually:"
echo "  python3 detect_aruco.py -v picamera --output-commands"
