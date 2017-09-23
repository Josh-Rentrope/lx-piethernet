/**
*
* These are a list of auxiliary functions for the communications
* findIP: finds the IP address on a specific interface. (0 for wlan0, 1 for eth0)
* findOtherIP: finds the IP address on the other Pi, will filter out "local" wifi (e.g. starts with "192.")
* sendImage: sends the image over a file descriptor
*
*/

#include "opencv2/opencv.hpp"
#include <opencv2/objdetect/objdetect.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include <iostream>
#include <sys/socket.h> 
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h> 
#include <string.h>

//Declarations
void transmit(int* socketD, cv::Mat frame);
void transmit(int* socketD, std::string frame);



///Finding this IP for whatever reason, specify the interface
std::string findIP(int mode = 0, bool verbose = false){
  FILE *lsofFile_p ;
  if(mode == 1){
   lsofFile_p = popen("ifconfig wlan0", "r");
  }else{
   lsofFile_p = popen("ifconfig eth0", "r");
  }
  if (!lsofFile_p)
  {
    return "Invalid IP";
  }

  char buffer[10240];
  char *line_p = fgets(buffer, sizeof(buffer), lsofFile_p);
//std::cout << line_p;
  line_p = fgets(buffer, sizeof(buffer), lsofFile_p);
//std::cout << line_p;
  std::string ipString(line_p, line_p + 1024);
  int start = ipString.find(":")+1;
  if(verbose)
	  std::cout << "Local IP address: " <<ipString.substr(start,15) <<std::endl;
  pclose(lsofFile_p);
  return (ipString.substr(start,15));
}

///Finding the other IP with arp
std::string findOtherIP(bool verbose = false){
  FILE *lsofFile_p;
  //We need some way to ping 
  //FILE *lsofFile_p = popen( "nmap -T5 -sP 192.168.0-255.0-255/24","r" );
  //pclose( lsofFile_p);
  lsofFile_p = popen("arp -a -i eth0", "r");

  if (!lsofFile_p)
  {
    return "Arp Not Working";
  }
  std::string ipString;
  char buffer[10240];
  int start, end,length;
  char *line_p = fgets(buffer, sizeof(buffer), lsofFile_p);
  ipString.assign(line_p);
  start = ipString.find("(")+1;
  end = ipString.find(")");
  length = end-start;
  if(verbose)
          std::cout << "Paired IP address: " <<ipString.substr(start,length) <<std::endl;

  pclose(lsofFile_p);
  return (ipString.substr(start,length));

}

int getConnection(char *serverIP, int serverPort)
{
	 int         sokt;
    //char*       serverIP;
    //int         serverPort;

    struct  sockaddr_in serverAddr;
    socklen_t           addrLen = sizeof(struct sockaddr_in);
    if ((sokt = socket(PF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "socket() failed" << std::endl;
    }
    serverAddr.sin_family = PF_INET;
    serverAddr.sin_addr.s_addr = inet_addr(serverIP);
    serverAddr.sin_port = htons(serverPort);

    if (connect(sokt, (sockaddr*)&serverAddr, addrLen) < 0) {
        std::cerr << "connect() failed!" << std::endl;
    }
//    close(sokt);
    return sokt;
}

void sendImage(int openSocket, cv::Mat frame){
//    cv::Mat frameGray;
//    cvtColor(frame, frameGray, CV_BGR2GRAY);

    int frameSize = frame.total() * frame.elemSize();
    int bytes = send(openSocket,frame.data,frameSize,0);
    std::cout << bytes <<"," << frameSize << std::endl;

    return;
}

void transmitter(int* socketD, cv::Mat frame){
    int frameSize = frame.total() * frame.elemSize();

    if(*socketD>=0){
      send(*socketD,frame.data,frameSize,0);
    }
}

void transmitter(int* socketD, std::string frame){
   if(*socketD>=0){
     send(*socketD,frame.c_str(),frame.length(),0);
   }
}

int setupListener(int portNumber, int* socketD){
            int         localSocket,
                        remoteSocket,
                        port = portNumber;                               

    struct  sockaddr_in localAddr,
                        remoteAddr;
    int addrLen = sizeof(struct sockaddr_in);

       
    //if (argc == 2) port = atoi(argv[1]);
    ///Socket Definitions
    localSocket = socket(AF_INET , SOCK_STREAM , 0);
    int option = 1;
    setsockopt(localSocket, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    if (localSocket == -1){
         perror("socket() call failed!!");
    }    

    localAddr.sin_family = AF_INET;
    localAddr.sin_addr.s_addr = INADDR_ANY;
    localAddr.sin_port = htons( port );

    if( bind(localSocket,(struct sockaddr *)&localAddr , sizeof(localAddr)) < 0) {
         perror("Can't bind() socket");
    }
    
    ///Listening
    listen(localSocket , 3);
    
    std::cout <<  "Waiting for connections...\n"
              <<  "Server Port:" << port << std::endl;
    *socketD = accept(localSocket, (struct sockaddr *)&remoteAddr, (socklen_t*)&addrLen);  
    if (*socketD < 0) {
       perror("accept failed!");
       exit(1);
    } 
    std::cout << "Connection accepted" << std::endl;
    return localSocket;
}


