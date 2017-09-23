Making a Ethernet Communicator
This will be deleted later

# What is? #
This is basically a repo that searches for IP address on an ethernet device and can transmit it to a connected host.
There are three main parts: Sender, Transmitter, and Host; All three are compiled on the same executable and the transmitter and host modes are activated through sending -t or -h as the first argument

## General Overview ##
There are many reuseable functions located in functions.h, but main.cpp does have minimal additions in the current implementation
* findIP: returns the current IP address of the device
  *   By default it returns the address given to the ethernet interface, but it can also return the wireless interface by passing 1

* findOtherIP: returns the possible IP based on the results from the arp command.
  *   It gathers information based on the arp from the eth0 interface
  *   If there aren't any results, the error is handled with a static IP
  *   Once we set up static IP, we can just iterate through the possible connections as a list

* getConnection: returns a file descriptor to write and read bits from based on the other's IP address
  *   Standard connection code

* sendImage: sends an image over a file descriptor
  *   This is a basic module that just sends a Mat over a specified socket.

* setupListener: takes a portNumber and socketDescription to open a listener
  *   Listener will start the interface for the incoming port
  *   The localSocket returned is actually useless you want to close the incoming connection

## Optimization ##
One thing to note is to add a packet drop function for when the host is connect; this way the TCP doesn't fill the queue.
