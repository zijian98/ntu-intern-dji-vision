# Object detection on the M300 RTK

I adapted the DJI Onboard SDK camera stream sample to run a TensorFlow SSD MobileNet V3 detector in C++. The [camera loop](camera-stream-callback-sample.cpp) reads first-person camera frames, runs OpenCV DNN with CUDA FP16 and draws the predictions on the video.

This experiment tested whether the Jetson could process live camera frames. I later reused the camera integration for a YOLOv5s defect detector in my final-year project.

The SSD detector uses the original stock TensorFlow frozen graph (not bundled; see [model provenance and download](../THIRD_PARTY_NOTICES.md#tensorflow-ssd-mobilenet-v3-large-coco)), a [network configuration](ssd_mobilenet_v3_large_coco_2020_01_14.pbtxt) and [class labels](Labels.txt). The source paths refer to the onboard computer used for the experiment.
