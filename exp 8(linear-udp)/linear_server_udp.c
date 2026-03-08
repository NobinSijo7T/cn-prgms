#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>
int main(){
	int n,arr[10],key;
	struct sockaddr_in serverAddr,clientAddr;
	socklen_t addr_size;
	int sockfd=socket(AF_INET,SOCK_DGRAM,0);
	serverAddr.sin_family=AF_INET;
	serverAddr.sin_port=htons(8080);
	serverAddr.sin_addr.s_addr=INADDR_ANY;
	
	bind(sockfd,(struct sockaddr*)&serverAddr,sizeof(serverAddr));
	addr_size=sizeof(clientAddr);
	printf("server waiting for number...\n");
	int n_net,key_net;
	recvfrom(sockfd,&n_net,sizeof(n_net),0,(struct sockaddr*)&clientAddr,&addr_size);
	n=ntohl(n_net);
	recvfrom(sockfd,arr,sizeof(arr),0,(struct sockaddr*)&clientAddr,&addr_size);
	recvfrom(sockfd,&key_net,sizeof(key_net),0,(struct sockaddr*)&clientAddr,&addr_size);
	key=ntohl(key_net);
	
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
	int flag_net=htonl(flag);
	int index_net=htonl(index);
	sendto(sockfd,&flag_net,sizeof(flag_net),0,(struct sockaddr*)&clientAddr,addr_size);
	sendto(sockfd,&index_net,sizeof(index_net),0,(struct sockaddr*)&clientAddr,addr_size);
	close(sockfd);
	return 0;
}
