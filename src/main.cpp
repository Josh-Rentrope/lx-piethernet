#include <opencv2/objdetect/objdetect.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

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
int main( int argc, const char** argv ) {
  cv::Mat frame;

  std::string IPaddress = findIP(0, true);
  std::string OtherIP = findOtherIP(true);


  int                 localSocket,
                        remoteSocket,
                        port = 5010;

  struct  sockaddr_in localAddr,
                      remoteAddr;
  pthread_t thread_id;
  int addrLen = sizeof(struct sockaddr_in);

  localSocket = socket(AF_INET , SOCK_STREAM , 0);
  if (localSocket == -1){
       perror("socket() call failed!!");
   }    

  localAddr.sin_family = AF_INET;
  localAddr.sin_addr.s_addr = INADDR_ANY;
  localAddr.sin_port = htons( port );

  if( bind(localSocket,(struct sockaddr *)&localAddr , sizeof(localAddr)) < 0) {
       perror("Can't bind() socket");
       exit(1);
  }
  



  return 0;
}
