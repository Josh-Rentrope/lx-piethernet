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
#include <thread>   

#include "functions.h"

/**
 * @function main
 * This function will broker to the other functions defined in functions.h as needed
 * Two main modes for this code: Sender and Transmitter
 * Sender just connects to the other pi and sends the cam data
 * The transmitter will wait to read data on an incoming port before sending data to a seperately connected host
 * If there is no host connected to the transmitter, the transmitter will just destroy the buffer
 */


int capDev = 0;
int main( int argc, const char** argv ) {
  int mode = 0;
  int piInt;
  int * piSocket = &piInt;
  int LXInt;
  int * LXSocket = &LXInt;

  if (argc>1){
    if (!strcmp(argv[1], "-t")){
     mode = 1;
     std::cout << "Starting in transmitter mode\nListening on port 5010 for Pi and 5011 for host" << std::endl;
    }
    if (!strcmp(argv[1], "-h")){
     mode = 2;
     std::cout << "Starting in host mode\nSending Request to 5011 on potential transmitters" << std::endl;
    }
  }else{
    std::cout << "Starting in sender mode (use argument -t/-h to start in transmitter/host mode)\nSending to port 5010\n";
  }


  cv::Mat frame;
  if(mode == 0){ //Sender Mode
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
   cv::VideoCapture cap(capDev);
   cv::Mat img;
   cap >> img;
   std::cout << cap.isOpened() << std::endl;
   sendImage(socketOpen,img);
   close(socketOpen);
  }
  else if(mode == 1){
   //std::cout << "Hello";
   *piSocket = -1;
   int lcSocket = setupListener(5010,piSocket);
   *LXSocket = -1;
   std::thread second (setupListener, 5011, LXSocket);

   while(1){
      cv::Mat img;
      img = cv::Mat::zeros(480 , 640, CV_8UC3);    
      int imgSize = img.total() * img.elemSize();
      uchar *iptr = img.data;
      int bytes = 0;
      if ((bytes = recv(*piSocket, iptr , imgSize , MSG_WAITALL)) == -1) {
           std::cerr << "recv failed, received bytes = " << bytes << std::endl;
	   usleep(1000000);
       }
       //cv::imshow("CV Video Client", img); 
      if(*LXSocket <0 && bytes > 0){
       std::cout << bytes <<" " << *LXSocket <<"image received but not sent" << std::endl;
      }else if(bytes > 0){
		  sendImage(*LXSocket,img);
	  }
      if(bytes <= 0 ){
         close(*piSocket);
         close(lcSocket);
         *piSocket = -1;
         lcSocket = setupListener(5010,piSocket);
      }
    }
  }else if(mode == 2){
   ///Right now it's Hard Coded, but it will discover it from the site or other methods
   std::string IPAddress = "192.168.1.130";
   char *cstr = new char[IPAddress.length() + 1];
   strcpy(cstr, IPAddress.c_str());
   //Open the socket and return the file descriptor, 5011 for the Transmitter
   int socketOpen = getConnection(cstr, 5011);
   delete(cstr); //useless string now
   while(1){
      cv::Mat img;
      img = cv::Mat::zeros(480 , 640, CV_8UC3);    
      int imgSize = img.total() * img.elemSize();
      uchar *iptr = img.data;
      int bytes = 0;
      if ((bytes = recv(socketOpen, iptr , imgSize , MSG_WAITALL)) == -1) {
           std::cerr << "recv failed, received bytes = " << bytes << std::endl;
	   usleep(1000000);
       }
       //cv::imshow("CV Video Client", img); 
      if(socketOpen >=0 && bytes > 0){
       std::cout << bytes <<" " <<"image received" << std::endl;
		  cv::imshow("This is It",img);
		cv::waitKey(1);
      }
      if(bytes <= 0 ){
         
      }
    }
   
  }
  return 0;
}
