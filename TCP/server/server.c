#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


void handle_client(int sockfd, struct sockaddr_in cinfo, socklen_t client_len, tftp_packet *packet);

char filename[256];

int main() 
{
    struct sockaddr_in servinfo, cinfo;
    socklen_t client_len = sizeof(cinfo);
    tftp_packet packet;
    
    memset(&servinfo, 0, sizeof(servinfo));
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    servinfo.sin_family = AF_INET;
    servinfo.sin_addr.s_addr = INADDR_ANY;
    servinfo.sin_port = htons(PORT);
    bind(sockfd, (struct sockaddr *)&servinfo, sizeof(servinfo));
    printf("TFTP Server listening on port %d...\n", PORT);
    while (1)
    {
         memset(&packet, 0, sizeof(packet));
        // Receive operation and file name
        int n = recvfrom(sockfd, filename, sizeof(filename)-1, 0, (struct sockaddr *)&cinfo, &client_len);
        if(n < 0)
        {
            perror("recvfrom");
            return 1;
        }
        filename[n] = '\0'; 
        strncpy(packet.body.request.filename, filename, sizeof(packet.body.request.filename));
         packet.body.request.filename[sizeof(packet.body.request.filename)-1] = '\0';

        recvfrom(sockfd,  &packet.opcode, sizeof(packet.opcode), 0, (struct sockaddr *)&cinfo, &client_len);
         recvfrom(sockfd, &packet.body.request.mode, sizeof(int), 0, (struct sockaddr*)&cinfo, &client_len);
        sendto(sockfd, "FILE", 4, 0, (struct sockaddr*)&cinfo, client_len);
        printf("\nRequest received: operation = %d     filename = %s       mode = %d\n", packet.opcode, packet.body.request.filename, packet.body.request.mode);

        handle_client(sockfd, cinfo, client_len, &packet);
        printf("\nTFTP Server listening on port %d...\n", PORT);

    }

    close(sockfd);
    return 0;
}


void handle_client(int sockfd, struct sockaddr_in cinfo, socklen_t client_len, tftp_packet *packet)
{
    if (packet->opcode == WRQ)
    {
        receive_file(sockfd, cinfo, client_len, packet);
    }
    else if (packet->opcode == RRQ)
    {
        send_file(sockfd, cinfo, client_len, packet->body.request.filename, packet->body.request.mode);
    }
}
