#include "tftp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function  prototype  for handeling the client //
void handle_client(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet);
// declaring the global vaariables //
int mode = 1;
int pack_num = 1;

// main function //
int main() 
{
	int sockfd;
	// declaring variables for client and server //
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_len = sizeof(client_addr);
	// clearing the data of both the variables //
	memset(&server_addr, 0, sizeof(server_addr));
	memset(&client_addr, 0, sizeof(client_addr));
	// declaring variables for packet //
	tftp_packet packet;
	memset(&packet,0,sizeof(packet));
	// creating the socket //
	sockfd = socket(AF_INET,SOCK_DGRAM,0);
	// Intilizing the variables //
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(PORT);
	server_addr.sin_addr.s_addr = INADDR_ANY;
	// Binding teh socket //
	bind(sockfd,(struct sockaddr *)&server_addr,sizeof(server_addr));
	printf(MAGENTA"TFTP Server listening on port %d...\n"RESET, PORT);

	// Main loop to handle incoming requests
	while (1) {
		// Reciving the request from the client //
		int n = recvfrom(sockfd,&packet,sizeof(packet),0,(struct sockaddr *)&client_addr,&client_len);
		if (n < 0) {
			perror("Receive failed or timeout occurred");
			continue;
		}
		// Calling the handle client function //
		handle_client(sockfd, client_addr, client_len, &packet);
		printf(MAGENTA"TFTP Server listening on port %d...\n"RESET, PORT);
	}

	// closing socket fd //
	close(sockfd);
	return 0;
}

// definition for handle client //
void handle_client(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet) 
{
	// updating the values of mode and pack_number //
	mode = packet->body.request.mode;
	pack_num = 1;
	// Extract the TFTP operation (read or write) from the received packet
	// printf("RECIVED FILE NAME IS :%s\n",packet->body.request.filename);
	
	// is the request is write request // 
	if(packet->opcode == WRQ)
	{
		// checking the file is present or not // 
		int fd = open(packet->body.request.filename,O_CREAT | O_WRONLY | O_EXCL, 0644);
		if(fd == -1)
		{
			// if file present clearing the data //
			fd = open(packet->body.request.filename,O_WRONLY | O_TRUNC);
		}
		// closeing the file //
		close(fd);
		// calling the receive file function //
		receive_file(sockfd,client_addr,client_len,packet->body.request.filename);
		return;
	}
	else if(packet->opcode == RRQ)
	{
		// creating the file with O_EXCL
		int fd = open(packet->body.request.filename,O_CREAT | O_RDONLY | O_EXCL, 0644);
		// opening failed .. so file is present //
		if(fd == -1)
		{
			close(fd);
			// calling Send_file function //
			send_file(sockfd,client_addr,client_len,packet->body.request.filename);
			return;
		}
		// If the file created the file is not present // 
		else
		{
			memset(packet,0,sizeof(*packet));
			packet->opcode = ERROR;
			// copy the error message 
			strcpy(packet->body.error_packet.error_msg,"FILE DOES NOT EXIST");
			//Sending the error message to client. //
			sendto(sockfd,packet,sizeof(*packet),0,(struct sockaddr *)&client_addr,sizeof(client_addr));
		}

	}

}




