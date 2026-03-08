#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<arpa/inet.h>
#include<unistd.h>

int main(){
	int arr[10],key,n;
	int sockfd;
	struct sockaddr_in serverAddr;
	socklen_t addr_size;
	
	
	printf("Enter the number of elements:");
	scanf("%d",&n);
	
	printf("Enter the array elements:\n");
	for(int i=0;i<n;i++){
		scanf("%d",&arr[i]);
	};
	
	printf("Enter the element to find :");
	scanf("%d",&key);
	
	sockfd=socket(AF_INET,SOCK_DGRAM,0);
	serverAddr.sin_family=AF_INET;
	serverAddr.sin_port=htons(8080);
	serverAddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	addr_size=sizeof(serverAddr);
	int n_net=htonl(n);
	int key_net=htonl(key);
	sendto(sockfd,&n_net,sizeof(n_net),0,(struct sockaddr*)&serverAddr,addr_size);
	sendto(sockfd,arr,sizeof(arr),0,(struct sockaddr*)&serverAddr,addr_size);
	sendto(sockfd,&key_net,sizeof(key_net),0,(struct sockaddr*)&serverAddr,addr_size);
	int flag_net=0,index_net=0;
	int flag=0,index=0;
	recvfrom(sockfd,&flag_net,sizeof(flag_net),0,NULL,NULL);
	recvfrom(sockfd,&index_net,sizeof(index_net),0,NULL,NULL);
	flag=ntohl(flag_net);
	index=ntohl(index_net);
	
	if(flag==0){
		printf("Element not found\n");
	}else{
		printf("Element found at position %d \n",index);
	}
	
	return 0;

}
