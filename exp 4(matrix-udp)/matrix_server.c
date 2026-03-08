#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int main(){
	int size=3;
	struct sockaddr_in serverAddr,clientAddr;
	socklen_t addr_size;
	int A[size][size],B[size][size],C[size][size];
	
	int sockfd=socket(AF_INET,SOCK_DGRAM,0);
	serverAddr.sin_family=AF_INET;
	serverAddr.sin_port=htons(8080);
	serverAddr.sin_addr.s_addr=INADDR_ANY;
	
	bind(sockfd,(struct sockaddr*)&serverAddr,sizeof(serverAddr));
	addr_size=sizeof(clientAddr);
	printf("server waiting for matrices...\n");
	
	recvfrom(sockfd,A,sizeof(A),0,(struct sockaddr*)&clientAddr,&addr_size);
	
	recvfrom(sockfd,B,sizeof(B),0,(struct sockaddr*)&clientAddr,&addr_size);
	
	for(int i=0;i<size;i++){
		for(int j=0;j<size;j++){
			C[i][j]=0;
			for(int k=0;k<size;k++){
				C[i][j]+=A[i][k]*B[k][j];
			}
		}
	}
	
	sendto(sockfd,C,sizeof(C),0,(struct sockaddr*)&clientAddr,addr_size);
	printf("Matrix multiplication completed and result sent\n");
	close(sockfd);
	return 0;
}
