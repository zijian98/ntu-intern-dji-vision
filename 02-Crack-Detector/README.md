# Crack detection with Faster R-CNN

I used a PyTorch Faster R-CNN model with a ResNet-50 backbone to locate possible cracks in video. The [detector](crack_detect.py) draws a green box and confidence score for each prediction above 90%.

The detector uses a separate trained PyTorch checkpoint.

## Trial recordings

- [DJI Mavic Mini · 31 May 2022 · 4× speed](https://youtu.be/JP0161wj_BE)
- [DJI Phantom 4 Pro V2 · 1 June 2022](https://youtu.be/K-uFKsQzlFU)

[View the demonstrations side by side](../README.md#crack-detection-demonstration)
