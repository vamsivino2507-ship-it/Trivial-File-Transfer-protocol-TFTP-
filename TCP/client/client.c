#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include"client.h"
#include<stdlib.h>
#include<string.h>


int mode=1;

int main()
{
  
    int choice;
    printf("1.connect\n");
    printf("2.put\n");
    printf("3.Get\n");
    printf("4.Mode\n");
    printf("5.exit\n");
    scanf("%d",&choice);


    tftp_client client;
    switch (choice)
    {
    case 1:
    {
        int port;
        char ip[INET_ADDRSTRLEN];
        printf("Enter the ip and port number\n");
        scanf("%d %s",&port,ip);
        connect_server(&client,port,ip);
        printf("successfully connected to server\n");
        break;
    }

    case 2:
    {

         char file_name[256];
         printf("Enter the file name:\n");
         scanf("%s",file_name);

         put_file(&client,file_name,mode);
         printf("successfully send file to server\n");

        break;
    }

    case 3:
    {
         char file_name[256];
         printf("Enter the file name to get from server\n");
        scanf("%s",file_name);
        get_file(&client,file_name,mode);
        printf("successfully recieved the file from server\n");
    
        
        break;
    }
    
    case 4:
    {

        printf("Select mode\n");
        printf("1.Default\n");
        printf("2.Octet\n");
        printf("3.NetASCII\n");
        scanf("%d",&mode);

        if(mode<1||mode>3)
        {
            printf("Invalid mode\n");
            mode=1;
        }

        break;
    }
    
    case 5:
    {
         exit(0);
    }

    
    default:
    printf("invalid choice\n");
    return 1;
        break;
    }

}

void connect_server(tftp_client*client,int port,char*ip)
{


    if(port<=0||port>65535)
    {
        printf("invalid port\n");
        return;
    }

    char ip_copy[INET_ADDRSTRLEN];

    strncpy(ip_copy,ip,INET_ADDRSTRLEN);
    ip_copy[INET_ADDRSTRLEN-1]='\0';

    char*token=strtok(ip_copy,".");
    int count=0;
    while(token!=NULL)
    {
        int num=atoi(token);
        if(num<0||num>255)
        {
            return;
        }
        count++;

        token=strtok(NULL,".");

    }

    if(count!=4)
    {
        printf("Invalid ip\n");
        return;

    }
 
   client->sfd=socket(AF_INET,SOCK_DGRAM,0);
    
   client->server.sin_family=AF_INET;
   client->server.sin_port=htons(port);
   client->server.sin_addr.s_addr=inet_addr(ip);

     client->len=sizeof(client->server);



   
}

void put_file(tftp_client*client,char*file_name,int mode)
{
     int fd=open(file_name,O_RDONLY);

     if(fd==-1)
     {
        perror("Error:");
        return;
     }

     send_request(client,WRQ,file_name,mode);
     receive_request(client,WRQ,file_name,mode);
     send_file(client,file_name,mode);
}

void get_file(tftp_client*client,char*file_name,int mode)
{
    send_request(client,RRQ,file_name,mode);
    receive_request(client,RRQ,file_name,mode);
    receive_file(client,file_name,mode);
}



void send_request(tftp_client*client,opcode opcode,char*file_name,int mode)
{
   sendto(client->sfd,file_name,strlen(file_name),0,(struct sockaddr*)&client->server,sizeof(client->server));
   sendto(client->sfd,&opcode,sizeof(opcode),0,(struct sockaddr*)&client->server,sizeof(client->server));
   sendto(client->sfd,&mode,sizeof(mode),0,(struct sockaddr*)&client->server,sizeof(client->server));
   

}



void receive_request(tftp_client*client,opcode opcode,char*file_name,int mode)
{
    char ack[5];
    recvfrom(client->sfd,&ack,sizeof(ack),0,(struct sockaddr*)&client->server,&client->len);
     ack[4]='\0';
     if(strcmp(ack,"FILE")!=0)
     {
        printf("failed to recieve the file");
        exit(1);
     }
}