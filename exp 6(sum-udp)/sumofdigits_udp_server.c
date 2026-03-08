#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int sum_of_digits(int number){
	int sum=0;
	int num=number;
	while(num>0){
		int digit=num%10;
		sum=sum+digit;
		num=num/10;
	}
	return sum;
}

int main(){
	struct sockaddr_in serverAddr,clientAddr;
	socklen_t addr_size;
	int num,sum;
	int sockfd=socket(AF_INET,SOCK_DGRAM,0);
	serverAddr.sin_family=AF_INET;
	serverAddr.sin_port=htons(8080);
	serverAddr.sin_addr.s_addr=INADDR_ANY;
	
	bind(sockfd,(struct sockaddr*)&serverAddr,sizeof(serverAddr));
	addr_size=sizeof(clientAddr);
	printf("server waiting for number...\n");
	int num_net,sum_net;
	recvfrom(sockfd,&num_net,sizeof(num_net),0,(struct sockaddr*)&clientAddr,&addr_size);
	num=ntohl(num_net);
	sum=sum_of_digits(num);
	sum_net=htonl(sum);
	sendto(sockfd,&sum_net,sizeof(sum_net),0,(struct sockaddr*)&clientAddr,addr_size);
	printf("Sum of digits calculated and send successfully\n");
	close(sockfd);
	return 0;
}
