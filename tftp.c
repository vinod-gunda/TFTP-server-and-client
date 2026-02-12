/* Common file for server & client */

#include "tftp.h"
extern int mode;
extern int pack_num;

// Definition for sending file       
void send_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, char *filename) 
{
	tftp_packet pck;

	// Clearing the values //
	memset(&pck,0,sizeof(pck));
	pck.opcode = ACK;
	pck.body.ack_packet.block_number = READ;
	// Sending the ACK to client.
	sendto(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,client_len);
	// Opening the file in read mode
	int fd = open(filename,O_RDONLY);
	memset(&pck,0,sizeof(pck));
	// for mode 1 - NORMAL MODE //
	if(mode == 1)
	{
		int bytes;
		do
		{
			memset(&pck,0,sizeof(pck));
			// Reading the file Data ..
			bytes = read(fd,pck.body.data_packet.data,512);
			pck.body.data_packet.block_number = pack_num;
			// declaring the temp variable for backup //
			tftp_packet temp;
			// copying data to temp variable //
			memcpy(&temp,&pck,sizeof(pck));

			pck.opcode = DATA;
			// sending the bytes untill receive all the bytes //
			do
			{
				// sending the bytes //
				sendto(sockfd,&temp,sizeof(temp),0,(struct sockaddr *)&client_addr,client_len);
				printf(" Bytes READ: %d\n",bytes);
				memset(&pck,0,sizeof(pck));
				// receiveing the acknowledgement //
				recvfrom(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,&client_len);
				// checking the condition //
			} while (bytes != pck.body.ack_packet.block_number);

			// incrementing the Packet number //
			pack_num++;

		} while (bytes == 512);      

	}
	else if(mode == 2)
	{
		int bytes;
		do
		{
			memset(&pck,0,sizeof(pck));
			// Reading the file Data ..
			bytes = read(fd,pck.body.data_packet.data,1);
			pck.body.data_packet.block_number = pack_num;
			// declaring the temp variable for backup //
			tftp_packet temp;
			// copying data to temp variable //
			memcpy(&temp,&pck,sizeof(pck));
			pck.opcode = DATA;
			// sending the bytes untill receive all the bytes //
			do
			{
				// sending the bytes //
				sendto(sockfd,&temp,sizeof(temp),0,(struct sockaddr *)&client_addr,client_len);
				printf(" Bytes READ: %d\n",bytes);
				memset(&pck,0,sizeof(pck));
				// receiveing the acknowledgement //
				recvfrom(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,&client_len);

			} while (bytes != pck.body.ack_packet.block_number);

			// incrementing the Packet number //
			pack_num++;

		} while (bytes == 1);      

	}
	else if(mode == 3)
	{
		int bytes;
		do
		{

			memset(&pck,0,sizeof(pck));
			// Buffer to store 512 bytes including \r \n
			char buff[512];
			memset(buff,0,512);
			pck.body.data_packet.block_number = pack_num;
			int i;
			char ch;
			// Reading the file Data ..
			for (i=0;i<512 && read(fd,&ch,1);)
			{
				// checking character is \n or not
				if(ch == '\n')
				{
					// adding \r before \n
					buff[i++] = '\r';
				}
				buff[i++] = ch;
			}
			memcpy(pck.body.data_packet.data,buff,i);
			// declaring the temp variable for backup //
			tftp_packet temp;
			// copying data to temp variable //
			memcpy(&temp,&pck,sizeof(pck));
			bytes = i;
			pck.opcode = DATA;
			// sending the bytes untill receive all the bytes //
			do
			{
				// sending the bytes //
				sendto(sockfd,&temp,sizeof(temp),0,(struct sockaddr *)&client_addr,client_len);
				printf(" Bytes READ: %d\n",bytes);
				memset(&pck,0,sizeof(pck));
				// receiveing the acknowledgement //
				recvfrom(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,&client_len);

			} while (bytes != pck.body.ack_packet.block_number);
			// incrementing the Packet number //
			pack_num++;

		} while (bytes == 512);	
	}
	printf(GREEN"... FILE SENT SUCCESSFULLY ...\n"RESET);
	close(fd);
}

void receive_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, char *filename) 
{
	// Implement file receiving logic here

	// Opening the file and cleariing the data //
	int fd = open(filename, O_WRONLY | O_TRUNC );
	tftp_packet pck;
	// Clearing the data //
	memset(&pck,0,sizeof(pck));
	pck.opcode = ACK;
	pck.body.ack_packet.block_number = WRITE;
	// Sending the ACK //
	sendto(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,client_len);

	// if the mode is normal or netaascii 
	if(mode == 1 || mode == 3)
	{
		int bytes;
		// reciving the data until it fails codition //
		do
		{ 

			memset(&pck,0,sizeof(pck));
			// Receiveing the data...
			recvfrom(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,&client_len);
			// writing the data to the file ..//
			bytes = write(fd,pck.body.data_packet.data,strlen(pck.body.data_packet.data));
			printf(" Bytes Written: %d and Pack Number is %d\n",bytes,pck.body.data_packet.block_number);
			memset(&pck,0,sizeof(pck));
			pck.body.ack_packet.block_number = bytes;
			pck.opcode = ACK;
			// sending the ACK
			sendto(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,client_len);

		} while (bytes == 512);
	} 
	else if(mode == 2)
	{
		int bytes;
		do
		{ 
			memset(&pck,0,sizeof(pck));
			// Receiveing the data...
			recvfrom(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,&client_len);
			// writing the data to the file ..//
			bytes = write(fd,pck.body.data_packet.data,strlen(pck.body.data_packet.data));
			printf(" Bytes Written: %d and Pack Number is %d\n",bytes,pck.body.data_packet.block_number);
			memset(&pck,0,sizeof(pck));
			pck.body.ack_packet.block_number = bytes;
			pck.opcode = ACK;
			// sending the ACK
			sendto(sockfd,&pck,sizeof(pck),0,(struct sockaddr *)&client_addr,client_len);

		} while (bytes == 1);
	} 

	close(fd);
	printf(GREEN"... FILE RECEIVED SUCCESSFULLY ...\n"RESET);

}
