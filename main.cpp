#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/calib3d.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " {left_image} {right_image} [{min_disparity} {num_disparity} {block_size}]" << std::endl;
        return 0;
    }
    std::string left_image_file = argv[1];
    std::string right_image_file = argv[2];

    // Load rectified stereo images (grayscale)
    Mat imgLeft = imread(left_image_file, IMREAD_GRAYSCALE);
    Mat imgRight = imread(right_image_file, IMREAD_GRAYSCALE);

    if (imgLeft.empty() || imgRight.empty()) {
        cout << "Could not load left or right image!" << endl;
        return -1;
    }

    // StereoSGBM parameters
    int minDisparity = 0;
    int numDisparities = 16*4; // must be multiple of 16
    int blockSize = 21;          // odd number (5-21)
    // int P1 = 8 * imgLeft.channels() * blockSize * blockSize;
    // int P2 = 32 * imgLeft.channels() * blockSize * blockSize;
    // int disp12MaxDiff = 1;
    // int preFilterCap = 63;
    // int uniquenessRatio = 5;
    // int speckleWindowSize = 100;
    // int speckleRange = 32;

    if (argc > 3) {
        minDisparity = std::stoi(argv[3]);
    }
    if (argc > 4) {
        numDisparities = std::stoi(argv[4]);
    }
    if (argc > 5) {
        blockSize = std::stoi(argv[5]);
    }

    Ptr<StereoSGBM> stereo = StereoSGBM::create(
        minDisparity,
        numDisparities,
        blockSize
        // P1,
        // P2,
        // disp12MaxDiff,
        // preFilterCap,
        // uniquenessRatio,
        // speckleWindowSize,
        // speckleRange
    );

    Mat disparity;
    stereo->compute(imgLeft, imgRight, disparity);

    // Normalize disparity for display
    Mat disp8;
    disparity.convertTo(disp8, CV_8U, 255.0/(numDisparities*16.0));

    // median blur to remove small speckles
    medianBlur(disp8, disp8, 5);

    // Show and save result
    imshow("Disparity Map", disp8);
    imwrite("disparity.png", disp8);

    cout << "Disparity map saved as disparity.png" << endl;
    waitKey(0);
    return 0;
}
