#include <sys/types.h>
 #include <sys/socket.h>
 #include <stdio.h>
 #include <string.h>
 #include <netinet/in.h>
 #include <netdb.h>
 #include <errno.h>
 int main()
 {
    int s=socket(PF_INET,SOCK_STREAM,0); //create the server's socket
 if(s<0)
 {
    perror("Error creating the socket\n");
    return -1;
 }
 else printf("Socket created\n");
    
    struct sockaddr_in addr; // sets the destination address and port information
    memset(&addr,0,sizeof(addr));
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=INADDR_ANY; 
    addr.sin_port=htons(22013); // the port that the server will listen on  
    int b=bind(s,(struct sockaddr *)&addr,sizeof addr); 
    // assigns the ip and port number to the socket using bind()    
if(b==-1)
 {
    printf("binding error\n");
    return -1;
 }
 else printf("bind successful\n");
 while (1)  // in an infinite loop, listen for incoming connections
 {
 int backlog=5; // maximum number of pending connections
 int l=listen(s,backlog);
 if(l==-1)
 {
    perror("listening error\n");
    return -1;
 }
 else printf("listening for incoming connections\n");
 struct sockaddr_storage addr_primita;
 socklen_t size_addr_primita;
 int newsocket=accept(s,(struct sockaddr *)&addr_primita,&size_addr_primita);
 //creates a new socket for communication with the new client
 if(newsocket==-1)
 {
    perror("Connection error\n");
    return -1;
 }
 else
 {printf("Connection accepted  successfully\n");
 char buf[10]; // buffer to store the incoming message from the IPv4 client
 char msg[]="comanda neimplementata";
 int len=strlen(msg);
 int r;
 do
 {
    r=recv(newsocket,buf,sizeof(buf),0); // receive a command
    if(r==0)
    {
        printf("connection closed\n");
        close(newsocket);
        // ends the connection with the client
    }
    else if(r==-1)
    {
        perror("Error receiving the command\n");
        break;
    }
    else
    {
        // if it is a valid command verify if it is the required command
        if(buf[0]=='1' && buf[1]=='1' && buf[2]=='#')
        {
            client(newsocket); 
            // if it is the right command, call the client
            // function that will send the http request
            
        }
        else
        {
            send(newsocket,msg,len,0);
            //otherwise send the unimplemented command message 
        }
    }
 }while(r>0);
 }
 }   
    return -1;
    }
	
 void client(int newsocket)
 {
 int sock=socket(PF_INET6,SOCK_STREAM,0);
 // creates a socket for the IPv6 client
 if(sock<0)
 {
    perror("\nError creating socket\n");
    return;
 }
 else printf("\nSocket created\n");
 char *adresa="2a00:1450:4001:80e::2005"; 
//the address of the assigned site (HTTP IPv6 server)
 //char *adresa="::1";
 struct sockaddr_in6 date;
 date.sin6_family=AF_INET6;
 inet_pton(AF_INET6,adresa,&date.sin6_addr);
 date.sin6_port=htons(80); // http port
 int c=connect(sock,&date,sizeof date);
 //connects the socket to the HTTP IPv6 server
 if(c<0)
{
    perror("Connection error\n");
    return;
 }
 else printf("Connection established\n");
 char *request="GET / HTTP/1.0\r\n\r\n"; // http request
 // with the response containing the header and body of the html page
 int length=strlen(request);
 int s=send(sock,request,length,0); // sends the http request
 if(s==-1)
 {
    perror("Error sending the HTTP request\n");
 }
 else printf("HTTP request sent\n");
 char buf[10000]; // buffer to store the response
 int r;
 FILE *fisier; // FILE type file, that will store the response from the HTTP
 // IPv6 server
 fisier=fopen("output.html","w");
 do{
        r=recv(sock,buf,sizeof(buf),0);
        // receives from the HTTP server the response to the HTTP
        // request
    if(r>0)
    {
        send(newsocket,buf,r,0);
        // sends to the IPv4 client the contents
        fprintf(fisier,buf);
    }
    else if(r==0)
    {
        printf("\nConnection closed\n");
        fclose(fisier);
    }
    else if(r==-1)
    {
        perror("\nError receiving the html page\n");
        fclose(fisier);
    }
 }while(r>0);
 close(sock);
 }