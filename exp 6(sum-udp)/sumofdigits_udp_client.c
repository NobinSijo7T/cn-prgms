#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int main(){
	int num,sum;
	int sockfd;
	struct sockaddr_in serverAddr;
	socklen_t addr_size;
	printf("Enter the number :");
	scanf("%d",&num);
	sockfd=socket(AF_INET,SOCK_DGRAM,0);
	serverAddr.sin_family=AF_INET;
	serverAddr.sin_port=htons(8080);
	serverAddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	addr_size=sizeof(serverAddr);
	int num_net=htonl(num);
	sendto(sockfd,&num_net,sizeof(num_net),0,(struct sockaddr*)&serverAddr,addr_size);
	int sum_net;
	recvfrom(sockfd,&sum_net,sizeof(sum_net),0,NULL,NULL);
	sum=ntohl(sum_net);
	printf("Result is %d",sum);
	return 0;
}
