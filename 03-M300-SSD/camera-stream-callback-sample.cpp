/*! @file camera_stream_poll_sample.cpp
 *  @version 4.0.0
 *  @date Feb 1st 2018
 *
 *  @brief
 *  AdvancedSensing, Camera Stream API usage in a Linux environment.
 *  This sample shows how to use a callback function to process (view) the FPV or
 *  main camera image.
 *  (Optional) With OpenCV installed, user can visualize the images
 *
 *  @Copyright (c) 2017 DJI
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * */


#include "dji_vehicle.hpp"
#include "dji_linux_helpers.hpp"
#include <iostream>
#include <pthread.h>

#ifdef OPEN_CV_INSTALLED
#include "/usr/local/include/opencv4/opencv2/opencv.hpp"
#include "/usr/local/include/opencv4/opencv2/highgui/highgui.hpp"
#include "/usr/local/include/opencv4/opencv2/dnn.hpp" 
#include "/usr/local/include/opencv4/opencv2/dnn/all_layers.hpp" 
#include "/usr/local/include/opencv4/opencv2/imgproc/imgproc.hpp" 
#include "/usr/local/include/opencv4/opencv2/objdetect/objdetect.hpp" 

using namespace cv::dnn; 
using namespace cv;
#endif

using namespace DJI::OSDK;
using namespace std;

int main(int argc, char** argv)
{
    bool f = false;
    bool m = false;
    int frame_count = 0;
    char c = 0;
    cout << "Please enter the type of camera stream you want to view\n"
        << "m: Main Camera\n"
        << "f: FPV  Camera" << endl;
    cin >> c;

    switch (c)
    {
    case 'm':
        m = true; break;
    case 'f':
        f = true; break;
    default:
        cout << "No camera selected";
        return 1;
    }

    // Setup OSDK.
    bool enableAdvancedSensing = true;
    LinuxSetup linuxEnvironment(argc, argv, enableAdvancedSensing);
    Vehicle* vehicle = linuxEnvironment.getVehicle();
    const char* acm_dev = linuxEnvironment.getEnvironment()->getDeviceAcm().c_str();
    vehicle->advancedSensing->setAcmDevicePath(acm_dev);
    if (vehicle == NULL)
    {
        std::cout << "Vehicle not initialized, exiting.\n";
        return -1;
    }

    char fpvName[] = "FPV_CAM";
    char mainName[] = "MAIN_CAM";

    bool camResult = false;
    if (f)
    {
        camResult = vehicle->advancedSensing->startFPVCameraStream();
        if(!camResult)
        {
            cout << "Failed to Open Camera" << endl;
            return 1;
        }
        CameraRGBImage img;

        // Get class labels
        std::vector<std::string> class_names;
        ifstream ifs(string("/home/nvidia/Downloads/Object_Detection/Labels.txt").c_str()); // Edit this path to Labels.txt
        string line;
        while (getline(ifs, line))
        {
            class_names.push_back(line);
        }

        // load the neural network model 
        auto model = readNetFromTensorflow(
            "/home/nvidia/Downloads/Object_Detection/frozen_inference_graph.pb",
            "/home/nvidia/Downloads/Object_Detection/ssd_mobilenet_v3_large_coco_2020_01_14.pbtxt"); //Edit this path to .pb file and .pbtxt file

        // Use GPU (Not applicable to DJI Manifold 2G)
        model.setPreferableBackend(cv::dnn::DNN_BACKEND_CUDA);
        model.setPreferableTarget(cv::dnn::DNN_TARGET_CUDA_FP16);

        while (1)
        {
            vehicle->advancedSensing->getFPVCameraImage(img);
            Mat mat(img.height, img.width, CV_8UC3, img.rawData.data(), img.width * 3);
            Mat downsized;
            cv::resize(mat, downsized, Size(640, 480), INTER_AREA);
            Mat blob = blobFromImage(mat, 1.0 / 127.5, Size(300, 300), Scalar(127.5, 127.5, 127.5), true, false);
            model.setInput(blob);

            Mat output = model.forward();
            Mat detectionMat(output.size[2], output.size[3], CV_32F, output.ptr<float>());

            for (int i = 0; i < detectionMat.rows; i++)
            {
                int class_id = detectionMat.at<float>(i, 1);
                float confidence = detectionMat.at<float>(i, 2);

                if (confidence > 0.60 && class_id == 1)
                {
                    int box_x = static_cast<int>(detectionMat.at<float>(i, 3) * downsized.cols);
                    int box_y = static_cast<int>(detectionMat.at<float>(i, 4) * downsized.rows);
                    int box_width = static_cast<int>(detectionMat.at<float>(i, 5) * downsized.cols - box_x);
                    int box_height = static_cast<int>(detectionMat.at<float>(i, 6) * downsized.rows - box_y);

                    rectangle(downsized, Point(box_x, box_y), Point(box_x + box_width, box_y + box_height), Scalar(0, 255, 0), -1);
                    putText(downsized, class_names[class_id - 1].c_str(), Point(box_x, box_y - 5), FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 255, 255), 1);
                }
            }
            cvtColor(downsized, downsized, COLOR_RGB2BGR);
            imshow("Object", downsized);
            string filename = "/home/nvidia/Desktop/drone_img/frame_" + std::to_string(frame_count) + ".jpg";
            imwrite(filename, downsized);
            frame_count++;
            int k = cv::waitKey(1);
            if (k == 113)
            {
                break;
            }
        }
        vehicle->advancedSensing->stopFPVCameraStream();
    }
    else if (m)
    {
        camResult = vehicle->advancedSensing->startMainCameraStream();
    }

    if (!camResult)
    {
        cout << "Failed to open selected camera" << endl;
        return 1;
    }

    //cameraZoomControl(vehicle);     //run camera zoom control test

    // main thread just sleep
    // callback function will be called whenever a new image is ready
    return 0;
}
