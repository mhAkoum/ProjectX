# import the necessary packages
import cv2
import argparse
import sys
import os
import re
import time
from pathlib import Path

# Try to import serial for Arduino communication
try:
    import serial
    import serial.tools.list_ports
    SERIAL_AVAILABLE = True
except ImportError:
    SERIAL_AVAILABLE = False
    print("[INFO] pyserial not available, serial communication disabled")

# Try to import picamera2 for Raspberry Pi Camera Module v2
try:
    from picamera2 import Picamera2
    PICAMERA2_AVAILABLE = True
except ImportError:
    PICAMERA2_AVAILABLE = False
    print("[INFO] picamera2 not available, will use USB webcam or OpenCV VideoCapture")

# Argument parser
parser = argparse.ArgumentParser(description="ArUco tag detection and tracking for spider robot")
parser.add_argument(
    "-t", "--type",
    type=str,
    default=None,
    help="Dictionary used to detect the ArUco tag (auto-detected from tags folder if not specified)"
)
parser.add_argument(
    "-v", "--videosource",
    type=str,
    default="picamera",
    help="Video source: 'picamera' for Pi Camera Module, or integer for USB webcam index (default: picamera)"
)
parser.add_argument(
    "-r", "--resolution",
    type=str,
    default="640x480",
    help="Camera resolution in format WIDTHxHEIGHT (default: 640x480)"
)
parser.add_argument(
    "--no-display",
    action="store_true",
    help="Disable video display (useful for headless operation)"
)
parser.add_argument(
    "--output-commands",
    action="store_true",
    help="Output movement commands to console (for testing without serial)"
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="Show debug information and preprocessing images"
)
parser.add_argument(
    "--serial-port",
    type=str,
    default=None,
    help="Serial port for Arduino communication (e.g., /dev/ttyUSB0 or /dev/ttyACM0). Auto-detect if not specified."
)
parser.add_argument(
    "--baud-rate",
    type=int,
    default=115200,
    help="Serial baud rate (default: 115200)"
)
args = vars(parser.parse_args())

# Function to scan tags folder and extract dictionary type and IDs
def scan_tags_folder(tags_folder="tags"):
    """Scan the tags folder for PNG files and extract dictionary type and IDs"""
    script_dir = Path(__file__).parent
    tags_path = script_dir / tags_folder
    
    if not tags_path.exists():
        return None, []
    
    tag_files = list(tags_path.glob("*.png"))
    if not tag_files:
        return None, []
    
    # Parse filenames: format is DICT_6X6_250_id_23.png
    dictionary_type = None
    tag_ids = []
    
    for tag_file in tag_files:
        filename = tag_file.stem  # Get filename without extension
        # Match pattern: DICT_XXX_id_YYY
        match = re.match(r"(.+?)_id_(\d+)", filename)
        if match:
            dict_type = match.group(1)
            tag_id = int(match.group(2))
            
            if dictionary_type is None:
                dictionary_type = dict_type
            elif dictionary_type != dict_type:
                print(f"[WARNING] Found multiple dictionary types. Using first: {dictionary_type}")
            
            tag_ids.append(tag_id)
    
    return dictionary_type, sorted(tag_ids)

# Define the dictionaries of ArUco tags supported by OpenCV
ARUCO_DICT = {
    "DICT_4X4_50": cv2.aruco.DICT_4X4_50,
    "DICT_4X4_100": cv2.aruco.DICT_4X4_100,
    "DICT_4X4_250": cv2.aruco.DICT_4X4_250,
    "DICT_4X4_1000": cv2.aruco.DICT_4X4_1000,
    "DICT_5X5_50": cv2.aruco.DICT_5X5_50,
    "DICT_5X5_100": cv2.aruco.DICT_5X5_100,
    "DICT_5X5_250": cv2.aruco.DICT_5X5_250,
    "DICT_5X5_1000": cv2.aruco.DICT_5X5_1000,
    "DICT_6X6_50": cv2.aruco.DICT_6X6_50,
    "DICT_6X6_100": cv2.aruco.DICT_6X6_100,
    "DICT_6X6_250": cv2.aruco.DICT_6X6_250,
    "DICT_6X6_1000": cv2.aruco.DICT_6X6_1000,
    "DICT_7X7_50": cv2.aruco.DICT_7X7_50,
    "DICT_7X7_100": cv2.aruco.DICT_7X7_100,
    "DICT_7X7_250": cv2.aruco.DICT_7X7_250,
    "DICT_7X7_1000": cv2.aruco.DICT_7X7_1000,
    "DICT_ARUCO_ORIGINAL": cv2.aruco.DICT_ARUCO_ORIGINAL,
    "DICT_APRILTAG_16h5": cv2.aruco.DICT_APRILTAG_16h5,
    "DICT_APRILTAG_25h9": cv2.aruco.DICT_APRILTAG_25h9,
    "DICT_APRILTAG_36h10": cv2.aruco.DICT_APRILTAG_36h10,
    "DICT_APRILTAG_36h11": cv2.aruco.DICT_APRILTAG_36h11
}

