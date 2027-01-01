# FlyDJI · Android camera controls and drone vision

**NTU internship · 2021 · Android development and computer vision**

I built [FlyDJI](01-FlyDJI-2021/) in Java while learning Android development. Using the DJI Mobile SDK, I connected the [main menu](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/MainActivity.java) to a live camera view, flight controls and waypoint planning.

I also began working with the Matrice 300 RTK during the internship. In a separate follow-up in 2022, I tested crack detection on recorded footage from two smaller drones.


> **Historical project archive.** The original implementation and experimental results are retained for reference; this is not an actively maintained or currently validated software release.

## Hardware and software

| Task | Hardware | Software |
|---|---|---|
| FlyDJI app | Android device connected to a DJI aircraft | Android Studio, Java 8, Android SDK 31, DJI Mobile SDK 4.15 and UX SDK 4.14 |
| Crack detection | Mavic Mini and Phantom 4 Pro V2 cameras for recording, NVIDIA GPU for inference | Python, PyTorch, Torchvision, OpenCV and CUDA |
| Onboard detection | Matrice 300 RTK with an NVIDIA Jetson onboard computer | C++, DJI Onboard SDK 4.1.0 and OpenCV DNN with CUDA FP16 |

## Camera controls and tracking

The [camera screen](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/CameraActivity.java) displays the drone’s video feed and lets the pilot take photos and record video. I connected two DJI features to the live view.

- **[ActiveTrack](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/TrackingActivity.java)** updates a box around the selected subject as the SDK reports its position.
- **[TapFly](01-FlyDJI-2021/app/src/main/java/com/dji/flydji_new/PointingActivity.java)** lets the pilot choose a flight direction by tapping the camera view.

## Crack detection demonstration

On 31 May 2022, our team demonstrated a [Faster R-CNN prototype](02-Crack-Detector/) during a scheduled façade inspection at Botanic Gardens View, Singapore. We recorded the demonstration with a DJI Mavic Mini and ran a second trial with a Phantom 4 Pro V2 the next day.

In both trials, **we moved the drones by hand** while their onboard cameras recorded the footage. I used Torchvision’s Faster R-CNN with a ResNet-50 backbone to analyse the recordings. The green boxes mark predictions above 90% confidence.

| Mavic Mini · 31 May 2022 · 4× speed | Phantom 4 Pro V2 · 1 June 2022 |
|---|---|
| ![Green boxes mark possible cracks at the base of a wall](docs/mavic-mini-crack-detection.gif) | ![Green boxes follow a branching crack across a concrete surface](docs/phantom-4-pro-crack-detection.gif) |

Watch the full recordings on YouTube · [Mavic Mini](https://youtu.be/JP0161wj_BE) · [Phantom 4 Pro V2](https://youtu.be/K-uFKsQzlFU)

## Onboard detection with the Matrice 300 RTK

My work with the M300 RTK began during the internship. I adapted a [DJI Onboard SDK camera sample](03-M300-SSD/camera-stream-callback-sample.cpp) to process live frames from the drone’s first-person camera. The Jetson runs a [TensorFlow SSD MobileNet V3 detector](03-M300-SSD/) and saves annotated frames for inspection.

I built on this camera integration in my NTU final-year project, deploying a YOLOv5s detector for cracks and corrosion.

## Related project and attribution

- [NTU final-year drone inspection project (2022–23)](https://github.com/zijian98/ntu-fyp-drone-inspection): the follow-on defect-detection work.
- The [DJI Onboard SDK](https://github.com/dji-sdk/Onboard-SDK) camera sample retains its original copyright and license notice in the source. See [third-party notices](THIRD_PARTY_NOTICES.md) for the unmodified TensorFlow detector's provenance, original download and upstream licence. Third-party SDKs and other assets remain subject to their respective terms. No repository-wide open-source license is declared.

---

*I used AI to help update the documentation. I preserved the original code apart from redacting the API keys.*
