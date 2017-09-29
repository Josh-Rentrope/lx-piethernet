#include "opencv2/opencv.hpp"
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/objdetect/objdetect.hpp>

#include <arpa/inet.h>
#include <iostream>
#include <math.h>
#include <net/if.h>
#include <queue>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

#include "functions.h"

/**
 * @function main
 * This function will broker to the other functions defined in functions.h as
 * needed
 * Two main modes for this code: Sender and Transmitter
 * Sender just connects to the other pi and sends the cam data
 * The transmitter will wait to read data on an incoming port before sending
 */

int capDev = 0;
int main(int argc, const char **argv) {
  int mode = 0;
  int piInt;
  int *piSocket = &piInt;
  *piSocket = -1;
  int lcSocket = setupListener(5010, piSocket);

  while (1) {
    cv::Mat img;
    img = cv::Mat::zeros(480, 640, CV_8UC3);
    int imgSize = img.total() * img.elemSize();
    uchar *iptr = img.data;
    int bytes = 0;

    if ((bytes = recv(*piSocket, iptr, imgSize, MSG_WAITALL)) == -1) {
      std::cerr << "recv failed, received bytes = " << bytes << std::endl;
      close(*piSocket);
      close(lcSocket);
      *piSocket = -1;
      lcSocket = setupListener(5010, piSocket);
      usleep(1000000);
    } else {
      cv::imshow("CV Video Client", img);
    }
    cv::waitKey(1);
  }

  return 0;
}
