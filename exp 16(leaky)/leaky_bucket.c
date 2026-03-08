#include<stdio.h>
int main(){
	int bucket_size,output_rate,n;
	int packet_size;
	int bucket_content=0;
	int i;
	printf("Enter Bucket_size:");
	scanf("%d",&bucket_size);
	printf("Enter output rate");
	scanf("%d",&output_rate);
	printf("Enter the number of packets:");
	scanf("%d",&n);
	for(i=1;i<=n;i++){
		printf("\nEnter size of packet %d :",i);
		scanf("%d",&packet_size);
		printf("Packet %d size= %d\n",i,packet_size);
		if(packet_size>bucket_size){
			printf("Packet dropped (Too large)\n");
		}
		else if(bucket_content+packet_size>bucket_size){
			printf("Packet dropped (Bucket overflow)\n");
		}
		else{
			bucket_content+=packet_size;
			printf("packet accepted\n");
		}
		printf("Bucket content before leak :%d \n",bucket_content);
		
		if(bucket_content>output_rate){
			bucket_content-=output_rate;
		}
		else{
			bucket_content=0;
		}
	printf("Bucket content after leak :%d\n",bucket_content);
		
	}
	return 0;
}
