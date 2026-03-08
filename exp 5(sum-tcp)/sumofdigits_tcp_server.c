#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<stdlib.h>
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
	int sockfd,connfd;
	struct sockaddr_in server,client;
	int num;
	int sum;
	socklen_t len;
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	server.sin_family=AF_INET;
	server.sin_port=htons(8000);
	server.sin_addr.s_addr=htonl(INADDR_ANY);
	bind(sockfd,(struct sockaddr*)&server,sizeof(server));
	listen(sockfd,5);
	printf("Server listening on port 9000...\n");
	len=sizeof(client);
	connfd=accept(sockfd,(struct sockaddr*)&client,&len);
	int n=recv(connfd,&num,sizeof(num),0);
	sum=sum_of_digits(num);
	printf("Received:%d Sum:%d",num,sum);
	send(connfd,&sum,sizeof(sum),0);
	close(sockfd);
	return 0;
}
