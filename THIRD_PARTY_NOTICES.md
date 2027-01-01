# Third-party notices

## DJI Onboard SDK

The [original DJI camera sample](03-M300-SSD/camera-stream-callback-sample.cpp) retains the 2017 DJI copyright and MIT-style permission notice in its source. The SDK and other assets remain subject to their respective terms.

## TensorFlow SSD MobileNet V3 Large COCO

The pretrained `frozen_inference_graph.pb` used in this experiment is the unmodified January 14, 2020 release from the [TensorFlow 1 Detection Model Zoo](https://github.com/tensorflow/models/blob/master/research/object_detection/g3doc/tf1_detection_zoo.md). It was not fine-tuned for this project. The original file was verified byte-for-byte against the upstream archive and is no longer bundled.

- [Original model archive](https://storage.googleapis.com/download.tensorflow.org/models/object_detection/ssd_mobilenet_v3_large_coco_2020_01_14.tar.gz)
- Historical repository path: `03-M300-SSD/ssd_mobilenet_v3_large_coco_2020_01_14/frozen_inference_graph.pb`
- Frozen graph SHA-256: `3c95e720eed1bbaf264048ab8fbe6765e5b3a64fafe64020cd53ecd14ccf2c58`
- [TensorFlow Models upstream licence](LICENSES/tensorflow-models.txt): Apache 2.0 applies to the source directories specified in that upstream licence. The model archive itself does not include an explicit licence for the separately hosted weights; the upstream licence is provided for attribution and reference, not as an assertion that the checkpoint is covered or a licence for this repository.

The original configuration, class labels and source code are preserved.
