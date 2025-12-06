import cv2
import argparse
import numpy as np
import sys
import os

# Argument parser
parser = argparse.ArgumentParser(description="Generate an ArUco tag image.")
parser.add_argument("-i", "--id", type=int, required=True, help="ID of ArUco tag to generate")
parser.add_argument("-t", "--type", type=str, default="DICT_ARUCO_ORIGINAL",
                    help="Dictionary used to generate the ArUco tag")
parser.add_argument("-o", "--output", default="./", help="Output directory to save the ArUco tag")
args = vars(parser.parse_args())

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

# Verify that the dictionary supplied as an argument exists and is supported
if ARUCO_DICT.get(args["type"], None) is None:
    print(f"[ERROR] Dictionary '{args['type']}' of ArUco tags is not supported.")
    sys.exit(0)

# Load the ArUco dictionary
arucoDict = cv2.aruco.getPredefinedDictionary(ARUCO_DICT[args["type"]])

# Allocate memory for the image that will contain the ArUco tag
tag_image = np.zeros((300, 300, 1), dtype="uint8")

# Draw the ArUco tag on the image
cv2.aruco.generateImageMarker(arucoDict, args["id"], 300, tag_image, 1)

# Ensure output directory exists
os.makedirs(args["output"], exist_ok=True)

# Create output file name
output_name = os.path.join(args["output"], f"{args['type']}_id_{args['id']}.png")

# Save the ArUco tag into a file
cv2.imwrite(output_name, tag_image)
print(f"[INFO] ArUco tag saved to {output_name}")

# Display the ArUco tag on the screen
cv2.imshow("ArUco Tag", tag_image)
cv2.waitKey(0)
cv2.destroyAllWindows()