#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
int main(){
	int sockfd;
	struct sockaddr_in server;
	int num,sum;
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	server.sin_family=AF_INET;
	server.sin_port=htons(8000);
	server.sin_addr.s_addr=inet_addr("127.0.0.1");
	connect(sockfd,(struct sockaddr*)&server,sizeof(server));
	printf("Enter the number :");
	scanf("%d",&num);
	send(sockfd,&num,sizeof(num),0);
	int n=recv(sockfd,&sum,sizeof(sum),0);
	printf("Sum of digits of number from server:%d\n",sum);
	close(sockfd);
	return 0;
}
