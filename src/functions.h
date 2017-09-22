/**
*
* These are a list of auxiliary functions for the communications
* findIP: finds the IP address on a specific interface. (0 for wlan0, 1 for eth0)
* findOtherIP: finds the IP address on the other Pi, will filter out "local" wifi (e.g. starts with "192.")
*
*
*/

#include <iostream>
#include <sys/socket.h> 
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h> 
#include <string.h>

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
  FILE *lsofFile_p = popen("arp -a -i eth0", "r");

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
