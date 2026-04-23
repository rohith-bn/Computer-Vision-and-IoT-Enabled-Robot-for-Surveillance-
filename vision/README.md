# Vision Module

The vision module reads frames from the ESP32-CAM HTTP endpoint and applies
OpenCV Haar cascade detection to highlight human faces/intruders in the video
stream.

## Files

- `intruder_detection.py` - script version of the detection pipeline.
- `intruder_detection.ipynb` - original notebook used during project development.
- `haarcascade_frontalface_default.xml` - Haar cascade classifier used for face detection.
- `requirements.txt` - Python dependencies for the script/notebook.

## Run

Install dependencies:

```bash
pip install -r vision/requirements.txt
```

Run the detector after replacing the camera URL with your ESP32-CAM IP:

```bash
python vision/intruder_detection.py --url http://192.168.1.100/cam-hi.jpg
```

Press `q` to close the video window.
