/* Common file for server & client */

#include "server.h"
int local_to_netascii(char *in, int in_len, char *out)
{
    int i = 0, j = 0;

    while (i < in_len)
    {
        if (in[i] == '\n')
        {
            out[j++] = '\r';
            out[j++] = '\n';
        }
        else
        {
            out[j++] = in[i];
        }
        i++;
    }
    return j;
}

int netascii_to_local(char *in, int in_len, char *out)
{
    int i = 0, j = 0;

    while (i < in_len)
    {
        if (in[i] == '\r' && i + 1 < in_len && in[i + 1] == '\n')
        {
            out[j++] = '\n';
            i += 2;
        }
        else
        {
            out[j++] = in[i++];
        }
    }
    return j;
}
void receive_file(int sockfd, struct sockaddr_in cinfo, socklen_t client_len, tftp_packet *packet)
{
    int mode = packet->body.request.mode;
    int chunk = (mode == 2) ? 1 : 512;
    int fd;
    int expected_pack = 1;

    fd = open(packet->body.request.filename, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0)
    {
        perror("open");
        return;
    }

    char temp[1024];
    while (1)
    {
        recvfrom(sockfd, packet->body.data_packet.data, chunk, 0, (struct sockaddr *)&cinfo, &client_len);
        recvfrom(sockfd, &packet->body.data_packet.pack_no, sizeof(uint16_t), 0, (struct sockaddr *)&cinfo, &client_len);
        recvfrom(sockfd, &packet->body.data_packet.bytes, sizeof(int), 0, (struct sockaddr *)&cinfo, &client_len);

        printf("Received pack_no=%d bytes=%d\n", packet->body.data_packet.pack_no, packet->body.data_packet.bytes);
        if (packet->body.data_packet.bytes == 0)
        {
            printf("EOF received\n");
            sendto(sockfd, "DATAACK", 7, 0, (struct sockaddr*)&cinfo, client_len);  // ACK final packet
            break;  // Stop receiving
        }
        if(packet->body.data_packet.pack_no == expected_pack)
        {
            // Write to file
            if(mode == 3)
            {
                int len = netascii_to_local(packet->body.data_packet.data, packet->body.data_packet.bytes, temp);
                write(fd, temp, len);
            }
            else
            {
                write(fd, packet->body.data_packet.data, packet->body.data_packet.bytes);
            }
            sendto(sockfd, "DATAACK", 7, 0, (struct sockaddr*)&cinfo, client_len);
            expected_pack++;
        }
        else
        {
            sendto(sockfd, "NODATA", 6, 0, (struct sockaddr*)&cinfo, client_len);
            packet->body.data_packet.pack_no =  expected_pack;
            sendto(sockfd, &packet->body.data_packet.pack_no, sizeof(uint16_t), 0, (struct sockaddr *)&cinfo, client_len);
           
        }
    }

    printf("%s File received from client successfully\n", packet->body.request.filename);
    close(fd);
}

void send_file(int sockfd, struct sockaddr_in cinfo, socklen_t client_len, char *filename, int mode)
{
    tftp_packet packet;


    int chunk = (mode == 2) ? 1 : 512;
    int fd = open(filename, O_RDONLY);


    char temp[1024];

    if (fd < 0)
    {
        perror("open");
        return;
    }

    packet.body.data_packet.pack_no = 1;

    while ((packet.body.data_packet.bytes = read(fd, packet.body.data_packet.data, chunk)) > 0)
    {
        int sent = 0;
        char ack[8];

        /* MODE LOGIC ONLY HERE */
        if (mode == 3)
        {
            int len = local_to_netascii(
                    packet.body.data_packet.data,
                    packet.body.data_packet.bytes,
                    temp);
            memcpy(packet.body.data_packet.data, temp, len);
            packet.body.data_packet.bytes = len;
        }

        while (!sent)
        {
            sendto(sockfd, packet.body.data_packet.data, packet.body.data_packet.bytes, 0, (struct sockaddr *)&cinfo, client_len);
            sendto(sockfd, &packet.body.data_packet.pack_no, sizeof(uint16_t), 0, (struct sockaddr *)&cinfo, client_len);
            sendto(sockfd, &packet.body.data_packet.bytes, sizeof(int), 0, (struct sockaddr *)&cinfo, client_len);

            recvfrom(sockfd, ack, sizeof(ack), 0, (struct sockaddr *)&cinfo, &client_len);

            if (strcmp(ack, "DATAACK") == 0)
            {
                sent = 1;
                packet.body.data_packet.pack_no++;
            }
            else
            {
                recvfrom(sockfd, &packet.body.ack_packet.pack_no, sizeof(uint16_t), 0, (struct sockaddr*)&cinfo, &client_len);
            }
        }
    }

    packet.body.data_packet.bytes = 0;

    sendto(sockfd, packet.body.data_packet.data, 0, 0, (struct sockaddr *)&cinfo, client_len);
    sendto(sockfd, &packet.body.data_packet.pack_no, sizeof(uint16_t), 0, (struct sockaddr *)&cinfo, client_len);
    sendto(sockfd, &packet.body.data_packet.bytes, sizeof(int), 0, (struct sockaddr *)&cinfo, client_len);

    printf("%s File sent to client successfully\n", filename);
    close(fd);
}
