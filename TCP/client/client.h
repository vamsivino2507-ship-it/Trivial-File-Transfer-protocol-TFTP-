#include<stdio.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>


typedef struct
{
    int sfd;
    struct sockaddr_in server;
    socklen_t len;
    char server_ip[INET_ADDRSTRLEN];
}tftp_client;

typedef enum
{
   RRQ=1,
   WRQ=2,
   DATA=3,
   ACK=4,
   ERROR=5

}opcode;

typedef struct 
{
    int opcode;
    union 
    {
        struct 
        {
            char filename[256];
            int mode;
            
        }request;
        struct 
        {
            int pack_no;
            char data[512];
            int byte;
            
        }data;
        struct 
        {
            int pack_no;
            int byte;
        }ack;
        struct 
        {
            int error_no;
            char error_msg[512];
        }error;
        
        
        
        
    }body;
    
    
}packet;

void connect_server(tftp_client*client,int port,char*ip);
void put_file(tftp_client*client,char*file_name,int mode);
void get_file(tftp_client*client,char*file_name,int mode);

void send_request(tftp_client*client,opcode opcode,char*file_name,int mode);
void receive_request(tftp_client*client,opcode opcode,char*file_name,int mode);
void send_file(tftp_client*client,char*file_name,int mode);
void receive_file(tftp_client*client,char*file_name,int mode);
int netascii_to_local(char *in, int in_len, char *out);