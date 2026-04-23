import argparse
import pathlib
import urllib.request

import cv2
import numpy as np


def parse_args():
    parser = argparse.ArgumentParser(
        description="Detect intruders from an ESP32-CAM image stream."
    )
    parser.add_argument(
        "--url",
        default="http://192.168.1.100/cam-hi.jpg",
        help="ESP32-CAM snapshot URL, for example http://192.168.1.100/cam-hi.jpg",
    )
    parser.add_argument(
        "--cascade",
        default=str(pathlib.Path(__file__).with_name("haarcascade_frontalface_default.xml")),
        help="Path to the Haar cascade XML file.",
    )
    return parser.parse_args()


def main():
    args = parse_args()
    face_cascade = cv2.CascadeClassifier(args.cascade)

    if face_cascade.empty():
        raise RuntimeError(f"Unable to load Haar cascade: {args.cascade}")

    cv2.namedWindow("forest_monitor", cv2.WINDOW_AUTOSIZE)

    while True:
        image_response = urllib.request.urlopen(args.url, timeout=5)
        image_np = np.array(bytearray(image_response.read()), dtype=np.uint8)
        frame = cv2.imdecode(image_np, -1)

        if frame is None:
            continue

        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        faces = face_cascade.detectMultiScale(gray, scaleFactor=1.1, minNeighbors=5)

        for x, y, w, h in faces:
            cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 0, 255), 3)
            cv2.putText(
                frame,
                "Intruder Detected",
                (x + 5, y + 15),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.5,
                (0, 255, 0),
                2,
            )

        cv2.imshow("forest_monitor", frame)

        if cv2.waitKey(5) == ord("q"):
            break

    cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