# Scan tags folder to auto-detect dictionary type
detected_dict_type, expected_tag_ids = scan_tags_folder()

# Determine which dictionary type to use
if args["type"] is None:
    if detected_dict_type:
        args["type"] = detected_dict_type
        print(f"[INFO] Auto-detected dictionary type from tags folder: {args['type']}")
        if expected_tag_ids:
            print(f"[INFO] Expected tag IDs to detect: {expected_tag_ids}")
    else:
        args["type"] = "DICT_ARUCO_ORIGINAL"
        print(f"[INFO] No tags found in tags folder, using default: {args['type']}")

# Verify that the dictionary supplied as an argument exists
if ARUCO_DICT.get(args["type"], None) is None:
    print(f"[ERROR] Dictionary '{args['type']}' of ArUco tags is not supported")
    sys.exit(0)

# Load the ArUco dictionary and parameters
arucoDict = cv2.aruco.getPredefinedDictionary(ARUCO_DICT[args["type"]])
arucoParams = cv2.aruco.DetectorParameters()

# Tune parameters for better detection (especially for phone screens)
arucoParams.adaptiveThreshWinSizeMin = 3
arucoParams.adaptiveThreshWinSizeMax = 23
arucoParams.adaptiveThreshWinSizeStep = 10
arucoParams.adaptiveThreshConstant = 7
arucoParams.minMarkerPerimeterRate = 0.03
arucoParams.maxMarkerPerimeterRate = 4.0
arucoParams.polygonalApproxAccuracyRate = 0.03
arucoParams.minCornerDistanceRate = 0.05
arucoParams.minDistanceToBorder = 3
arucoParams.minMarkerDistanceRate = 0.05
arucoParams.cornerRefinementMethod = cv2.aruco.CORNER_REFINE_SUBPIX
arucoParams.cornerRefinementWinSize = 5
arucoParams.cornerRefinementMaxIterations = 30
arucoParams.cornerRefinementMinAccuracy = 0.1

detector = cv2.aruco.ArucoDetector(arucoDict, arucoParams)

# Parse resolution
resolution_parts = args["resolution"].split("x")
if len(resolution_parts) != 2:
    print("[ERROR] Invalid resolution format. Use WIDTHxHEIGHT (e.g., 640x480)")
    sys.exit(1)
CAMERA_WIDTH = int(resolution_parts[0])
CAMERA_HEIGHT = int(resolution_parts[1])
FRAME_CENTER_X = CAMERA_WIDTH // 2
FRAME_CENTER_Y = CAMERA_HEIGHT // 2

# Control parameters (can be tuned)
DEAD_ZONE_X = 30  # Pixels - no movement if tag is within this distance from center X
DEAD_ZONE_Y = 30  # Pixels - no movement if tag is within this distance from center Y
THRESHOLD_X = 80  # Pixels - minimum offset to trigger turn
THRESHOLD_Y = 60  # Pixels - minimum offset to trigger forward/backward

print(f"[INFO] Frame center: ({FRAME_CENTER_X}, {FRAME_CENTER_Y})")
print(f"[INFO] Dead zones: X={DEAD_ZONE_X}px, Y={DEAD_ZONE_Y}px")
print(f"[INFO] Movement thresholds: X={THRESHOLD_X}px, Y={THRESHOLD_Y}px")

