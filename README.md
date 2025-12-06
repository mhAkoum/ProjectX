# Spider Robot - ArUco Tag Tracking System

Complete deployment guide for the Arduino spider robot with Raspberry Pi camera system for ArUco tag detection and tracking.

---

## 📋 Table of Contents

1. [Prerequisites](#prerequisites)
2. [Network Setup](#network-setup)
3. [Connecting to Raspberry Pi](#connecting-to-raspberry-pi)
4. [Deploying Code to Raspberry Pi](#deploying-code-to-raspberry-pi)
5. [Raspberry Pi Setup](#raspberry-pi-setup)
6. [Running the Detection Script](#running-the-detection-script)
7. [Arduino Setup](#arduino-setup)
8. [Arduino Connection & Testing](#arduino-connection--testing)
9. [Full System Integration](#full-system-integration)
10. [Troubleshooting](#troubleshooting)

---

## Prerequisites

### Hardware
- **Raspberry Pi 3 Model B+** (or compatible)
- **Raspberry Pi Camera Module v2** (IMX219 sensor)
- **Arduino Nano** (or compatible)
- **USB cable** (for Arduino connection)
- **ArUco tag** (DICT_4X4_100, ID: 1) - can be generated or displayed on phone

### Software (Local PC)
- SSH client (built-in on macOS/Linux, PuTTY on Windows)
- SCP client (built-in on macOS/Linux, WinSCP on Windows)
- Arduino IDE (for uploading code to Arduino)

---

## Network Setup

### ⚠️ Important: WiFi Connection

**Both your PC and Raspberry Pi MUST be connected to the same WiFi network.**

- ✅ **Use private/home WiFi** (not public WiFi)
- ❌ **Do NOT use public WiFi** (hotels, cafes, etc.)
- The Raspberry Pi hostname is: `kimo.local`

---

## Connecting to Raspberry Pi

### SSH Connection

From your **local PC terminal**, connect to the Raspberry Pi:

```bash
ssh kimo@kimo.local
```

**Password:** `qwerty`

**First connection?** You may see:
```
The authenticity of host 'kimo.local' can't be established.
Are you sure you want to continue connecting (yes/no)?
```
Type `yes` and press Enter.

### Verify Connection

Once connected, you should see:
```
kimo@kimo:~ $
```

---

## Deploying Code to Raspberry Pi

### Step 1: Navigate to Project Directory (on your PC)

Or wherever your project is located.

### Step 2: Create Project Directory on Raspberry Pi

```bash
ssh kimo@kimo.local "mkdir -p ~/spider_project/rasberyPI"
```

### Step 3: Transfer Python Files

```bash
scp rasberyPI/*.py kimo@kimo.local:~/spider_project/rasberyPI/
```

### Step 4: Transfer Requirements File

```bash
scp rasberyPI/requirements.txt kimo@kimo.local:~/spider_project/rasberyPI/
```

### Step 5: Transfer Tags Folder

```bash
scp -r rasberyPI/tags kimo@kimo.local:~/spider_project/rasberyPI/
```

### Step 6: Verify Files Transferred

```bash
ssh kimo@kimo.local "ls -la ~/spider_project/rasberyPI/"
```

You should see:
- `detect_aruco.py`
- `generate_aruco.py`
- `test_camera.py`
- `requirements.txt`
- `tags/` directory

---

## Raspberry Pi Setup

### Step 1: Connect via SSH

```bash
ssh kimo@kimo.local
```

### Step 2: Enable Camera Interface

```bash
sudo raspi-config
```

**In raspi-config menu:**
1. Navigate to: **Interface Options**
2. Select: **Camera**
3. Select: **Enable**
4. Select: **Finish**
5. Choose: **Yes** to reboot (or reboot manually)

### Step 3: Reboot (if not done automatically)

```bash
sudo reboot
```

**Wait 30 seconds, then reconnect:**
```bash
ssh kimo@kimo.local
```

### Step 4: Install System Dependencies

```bash
# Update package list
sudo apt update

# Install picamera2 (for Pi Camera Module v2)
sudo apt install -y python3-picamera2

# Install pip if not installed
sudo apt install -y python3-pip
```

### Step 5: Verify Camera is Detected

```bash
vcgencmd get_camera
```

**Expected output:** `supported=1 detected=1`

If you see `supported=0 detected=0`, the camera is not properly connected or enabled.

### Step 6: Install Python Dependencies

```bash
cd ~/spider_project/rasberyPI
pip3 install -r requirements.txt
```

**Or install individually:**
```bash
pip3 install opencv-python numpy pyserial
```

### Step 7: Verify OpenCV Installation

```bash
python3 -c "import cv2; print('OpenCV version:', cv2.__version__)"
```

**Expected output:** `OpenCV version: 4.10.0` (or similar)

### Step 8: Test Camera

```bash
python3 test_camera.py
```

**Expected output:**
```
[INFO] picamera2 library is available
[INFO] Initializing Pi Camera Module v2...
[INFO] Camera initialized successfully!
[SUCCESS] Pi Camera test passed!
```

---

## Running the Detection Script

### Basic Usage (with display - requires HDMI or VNC)

```bash
cd ~/spider_project/rasberyPI
python3 detect_aruco.py -v picamera
```

### Headless Operation (no display - recommended for SSH)

```bash
python3 detect_aruco.py -v picamera --output-commands --no-display
```

### With Serial Communication to Arduino

```bash
# Auto-detect Arduino port
python3 detect_aruco.py -v picamera --output-commands --no-display

# Or specify port manually
python3 detect_aruco.py -v picamera --output-commands --no-display --serial-port /dev/ttyUSB0
```

### Command Line Options

```
-v, --videosource    Video source: 'picamera' or USB webcam index (default: picamera)
-r, --resolution     Camera resolution: WIDTHxHEIGHT (default: 640x480)
-t, --type           ArUco dictionary type (auto-detected from tags folder)
--no-display         Disable video display (useful for headless operation)
--output-commands    Print movement commands to console
--serial-port        Serial port for Arduino (e.g., /dev/ttyUSB0 or /dev/ttyACM0)
--baud-rate          Serial baud rate (default: 115200)
--debug              Show preprocessing steps (for troubleshooting)
```

### Understanding the Output

**Command Output (with --output-commands):**
```
[COMMAND] TURN_LEFT | Tag ID: 1 | Offset: (-120, +45)
[COMMAND] FORWARD | Tag ID: 1 | Offset: (-15, -80)
[COMMAND] STOP | Tag ID: 1 | Offset: (+10, -5)
[COMMAND] NO_TAG
[SERIAL] Sent: FORWARD 1
```

**Movement Commands:**
- `FORWARD`: Tag is above center (robot moves forward)
- `BACKWARD`: Tag is below center (robot moves backward)
- `TURN_LEFT`: Tag is left of center (robot turns left)
- `TURN_RIGHT`: Tag is right of center (robot turns right)
- `STOP`: Tag is in dead zone (no movement)
- `NO_TAG`: No tag detected

---

## Arduino Setup

### Step 1: Open Arduino IDE

1. Open Arduino IDE on your **local PC**
2. Navigate to: `File → Open`
3. Open: `spider_SEALK/spider_SEALK.ino`

### Step 2: Select Board

1. Go to: `Tools → Board → Arduino AVR Boards → Arduino Nano`
2. Select the correct **Processor**: `Tools → Processor → ATmega328P` (or your Nano's processor)

### Step 3: Select Port

1. Connect Arduino Nano to your PC via USB
2. Go to: `Tools → Port`
3. Select the port (e.g., `/dev/ttyUSB0` on Linux/Mac, `COM3` on Windows)

### Step 4: Verify Code

1. Click **Verify** (✓) button
2. Check for compilation errors
3. If successful, you should see: `Sketch uses XXXXX bytes (XX%) of program storage space`

### Step 5: Upload Code

1. Click **Upload** (→) button
2. Wait for upload to complete
3. You should see: `Done uploading`

**Note:** The sketch is optimized for Arduino Nano (30KB flash). If you get "sketch too large" errors, ensure all unused functions are commented out in `motion.cpp`.

---

## Arduino Connection & Testing

### Step 1: Connect Arduino to Raspberry Pi

1. **Disconnect** Arduino from your PC
2. **Connect** Arduino to Raspberry Pi via USB cable
3. Use any available USB port on the Raspberry Pi

### Step 2: Find Arduino Port on Raspberry Pi

**SSH into Raspberry Pi:**
```bash
ssh kimo@kimo.local
```

**List available serial ports:**
```bash
ls -l /dev/ttyUSB* /dev/ttyACM* 2>/dev/null
```

**Or use Python to auto-detect:**
```bash
python3 -c "
import serial.tools.list_ports
ports = [p.device for p in serial.tools.list_ports.comports() if 'USB' in p.description or 'ttyUSB' in p.device or 'ttyACM' in p.device]
print('Arduino ports:', ports if ports else 'None found')
"
```

**Check USB devices:**
```bash
lsusb
```

Look for: `QinHeng Electronics CH340 serial converter` or similar.

**Common ports:**
- `/dev/ttyUSB0` (CH340 USB-to-Serial adapters)
- `/dev/ttyACM0` (native Arduino USB)

### Step 3: Fix Serial Port Permissions

```bash
# Add yourself to dialout group
sudo usermod -a -G dialout $USER

# Check if you're in the group
groups

# If you see 'dialout', log out and back in for changes to take effect
exit
```

**Reconnect:**
```bash
ssh kimo@kimo.local
```

**Or test with sudo (quick test):**
```bash
sudo python3 -c "
import serial
import time
ser = serial.Serial('/dev/ttyUSB0', 115200, timeout=1)
time.sleep(2)
ser.write(b'STAND\n')
time.sleep(1)
ser.write(b'SIT\n')
time.sleep(1)
ser.close()
print('Test complete!')
"
```

### Step 4: Test Serial Communication

**On Raspberry Pi:**
```bash
cd ~/spider_project/rasberyPI
python3 detect_aruco.py -v picamera --output-commands --no-display --serial-port /dev/ttyUSB0
```

**Or let it auto-detect:**
```bash
python3 detect_aruco.py -v picamera --output-commands --no-display
```

**Expected output:**
```
[INFO] Auto-detected Arduino port: /dev/ttyUSB0 at 115200 baud
[INFO] Starting video stream...
[COMMAND] FORWARD | Tag ID: 1 | Offset: (-15, -80)
[SERIAL] Sent: FORWARD 1
[COMMAND] STOP | Tag ID: 1 | Offset: (+5, -3)
```

### Step 5: Monitor Arduino Serial Output (Optional)

**On your local PC**, open Arduino Serial Monitor:
1. Connect Arduino to your PC (temporarily)
2. Open Arduino IDE
3. Go to: `Tools → Serial Monitor`
4. Set baud rate to: **115200**
5. You should see:
   ```
   SEALK Start
   SERIAL_COMM_USED
   SERIAL_COMM_READY
   Waiting for commands...
   Received: FORWARD 1
   OK: FORWARD 1
   ```

---

## Full System Integration

### Complete Workflow

1. **Power on Raspberry Pi** (with camera connected)
2. **Connect Arduino to Raspberry Pi** via USB
3. **SSH into Raspberry Pi:**
   ```bash
   ssh kimo@kimo.local
   ```
4. **Run detection script:**
   ```bash
   cd ~/spider_project/rasberyPI
   python3 detect_aruco.py -v picamera --output-commands --no-display
   ```
5. **Display ArUco tag** (DICT_4X4_100, ID: 1) in front of the camera
   - Can be printed or displayed on a phone/tablet
6. **Robot should respond:**
   - Tag above center → Robot moves FORWARD
   - Tag below center → Robot moves BACKWARD
   - Tag left of center → Robot TURNS LEFT
   - Tag right of center → Robot TURNS RIGHT
   - Tag in center → Robot STOPS

### Generating ArUco Tags

**On your local PC:**
```bash
cd ~/Desktop/EPITA/sem9/projetX/fullProj/rasberyPI
python3 generate_aruco.py -i 1 -t DICT_4X4_100 -o tags/
```

This creates: `tags/DICT_4X4_100_id_1.png`

**Display on phone:**
- Open the image on your phone
- Set screen brightness to maximum
- Hold phone steady in front of camera

---

## Troubleshooting

### SSH Connection Issues

**Problem:** `ssh: Could not resolve hostname kimo.local`

**Solutions:**
1. Ensure both PC and Pi are on the **same WiFi network**
2. Try using IP address instead:
   ```bash
   # Find Pi's IP address (on Pi or router admin panel)
   ssh kimo@192.168.1.XXX
   ```
3. Check WiFi connection on both devices

**Problem:** `Permission denied (publickey,password)`

**Solutions:**
1. Make sure you're using the correct password: `qwerty`
2. Check username: `kimo` (not `pi` or `raspberry`)

### File Transfer Issues

**Problem:** `zsh: no matches found: rasberyPI/*.py`

**Solution:**
```bash
# Make sure you're in the project root directory
cd ~/Desktop/EPITA/sem9/projetX/fullProj
# Then run scp command
scp rasberyPI/*.py kimo@kimo.local:~/spider_project/rasberyPI/
```

### Camera Issues

**Problem:** `supported=0 detected=0`

**Solutions:**
1. Check camera cable connection
2. Enable camera in `raspi-config`:
   ```bash
   sudo raspi-config
   # Interface Options → Camera → Enable
   ```
3. Reboot after enabling:
   ```bash
   sudo reboot
   ```

**Problem:** `qt.qpa.xcb: could not connect to display`

**Solution:** Use `--no-display` flag:
```bash
python3 detect_aruco.py -v picamera --output-commands --no-display
```

### Serial Communication Issues

**Problem:** `FileNotFoundError: [Errno 2] No such file or directory: '/dev/ttyACM0'`

**Solutions:**
1. Find the correct port:
   ```bash
   ls -l /dev/ttyUSB* /dev/ttyACM* 2>/dev/null
   ```
2. Use the correct port (e.g., `/dev/ttyUSB0`):
   ```bash
   python3 detect_aruco.py --serial-port /dev/ttyUSB0
   ```

**Problem:** `Permission denied: '/dev/ttyUSB0'`

**Solutions:**
1. Add user to dialout group:
   ```bash
   sudo usermod -a -G dialout $USER
   exit
   # Log back in
   ssh kimo@kimo.local
   ```
2. Or use sudo (not recommended for production):
   ```bash
   sudo python3 detect_aruco.py --serial-port /dev/ttyUSB0
   ```

**Problem:** Arduino not responding to commands

**Solutions:**
1. Check Arduino is powered (LED should be on)
2. Verify correct baud rate (115200)
3. Check serial port connection:
   ```bash
   # Test serial port
   sudo python3 -c "
   import serial
   ser = serial.Serial('/dev/ttyUSB0', 115200, timeout=1)
   time.sleep(2)
   ser.write(b'STAND\n')
   ser.close()
   "
   ```
4. Monitor Arduino Serial Monitor to see if commands are received

### ArUco Detection Issues

**Problem:** Tag not detected on phone screen

**Solutions:**
1. Increase phone screen brightness to maximum
2. Hold phone steady
3. Ensure good lighting
4. Try different distances (0.3-1.5 meters)
5. Use `--debug` flag to see preprocessing:
   ```bash
   python3 detect_aruco.py -v picamera --debug --no-display
   ```

**Problem:** Wrong tag detected

**Solution:** Ensure you're using the correct tag:
- Dictionary: `DICT_4X4_100`
- ID: `1`
- File: `tags/DICT_4X4_100_id_1.png`

### Python Import Errors

**Problem:** `ModuleNotFoundError: No module named 'cv2'`

**Solution:**
```bash
pip3 install opencv-python numpy pyserial
```

**Problem:** `ModuleNotFoundError: No module named 'picamera2'`

**Solution:**
```bash
sudo apt install python3-picamera2
```

---

## Quick Reference Commands

### Deploy to Pi (from PC)
```bash
cd ~/Desktop/EPITA/sem9/projetX/fullProj
scp rasberyPI/*.py kimo@kimo.local:~/spider_project/rasberyPI/
scp rasberyPI/requirements.txt kimo@kimo.local:~/spider_project/rasberyPI/
scp -r rasberyPI/tags kimo@kimo.local:~/spider_project/rasberyPI/
```

### Connect to Pi
```bash
ssh kimo@kimo.local
# Password: qwerty
```

### Run Detection (on Pi)
```bash
cd ~/spider_project/rasberyPI
python3 detect_aruco.py -v picamera --output-commands --no-display
```

### Find Arduino Port (on Pi)
```bash
ls -l /dev/ttyUSB* /dev/ttyACM* 2>/dev/null
```

### Test Serial (on Pi)
```bash
sudo python3 -c "import serial; ser = serial.Serial('/dev/ttyUSB0', 115200); ser.write(b'STAND\n'); ser.close()"
```

---

## Project Structure

```
fullProj/
├── README.md                    # This file
├── rasberyPI/                   # Raspberry Pi code
│   ├── detect_aruco.py         # Main detection script
│   ├── generate_aruco.py       # Tag generator
│   ├── test_camera.py          # Camera test script
│   ├── requirements.txt        # Python dependencies
│   └── tags/                    # ArUco tag images
│       └── DICT_4X4_100_id_1.png
└── spider_SEALK/               # Arduino code
    ├── spider_SEALK.ino        # Main Arduino sketch
    ├── serial_comm.h           # Serial communication header
    ├── serial_comm.cpp         # Serial communication implementation
    ├── body.h                  # Body control
    ├── motion.cpp              # Movement primitives
    ├── trajectory.h            # Command queue
    └── ...                     # Other Arduino files
```

---

**Last Updated:** December 2025
**Tested on:** Raspberry Pi 3 Model B+, Arduino Nano, Raspberry Pi OS (Debian 13)

