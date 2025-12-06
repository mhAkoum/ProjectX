#!/usr/bin/env python3
"""
Simple camera test script for Raspberry Pi Camera Module v2
Tests camera access and basic functionality before running ArUco detection
"""

import sys
import cv2

# Try to import picamera2
try:
    from picamera2 import Picamera2
    PICAMERA2_AVAILABLE = True
    print("[INFO] picamera2 library is available")
except ImportError:
    PICAMERA2_AVAILABLE = False
    print("[WARNING] picamera2 library not available")
    print("[INFO] Install with: sudo apt install python3-picamera2")

def test_picamera():
    """Test Raspberry Pi Camera Module v2"""
    if not PICAMERA2_AVAILABLE:
        print("[ERROR] picamera2 not available")
        return False
    
    try:
        print("[INFO] Initializing Pi Camera Module v2...")
        picamera2 = Picamera2()
        
        # Configure for 640x480
        camera_config = picamera2.create_video_configuration(
            main={"size": (640, 480), "format": "RGB888"},
            controls={"FrameRate": 30}
        )
        picamera2.configure(camera_config)
        picamera2.start()
        
        print("[INFO] Camera initialized successfully!")
        print("[INFO] Capturing 5 test frames...")
        
        for i in range(5):
            frame = picamera2.capture_array()
            print(f"[INFO] Frame {i+1}/5 captured: shape={frame.shape}")
        
        picamera2.stop()
        print("[SUCCESS] Pi Camera test passed!")
        return True
        
    except Exception as e:
        print(f"[ERROR] Pi Camera test failed: {e}")
        return False

def test_usb_camera():
    """Test USB webcam as fallback"""
    print("[INFO] Testing USB webcam (index 0)...")
    
    try:
        cap = cv2.VideoCapture(0)
        
        if not cap.isOpened():
            print("[ERROR] Cannot open USB webcam")
            return False
        
        # Set resolution
        cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
        cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
        
        print("[INFO] USB webcam opened successfully!")
        print("[INFO] Capturing 5 test frames...")
        
        for i in range(5):
            ret, frame = cap.read()
            if ret:
                print(f"[INFO] Frame {i+1}/5 captured: shape={frame.shape}")
            else:
                print(f"[ERROR] Failed to capture frame {i+1}")
                cap.release()
                return False
        
        cap.release()
        print("[SUCCESS] USB webcam test passed!")
        return True
        
    except Exception as e:
        print(f"[ERROR] USB webcam test failed: {e}")
        return False

def main():
    print("=" * 60)
    print("Camera Test Script for Raspberry Pi")
    print("=" * 60)
    print()
    
    # Test Pi Camera first
    if PICAMERA2_AVAILABLE:
        if test_picamera():
            print("\n[INFO] Pi Camera Module v2 is working correctly!")
            print("[INFO] You can use: python3 detect_aruco.py -v picamera")
            return 0
        else:
            print("\n[WARNING] Pi Camera test failed, trying USB webcam...")
    
    # Fallback to USB webcam
    if test_usb_camera():
        print("\n[INFO] USB webcam is working correctly!")
        print("[INFO] You can use: python3 detect_aruco.py -v 0")
        return 0
    else:
        print("\n[ERROR] Both camera tests failed!")
        print("[INFO] Please check:")
        print("  1. Camera is properly connected")
        print("  2. Camera is enabled in raspi-config")
        print("  3. Required libraries are installed")
        return 1

if __name__ == "__main__":
    sys.exit(main())

