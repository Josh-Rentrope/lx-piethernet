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
 * data to a seperately connected host
 * If there is no host connected to the transmitter, the transmitter will just
 * destroy the buffer
 */

int capDev = 0;
int main(int argc, const char **argv) {
  int mode = 0;
  int piInt;
  int *piSocket = &piInt;
  int LXInt;
  int *LXSocket = &LXInt;

  cv::VideoCapture cap(capDev);
  cv::Mat frame;
  // This Pi's IP
  std::string IPaddress = findIP(0, true);
  // The IP of connect to the eth0 interface
  std::string OtherIP = findOtherIP(true);
  if (OtherIP.substr(0, 1) == "a") { // This is the start of our error message
    std::cout << "Known IP address 169.254.186.10 being used" << std::endl;
    OtherIP = "169.254.186.10";
  }
  // string processing
  char *cstr = new char[OtherIP.length() + 1];
  strcpy(cstr, OtherIP.c_str());
  // Open the socket and return the file descriptor
  int socketOpen = getConnection(cstr, 5010);
  delete (cstr); // useless string now

  while(true){
    cv::Mat img;
    cap >> img;
    sendImage(socketOpen, img);
  }
  close(socketOpen);

  return 0;
}
