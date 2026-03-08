#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int main(){

	int size=3;
	int sockfd;
	struct sockaddr_in serverAddr;
	int A[size][size],B[size][size],C[size][size];
	socklen_t addr_size;
	
	printf("Enter matrix  a (3*3) :\n");
	for(int i=0;i<size;i++){
			for(int j=0;j<size;j++){
				scanf("%d",&A[i][j]);	
			}
	}
	
	printf("Enter Matrix B (3*3):\n");
	for(int i=0;i<size;i++){
			for(int j=0;j<size;j++){
				scanf("%d",&B[i][j]);	
			}
	}
	
	sockfd=socket(AF_INET,SOCK_DGRAM,0);
	serverAddr.sin_family=AF_INET;
	serverAddr.sin_port=htons(8080);
	serverAddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	addr_size=sizeof(serverAddr);
	
	sendto(sockfd,A,sizeof(A),0,(struct sockaddr*)&serverAddr,addr_size);
	sendto(sockfd,B,sizeof(B),0,(struct sockaddr*)&serverAddr,addr_size);
	
	recvfrom(sockfd,C,sizeof(C),0,NULL,NULL);
	
	printf("\n result matrix (A*B) : \n");
	
	for(int i=0;i<size;i++){
			for(int j=0;j<size;j++){
				printf("%d\t",C[i][j]);	
			}
			printf("\n");
	}
	close(sockfd);
	return 0;

}
