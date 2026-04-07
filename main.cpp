#include<openCV2/core.hpp>
#include<opencv2/imgproc.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgcodecs.hpp>
#include "opencv2/videoio.hpp"
#include "opencv2/objdetect.hpp"
#include<iostream>
#include<string>;

using namespace cv;
using namespace std;




int main() {

    int Up=0, Right=0, Down=0, Left=0;
    int Counter = 0;
    int CounterON = 0;

    int limit = 0;
    int rowLimit = 0;
    string string1 = "";



    int colorRed = 0xD4;
    int colorGreen = 0x17;
    int colorBlue = 0x30;
    int colorDeviation = 35; // you can adjust this deviation for better results



    cout << "Andres Bernardez presents..." << endl;
    cout << endl<< endl;
    cout << "*****   Viking Counter *****" << endl;
    cout << endl << endl;
    cout << "Current Color: R=" << std::hex << colorRed << " G=" << std::hex << colorGreen << " B=" << std::hex << colorBlue << endl<<endl;
    cout << "Select percent(from 0 to 100) of windows limit (if current color go up the limit the count increases)" << endl;
	
    cin >> limit;

    if (limit < 0) limit = 0;
    if (limit > 99) limit = 100;

    limit = 100 - limit;
    
    cout << endl << endl << "For closing the program press 'ESC'" << endl;
    cout << endl << "press any key to start" << endl;
    cin;

	

    cv::Scalar RedColor(0, 0, 255);
    cv::Scalar BlueColor(255, 0, 0);


    cv::Point textPoint(20, 40);



	

    VideoCapture capture;
    
    capture.open(0);///first camera on device
    if (!capture.isOpened())
    {
        cout << "--(!)Error opening video capture\n";
        return -1;
    }

    namedWindow("vikWin", WINDOW_AUTOSIZE);
    Mat frame;
    while (capture.read(frame))
    {
        if (frame.empty())
        {
            cout << "--(!) No captured frame -- Break!\n";
            break;
        }

        Up = frame.rows-1;
        Left = frame.cols-1;
        Down = 0;
        Right = 0;

        rowLimit = ((frame.rows-1) * limit)/100;
       
        
        cv::Point limitP1(0, rowLimit);
        cv::Point limitP2(frame.cols - 1, rowLimit);

       



        for (int r = 0; r < frame.rows; ++r) {
            // Obtener puntero a la fila r
            Vec3b* ptr = frame.ptr<Vec3b>(r);
            for (int c = 0; c < frame.cols; ++c) {
                
                //ptr[c][0] B
                //ptr[c][1] G
                //ptr[c][2] R
                //ptr[c][3] A  (transparence not used)

                //ORANGE DETECTOR range
                //RED>160  28<GREEN<110  BLUE<90  //you can adjust this colors limits
                if ((ptr[c][0] > colorBlue - colorDeviation && ptr[c][0] < colorBlue+ colorDeviation )&& (ptr[c][1] > colorGreen - colorDeviation && ptr[c][1] < colorGreen + colorDeviation)&& (ptr[c][2] > colorRed - colorDeviation && ptr[c][2] < colorRed + colorDeviation)) {

                    if (r < Up)Up = r;
                    if (r > Down)Down = r;
                    if (c < Left)Left = c;
                    if (c > Right)Right = c;
                }

            }
        }


        // Draw Limit
    cv::line(frame, limitP1, limitP2, BlueColor);
    

    //  Draw rectangle on orange Object
    cv::Rect rectangle1(Left, Up, Right - Left, Down - Up);

        cv::rectangle(frame, rectangle1, RedColor);



        /// detecting limit
        
        if (Up < rowLimit+2) {

            if (CounterON == 0) {
                CounterON = 1;
                Counter++;
            }

        }
        if (Up > rowLimit + 20) {
            if (CounterON == 1) CounterON = 0; 
        }

        string1="Count: "+ std::to_string(Counter);
        
        cv::putText(frame, string1, textPoint,
            cv::FONT_HERSHEY_SIMPLEX,
            1.0,
            BlueColor,
            2);

        imshow("vikWin", frame);


        if (waitKey(10) == 27)
        {
            break; // escape
        }
    }




	cv::destroyWindow("vikWin");

	return 0;
}