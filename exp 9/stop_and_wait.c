#include<stdio.h>
#include<stdlib.h>
int main(){
	int frame=0;
	int ack;
	int choice;
	while(frame<10){
		printf("\nSender:Sending frame%d",frame);
		ack=rand()%2;
		if(ack==1){
			printf("\n Receiver:ACK received for frame %d",frame);
			frame++;
		}else{
			printf("\n Receiver:ACK lost for frame %d",frame);
			printf("\n Sender:Timeout resending frame %d",frame);
		}
		printf("\n-------");
	}
	printf("\n All frames transmitted successfully \n");
	return 0;
}
