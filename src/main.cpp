#include <opencv2/objdetect/objdetect.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include "opencv2/opencv.hpp"

#include <iostream>
#include <queue>
#include <stdio.h>
#include <math.h>
#include <sys/socket.h> 
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h> 
#include <string.h>

#include "functions.h"

/**
 * @function main
 */


int capDev = 0;

int main( int argc, const char** argv ) {
  cv::Mat frame;
  //This Pi's IP
  std::string IPaddress = findIP(0, true);
  //The IP of connect to the eth0 interface
  std::string OtherIP = findOtherIP(true);
  if(OtherIP.substr(0,1) == "a"){//This is the start of our error message
   std::cout << "Known IP address 169.254.186.10 being used" << std::endl;
   OtherIP = "169.254.186.10";
  }
  //string processing
  char *cstr = new char[OtherIP.length() + 1];
  strcpy(cstr, OtherIP.c_str());
  //Open the socket and return the file descriptor
  int socketOpen = getConnection(cstr, 5010);
  delete(cstr); //useless string now
  //test
  //send(socketOpen, "Hello\n", 6, 0);
  cv::VideoCapture cap(capDev);
  cv::Mat img;
  cap >> img;
  std::cout << cap.isOpened() << std::endl;
  sendImage(socketOpen,img);
  close(socketOpen);
  return 0;
}
