#include"client.h"
#include <stdlib.h>
#include<string.h>
#include<fcntl.h>
#include <unistd.h>
#include<arpa/inet.h>



int local_to_netascii(char *in, int in_len, char *out)
{
    int i = 0;
    int j = 0;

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
    int i = 0;
    int j = 0;

    while (i < in_len)
    {
        if (in[i] == '\r' && i + 1 < in_len && in[i + 1] == '\n')
        {
            out[j++] = '\n';
            i += 2;
        }
        else
        {
            out[j++] = in[i];
            i++;
        }
    }
    return j;
}

void send_file(tftp_client*client,char*file_name,int mode)
{
    int file_size=(mode==2)?1:512;
    int fd=open(file_name,O_RDONLY);

    if(fd==-1)
    {
        perror("Error:\n");
        exit(1);
    }
    packet pak;
    pak.body.data.pack_no=1;
    char tem[1024];
    while((pak.body.data.byte=read(fd,pak.body.data.data,file_size))>0)
    {
         if(mode==3)
         {

             int len = local_to_netascii(
                    pak.body.data.data,
                    pak.body.data.byte,
                    tem);
            memcpy(pak.body.data.data, tem, len);
            pak.body.data.byte = len;

         }

         int sent=1;
         char ack_buff[8];
         
         while(sent)
         {
            sendto(client->sfd,pak.body.data.data,pak.body.data.byte,0,(struct sockaddr*)&client->server,sizeof(client->server));
            sendto(client->sfd,&pak.body.data.pack_no,sizeof(int),0,(struct sockaddr*)&client->server,sizeof(client->server));
            sendto(client->sfd,&pak.body.data.byte,sizeof(int),0,(struct sockaddr*)&client->server,sizeof(client->server));

            recvfrom(client->sfd,ack_buff,sizeof(ack_buff),0,(struct sockaddr*)&client->server,&client->len);

            if(strcmp(ack_buff,"DATAACK")==0)
            {
                sent=0;
                pak.body.data.pack_no++;
            }
            else
            {
                recvfrom(client->sfd,&pak.body.data.pack_no,sizeof(int),0,(struct sockaddr*)&client->server,&client->len);
            }

         }

    }

    pak.body.data.byte=0;


    sendto(client->sfd,pak.body.data.data,pak.body.data.byte,0,(struct sockaddr*)&client->server,sizeof(client->server));
    sendto(client->sfd,&pak.body.data.pack_no,sizeof(int),0,(struct sockaddr*)&client->server,sizeof(client->server));
    sendto(client->sfd,&pak.body.data.byte,sizeof(int),0,(struct sockaddr*)&client->server,sizeof(client->server));

    printf("file sent to server sucessfully\n");
    close(fd);
}

void receive_file(tftp_client*client,char*file_name,int mode)
{

    int file_size=(mode==2)?1:512;

    int fd=open(file_name,O_WRONLY|O_CREAT|O_TRUNC,0666);

    if(fd==-1)
    {
        perror("fd");
        exit(1);
    }

    packet pak;
    int ex_pak=1;

    char temp[1024];
    while(1)
    {
        recvfrom(client->sfd,pak.body.data.data,file_size,0,(struct sockaddr*)&client->server,&client->len);
         recvfrom(client->sfd,&pak.body.data.pack_no,sizeof(int),0,(struct sockaddr*)&client->server,&client->len);
          recvfrom(client->sfd,&pak.body.data.byte,sizeof(int),0,(struct sockaddr*)&client->server,&client->len);
           printf("Received packno=%d bytes=%d\n",pak.body.data.pack_no,pak.body.data.byte);

           if(pak.body.data.byte==0)
           {
              printf("EOF recieved\n");
              sendto(client->sfd,"DATAACK",7,0,(struct sockaddr*)&client->server,sizeof(client->server));
              break;
           }

           if(pak.body.data.pack_no==ex_pak)
           {
                 if(mode==3)
                 {
                    int len = netascii_to_local(pak.body.data.data, pak.body.data.byte, temp);
                    write(fd, temp, len);
                    
                 }
                 else
                 {
                    write(fd,pak.body.data.data,pak.body.data.byte);
                 }

                 sendto(client->sfd,"DATAACK",7,0,(struct sockaddr*)&client->server,sizeof(client->server));
                 ex_pak++;
           }
           else
           {
                sendto(client->sfd,"NODATA",6,0,(struct sockaddr*)&client->server,sizeof(client->server));
                pak.body.data.pack_no=ex_pak;
                sendto(client->sfd,&pak.body.data.pack_no,sizeof(int),0,(struct sockaddr*)&client->server,sizeof(client->server));
                
           }
    }

    printf("%s file recieved successfully from server\n",file_name);
    close(fd);
}