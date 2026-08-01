/* Common file for server & client*/

#ifndef TFTP_H
#define TFTP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>     // for write(), close()
#include <fcntl.h>      // for open(), O_WRONLY, O_CREAT, O_TRUNC
#include <arpa/inet.h>  // for sockaddr_in, inet_addr
#include <sys/socket.h>
#include <stdint.h> 

#define PORT 6969
#define BUFFER_SIZE 516  // TFTP data packet size (512 bytes data + 4 bytes header)
#define TIMEOUT_SEC 5    // Timeout in seconds

// TFTP OpCodes
typedef enum {
    RRQ = 1,  // Read Request
    WRQ = 2,  // Write Request
    DATA = 3, // Data Packet
    ACK = 4,  // Acknowledgment
    ERROR = 5 // Error Packet
} tftp_opcode;

// TFTP Packet Structure
typedef struct {
    uint16_t opcode; // Operation code (RRQ/WRQ/DATA/ACK/ERROR)
    union {
        struct {
            char filename[256];
            int mode;  // Typically "octet"
        } request;  // RRQ and WRQ
        struct {
            uint16_t pack_no;  //packet no
            char data[512];
            int bytes;
        } data_packet; // DATA
        struct {
            uint16_t pack_no;
            int bytes;
        } ack_packet; // ACK
        struct {
            uint16_t error_code;
            char error_msg[512];
        } error_packet; // ERROR
    } body;
} tftp_packet;

void receive_file(int sockfd, struct sockaddr_in cinfo, socklen_t client_len, tftp_packet *packet);
void send_file(int sockfd, struct sockaddr_in cinfo, socklen_t client_len, char *filename, int mode);

#endif // TFTP_H
