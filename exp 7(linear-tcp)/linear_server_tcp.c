#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<stdlib.h>

int main(){
	int sockfd,connfd;
	struct sockaddr_in server,client;
	int n,arr[10],key;
	socklen_t len;
	
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	server.sin_family=AF_INET;
	server.sin_port=htons(7000);
	server.sin_addr.s_addr=htonl(INADDR_ANY);
	bind(sockfd,(struct sockaddr*)&server,sizeof(server));
	listen(sockfd,5);
	
	printf("Server listening on port 9000...\n");
	len=sizeof(client);
	
	connfd=accept(sockfd,(struct sockaddr*)&client,&len);
	
	recv(connfd,&n,sizeof(n),0);
	recv(connfd,&arr,sizeof(arr),0);
	recv(connfd,&key,sizeof(key),0);
	
	
	
	printf("Received List:");
	for(int i=0;i<n;i++){
		printf("%d\n",arr[i]);
	}
	
	printf("Received key: %d",key);
	int flag=0;
	int index=0;
	for(int i=0;i<n;i++){
		if(arr[i]==key){
			flag=1;
			index=i+1;
			break;
		}
	}
	
	
	send(connfd,&flag,sizeof(flag),0);
	send(connfd,&index,sizeof(index),0);
	
	close(sockfd);
	return 0;
	
}
	
	
