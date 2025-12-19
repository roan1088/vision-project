Author: Rohan Chitrakar
CSCI 49369 - Computational Vision

For this project, I used OpenCV. Since I am using C++, I had to download the source files and build OpenCV using CMake.
The include folder contains all header files needed to compile the project.
The lib folder contains all the libraries that are needed to compile the project.
All other dlls that are required to be in the same folder as the main program are in the root folder. These are required to run the program.

To compile, use the command:
g++ -I.\include -L.\lib main.cpp -lopencv_core480 -lopencv_imgproc480 -lopencv_highgui480 -lopencv_imgcodecs480 -lopencv_calib3d480 -o main.exe

To run:
.\main.exe {left_image} {right_image} [{min_disparity} {num_disparity} {block_size}]
{min_disparity} {num_disparity} {block_size} are optional. they are by default: 0, 64 and 21

I have also included the executable file main.exe as well, in case of compiling issues.