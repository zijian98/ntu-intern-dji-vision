# FlyDJI · Android camera controls and drone vision

I built [FlyDJI](01-FlyDJI-2021/) in Java during my 2021 internship. The app uses the DJI Mobile SDK to give a pilot a live camera view, flight controls and waypoint planning. I later explored how computer vision could help inspectors spot cracks in drone footage.

## Camera controls and tracking

The [camera screen](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/CameraActivity.java) displays the drone’s video feed and lets the pilot take photos and record video. I connected two DJI features to the live view.

- **[ActiveTrack](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/TrackingActivity.java)** updates a box around the selected subject as the SDK reports its position.
- **[TapFly](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/PointingActivity.java)** lets the pilot choose a flight direction by tapping the camera view.

## Crack detection demonstration

On 31 May 2022, our team demonstrated a [Faster R-CNN prototype](02-Crack-Detector/) during a scheduled façade inspection at Botanic Gardens View, Singapore. We recorded the demonstration with a DJI Mavic Mini and ran a second trial with a Phantom 4 Pro V2 the next day.

In both trials, **we moved the drones by hand** while their onboard cameras recorded the footage. The green boxes show where the PyTorch model predicted cracks.

| Mavic Mini · 31 May 2022 · 4× speed | Phantom 4 Pro V2 · 1 June 2022 |
|---|---|
| ![Green boxes mark possible cracks at the base of a wall](docs/mavic-mini-crack-detection.gif) | ![Green boxes follow a branching crack across a concrete surface](docs/phantom-4-pro-crack-detection.gif) |

Watch the full recordings on YouTube · [Mavic Mini](https://youtu.be/JP0161wj_BE) · [Phantom 4 Pro V2](https://youtu.be/K-uFKsQzlFU)

## Onboard detection with the Matrice 300 RTK

My work with the M300 RTK began during the internship. I adapted a [DJI Onboard SDK camera sample](03-M300-SSD/camera-stream-callback-sample.cpp) in C++ to process frames from the drone’s first-person camera. The application runs a [TensorFlow SSD detector](03-M300-SSD/) through OpenCV DNN and saves annotated frames for inspection.

I built on this camera integration in my NTU final-year project, deploying a YOLOv5s detector for cracks and corrosion.

---

*I used AI to help update the documentation. I preserved the original code apart from redacting the API keys.*
