#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX_FRAMES 10
#define WINDOW_SIZE 4

int isFrameLost(){
	return rand()%5==0;
}

int main(){
	int totalFrames=MAX_FRAMES;
	int windowSize=WINDOW_SIZE;
	int base=0;
	int nextSeqNum=0;
	int ack;
	srand(time(0));
	printf("Go-Back-N ARQ Simulation \n");
	printf("Total frames: %d, window Size: %d\n\n",totalFrames,windowSize);
	
	while(base<totalFrames){
		while(nextSeqNum<base+windowSize&&nextSeqNum<totalFrames){
			printf("Frame %d Sent Successfully \n",nextSeqNum);
			nextSeqNum++;
		}
		printf("\n");
		ack=base;
		while(ack<nextSeqNum){
		
		if(isFrameLost()){
			printf("ACK from frame %d lost ! Retransmitting from frame %d\n",ack,ack);
			nextSeqNum=ack;
			break;
		}
		else{
			printf("ACK received for frame %d\n",ack);
			ack++;
		}
		}
		base=ack;
		printf("\n");
	}
	printf("All frames transmitted successfully !\n");
	return 0;
}