# Initialize serial communication if requested
serial_port = None
if args["serial_port"] or SERIAL_AVAILABLE:
    if not SERIAL_AVAILABLE:
        print("[WARNING] pyserial not available. Install with: pip3 install --user pyserial")
    else:
        try:
            port = args["serial_port"]
            if port is None:
                # Auto-detect Arduino port
                ports = serial.tools.list_ports.comports()
                arduino_ports = [p.device for p in ports if 'Arduino' in p.description or 'USB' in p.description or 'ACM' in p.device or 'USB' in p.device]
                if arduino_ports:
                    port = arduino_ports[0]
                    print(f"[INFO] Auto-detected Arduino port: {port}")
                else:
                    print("[WARNING] Could not auto-detect Arduino port. Use --serial-port to specify.")
                    print("[INFO] Available ports:")
                    for p in ports:
                        print(f"  - {p.device}: {p.description}")
            else:
                print(f"[INFO] Using specified serial port: {port}")
            
            if port:
                serial_port = serial.Serial(port, args["baud_rate"], timeout=1)
                time.sleep(2)  # Wait for Arduino to reset
                print(f"[INFO] Serial communication initialized at {args['baud_rate']} baud")
        except Exception as e:
            print(f"[WARNING] Failed to initialize serial communication: {e}")
            print("[INFO] Continuing without serial communication...")
            serial_port = None

# Initialize the video stream
print("[INFO] Starting video stream...")
use_picamera = False
picamera2 = None
videostream = None

if args["videosource"].lower() == "picamera" and PICAMERA2_AVAILABLE:
    try:
        picamera2 = Picamera2()
        # Configure camera for 640x480 at ~30fps
        camera_config = picamera2.create_video_configuration(
            main={"size": (CAMERA_WIDTH, CAMERA_HEIGHT), "format": "RGB888"},
            controls={"FrameRate": 30}
        )
        picamera2.configure(camera_config)
        picamera2.start()
        use_picamera = True
        print(f"[INFO] Using Raspberry Pi Camera Module v2 at {CAMERA_WIDTH}x{CAMERA_HEIGHT}")
    except Exception as e:
        print(f"[WARNING] Failed to initialize Pi Camera: {e}")
        print("[INFO] Falling back to USB webcam...")
        use_picamera = False

if not use_picamera:
    # Try USB webcam
    try:
        video_index = int(args["videosource"]) if args["videosource"].isdigit() else 0
        videostream = cv2.VideoCapture(video_index)
        if videostream.isOpened():
            videostream.set(cv2.CAP_PROP_FRAME_WIDTH, CAMERA_WIDTH)
            videostream.set(cv2.CAP_PROP_FRAME_HEIGHT, CAMERA_HEIGHT)
            videostream.set(cv2.CAP_PROP_FPS, 30)
            print(f"[INFO] Using USB webcam (index {video_index}) at {CAMERA_WIDTH}x{CAMERA_HEIGHT}")
        else:
            print("[ERROR] Cannot open USB webcam")
            sys.exit(1)
    except ValueError:
        print(f"[ERROR] Invalid video source: {args['videosource']}")
        print("[INFO] Use 'picamera' for Pi Camera Module or integer for USB webcam index")
        sys.exit(1)

# Function to generate movement command based on tag position
def generate_command(tag_center_x, tag_center_y, frame_center_x, frame_center_y):
    """
    Generate movement command based on tag position relative to frame center.
    Returns: (command, offset_x, offset_y)
    """
    offset_x = tag_center_x - frame_center_x
    offset_y = tag_center_y - frame_center_y
    
    # Check dead zone (no movement if tag is close to center)
    if abs(offset_x) < DEAD_ZONE_X and abs(offset_y) < DEAD_ZONE_Y:
        return ("STOP", offset_x, offset_y)
    
    # Determine primary movement direction (prioritize X for turning)
    command = None
    
    # Check horizontal offset (left/right turn)
    if abs(offset_x) >= THRESHOLD_X:
        if offset_x < 0:
            command = "CRAB_LEFT"
        else:
            command = "CRAB_RIGHT"
    # Check vertical offset (forward/backward)
    elif abs(offset_y) >= THRESHOLD_Y:
        if offset_y < 0:  # Tag is above center (robot should move forward)
            command = "FORWARD"
        else:  # Tag is below center (robot should move backward)
            command = "BACKWARD"
    else:
        command = "STOP"
    
    return (command, offset_x, offset_y)

