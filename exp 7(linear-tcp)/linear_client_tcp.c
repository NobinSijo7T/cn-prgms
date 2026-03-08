#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>
int main(){
	int sockfd;
	struct sockaddr_in server;
	int arr[10],key,n;
	sockfd=socket(AF_INET,SOCK_STREAM,0);
	server.sin_family=AF_INET;
	server.sin_port=htons(7000);
	server.sin_addr.s_addr=inet_addr("127.0.0.1");
	connect(sockfd,(struct sockaddr*)&server,sizeof(server));
	
	printf("Enter the number of elements:");
	scanf("%d",&n);
	
	printf("Enter the array elements:\n");
	for(int i=0;i<n;i++){
		scanf("%d",&arr[i]);
	};
	
	printf("Enter the element to find :");
	scanf("%d",&key);
	
	send(sockfd,&n,sizeof(n),0);
	send(sockfd,arr,sizeof(arr),0);
	send(sockfd,&key,sizeof(key),0);
	
	int flag=0,index=0;
	
	recv(sockfd,&flag,sizeof(flag),0);
	recv(sockfd,&index,sizeof(index),0);

	if(flag==0){
		printf("Element not found\n");
	}else{
		printf("Element found at position %d \n",index);
	}
	
	close(sockfd);
	return 0;
	
}
