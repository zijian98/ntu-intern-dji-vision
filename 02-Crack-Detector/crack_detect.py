import os
import pandas as pd
import numpy as np
import torch
import torchvision
import cv2
import time
import imutils
from imutils.video import FPS
from imutils.video import VideoStream
from PIL import Image
import torchvision.transforms as T
from matplotlib import pyplot as plt
import torchvision
from torchvision.models.detection.faster_rcnn import FastRCNNPredictor
import pafy

WEIGHTS_FILE = "./models_new/New_model_crack_mixed_resnet50_fRCNN_bs4_ep20.pt"
print("Using model from " + WEIGHTS_FILE)

torch.cuda.set_device(0)
gpu_device = torch.device('cuda')
cpu_device = torch.device("cpu")

model = torchvision.models.detection.fasterrcnn_resnet50_fpn(pretrained=True, pretrained_backbone=True)
num_classes = 2  # 1 class (crack) + background
in_features = model.roi_heads.box_predictor.cls_score.in_features
model.roi_heads.box_predictor = FastRCNNPredictor(in_features, num_classes)
# -----------------------------------------------------------

# WEIGHTS_FILE = "model_crack_resnet50_fRCNN_bs10_ep10.pt"
model.load_state_dict(torch.load(WEIGHTS_FILE))
model.to(gpu_device)
model.eval()
j = 0

cv2.startWindowThread()
url = "https://youtu.be/YOUR_VIDEO_ID"
video = pafy.new(url)
best = video.getbest(preftype="mp4")
cap = cv2.VideoCapture(best.url) # Set cap = cv2.VideoCapture(0) for HDMI capture or webcam
cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)
cap.set(cv2.CAP_PROP_FPS, 30)

while True:
    success, frame = cap.read()
    frame = cv2.resize(frame, (1280, 720))
    orig = frame.copy()

    # convert the frame from BGR to RGB channel ordering and change
    # the frame from channels last to channels first ordering
    frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
    frame = frame.transpose((2, 0, 1))
    # add a batch dimension, scale the raw pixel intensities to the
    # range [0, 1], and convert the frame to a floating point tensor
    frame = np.expand_dims(frame, axis=0)
    frame = frame / 255.0
    frame = torch.Tensor(frame)
    # send the input to the device and pass the it through the
    # network to get the detections and predictions
    frame = frame.to(gpu_device)
    detections = model(frame)[0]

    for i in range(0, len(detections["boxes"])):
        # extract the confidence (i.e., probability) associated with
        # the prediction
        confidence = detections["scores"][i]
        # filter out weak detections by ensuring the confidence is
        # greater than the minimum confidence
        if confidence > 0.9:
            # extract the index of the class label from the
            # detections, then compute the (x, y)-coordinates of
            # the bounding box for the object
            idx = int(detections["labels"][i])
            box = detections["boxes"][i].detach().cpu().numpy()
            (startX, startY, endX, endY) = box.astype("int")
            # draw the bounding box and label on the frame
            label = "Crack: {:.2f}%".format(confidence * 100)
            cv2.rectangle(orig, (startX, startY), (endX, endY), (0, 255, 0), 2)
            y = startY - 15 if startY - 15 > 15 else startY + 15
            cv2.putText(orig, label, (startX, y), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)

    cv2.imshow('Crack Detector', orig)

    key = cv2.waitKey(1)  # Must include for it to work (Capture frame every 1ms)

    # Press Q to stop running
    if key == 81 or key == 113:
        break


cap.release()
cv2.destroyAllWindows()