# Main detection loop
print("[INFO] Starting detection loop. Press 'q' to quit.")
frame_count = 0
last_command = None

while True:
    # Capture frame-by-frame
    if use_picamera:
        frame = picamera2.capture_array()
        # Convert RGB to BGR for OpenCV
        frame = cv2.cvtColor(frame, cv2.COLOR_RGB2BGR)
        ret = True
    else:
        ret, frame = videostream.read()
        if not ret:
            print("[ERROR] Can't receive frame (stream end?). Exiting ...")
            break

    if not ret:
        continue

    # Preprocess image for better detection (especially for phone screens)
    # Convert to grayscale
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    
    # Apply adaptive thresholding to handle varying lighting
    adaptive_thresh = cv2.adaptiveThreshold(
        gray, 255, cv2.ADAPTIVE_THRESH_GAUSSIAN_C, 
        cv2.THRESH_BINARY, 11, 2
    )
    
    # Also try with contrast enhancement
    clahe = cv2.createCLAHE(clipLimit=2.0, tileGridSize=(8,8))
    enhanced = clahe.apply(gray)
    
    # Try detection on multiple preprocessed versions
    # First try on original grayscale
    corners, ids, rejected = detector.detectMarkers(gray)
    
    # If no detection, try on enhanced image
    if ids is None or len(ids) == 0:
        corners, ids, rejected = detector.detectMarkers(enhanced)
    
    # If still no detection, try on adaptive threshold
    if ids is None or len(ids) == 0:
        corners, ids, rejected = detector.detectMarkers(adaptive_thresh)
    
    # Draw frame center crosshair
    cv2.line(frame, (FRAME_CENTER_X - 20, FRAME_CENTER_Y), 
             (FRAME_CENTER_X + 20, FRAME_CENTER_Y), (128, 128, 128), 1)
    cv2.line(frame, (FRAME_CENTER_X, FRAME_CENTER_Y - 20), 
             (FRAME_CENTER_X, FRAME_CENTER_Y + 20), (128, 128, 128), 1)
    
    # Draw dead zone rectangle
    cv2.rectangle(frame, 
                  (FRAME_CENTER_X - DEAD_ZONE_X, FRAME_CENTER_Y - DEAD_ZONE_Y),
                  (FRAME_CENTER_X + DEAD_ZONE_X, FRAME_CENTER_Y + DEAD_ZONE_Y),
                  (64, 64, 64), 1)
    
    # Debug: Show preprocessing images if requested
    if args.get("debug", False) and not args["no_display"]:
        # Resize for debug display
        gray_small = cv2.resize(gray, (320, 240))
        enhanced_small = cv2.resize(enhanced, (320, 240))
        thresh_small = cv2.resize(adaptive_thresh, (320, 240))
        # Create debug window with multiple views
        debug_frame = cv2.hconcat([
            cv2.cvtColor(gray_small, cv2.COLOR_GRAY2BGR),
            cv2.cvtColor(enhanced_small, cv2.COLOR_GRAY2BGR),
            cv2.cvtColor(thresh_small, cv2.COLOR_GRAY2BGR)
        ])
        cv2.imshow("Debug: Original | Enhanced | Threshold", debug_frame)

    # If at least one ArUco marker detected
    tag_detected = False
    if ids is not None:
        ids = ids.flatten()

        # Process the first expected tag (or first tag if no expected tags)
        for (markerCorner, markerID) in zip(corners, ids):
            # Extract the corners in top-left, top-right, bottom-right, bottom-left order
            corners_reshaped = markerCorner.reshape((4, 2))
            (topLeft, topRight, bottomRight, bottomLeft) = corners_reshaped

            # Convert each coordinate to integer
            topRight = (int(topRight[0]), int(topRight[1]))
            bottomRight = (int(bottomRight[0]), int(bottomRight[1]))
            bottomLeft = (int(bottomLeft[0]), int(bottomLeft[1]))
            topLeft = (int(topLeft[0]), int(topLeft[1]))

            # Check if this is an expected tag from the tags folder
            is_expected_tag = expected_tag_ids and markerID in expected_tag_ids
            
            # Only process expected tags (or all tags if no expected tags defined)
            if expected_tag_ids and not is_expected_tag:
                continue
            
            tag_detected = True
            
            # Choose color: bright green for expected tags, yellow for others
            box_color = (0, 255, 0) if is_expected_tag else (0, 255, 255)
            text_color = (0, 255, 0) if is_expected_tag else (0, 255, 255)

            # Draw bounding box
            cv2.line(frame, topLeft, topRight, box_color, 2)
            cv2.line(frame, topRight, bottomRight, box_color, 2)
            cv2.line(frame, bottomRight, bottomLeft, box_color, 2)
            cv2.line(frame, bottomLeft, topLeft, box_color, 2)

            # Compute and draw the center point
            cX = int((topLeft[0] + bottomRight[0]) / 2.0)
            cY = int((topLeft[1] + bottomRight[1]) / 2.0)
            cv2.circle(frame, (cX, cY), 6, (0, 0, 255), -1)
            
            # Draw line from frame center to tag center
            cv2.line(frame, (FRAME_CENTER_X, FRAME_CENTER_Y), (cX, cY), (255, 0, 0), 2)

            # Calculate tag size (for distance estimation)
            tag_width = abs(topRight[0] - topLeft[0])
            tag_height = abs(bottomLeft[1] - topLeft[1])
            tag_size = max(tag_width, tag_height)

            # Generate movement command
            command, offset_x, offset_y = generate_command(cX, cY, FRAME_CENTER_X, FRAME_CENTER_Y)
            
            # Display command and position info
            info_text = f"ID:{markerID} | {command} | Offset:({offset_x:+4d},{offset_y:+4d})"
            cv2.putText(frame, info_text, (10, 30),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (255, 255, 255), 2)
            cv2.putText(frame, info_text, (10, 30),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 0, 0), 1)

            # Draw the ArUco ID with indicator if it's an expected tag
            id_text = str(markerID)
            if is_expected_tag:
                id_text += " ✓"
            cv2.putText(frame, id_text, (topLeft[0], topLeft[1] - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.5, text_color, 2)
            
            # Output command if requested and send via serial (only when command changes)
            if command != last_command:
                if args["output_commands"]:
                    print(f"[COMMAND] {command} | Tag ID: {markerID} | Offset: ({offset_x:+4d}, {offset_y:+4d})")
                
                # Send command via serial to Arduino
                if serial_port and serial_port.is_open and command != "STOP":
                    try:
                        # Format: "COMMAND n\n" or just "COMMAND\n" for single actions
                        if command in ["FORWARD", "BACKWARD", "CRAB_LEFT", "CRAB_RIGHT"]:
                            # Send with repeat count of 1
                            cmd_str = f"{command} 1\n"
                        else:
                            cmd_str = f"{command}\n"
                        
                        serial_port.write(cmd_str.encode('utf-8'))
                        serial_port.flush()
                        if args["output_commands"]:
                            print(f"[SERIAL] Sent: {cmd_str.strip()}")
                    except Exception as e:
                        print(f"[ERROR] Serial write failed: {e}")
                        serial_port = None
                
                last_command = command
            
            # Only process first matching tag
            break
    
    if not tag_detected:
        if args["output_commands"] and last_command != "TURN":
            print("[COMMAND] TURN")
            last_command = "TURN"

            if serial_port and serial_port.is_open:
                serial_port.write(b"TURN\n")

            last_command = "TURN"
        
        # Don't send TURN via serial (too frequent when tag is not visible)
        # Only send when transitioning from tag detected to no tag
        
        # Display "No tag detected" message
        cv2.putText(frame, "No tag detected", (10, 30),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 0, 255), 2)

    # Show the frame
    if not args["no_display"]:
        cv2.imshow("ArUco markers detector", frame)

    # Quit on 'q'
    key = cv2.waitKey(1) & 0xFF
    if key == ord("q"):
        break
    
    frame_count += 1

print("[INFO] Closing video stream...")
if use_picamera and picamera2:
    picamera2.stop()
elif videostream:
    videostream.release()
if serial_port and serial_port.is_open:
    serial_port.close()
    print("[INFO] Serial port closed")
if not args["no_display"]:
    cv2.destroyAllWindows()
print(f"[INFO] Processed {frame_count} frames")
