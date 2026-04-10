/*HEADER FILES*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <fcntl.h>

/*MAIN ENTRY POINT*/
int main(){

	/*CREATE FIFO USING MKFIFO API*/
	mkfifo("MY_FILE.TXT" , 777);

	/*OPEN FILE CREATED BY MKFIFO*/
	int fd = open("MY_FILE.TXT", O_RDWR);

	/*WRITE THE FILE*/
	int x;
	printf("Enter the Value to Write On File : ");
	scanf("%d",&x);
	write(fd,&x,sizeof(x));
	close(fd);

	return 0;
}

/*NOTE:- IF WE GIVE PERMISSION WHILE OPENING THE FILE AS O_WRONLY THEN ANOTHER PROCESS HAS READ THE FILE THEN ONLY THE PROCESS WILL BE COMPLETED*/
/*OR ELSE THE PROGRAM WILL BE HANG. YOU CAN DO THIS BY FOLLOWING STEPS*/
/*STEP 1: ADD O_WRONLY AS FILE PERMISSION IN OPEN() SYS CALL*/
/*STEP 2: EXECUTE THE CODE. YOU NOTICE CODE HANGS*/
/*STEP 3: OPEN NEW TERMINAL IN SAME FOLDER WHERE MY_FILE.TXT EXSISTS*/
/*STEP 4: PASS THE COMMAND CAT MY_FILE.TXT AND OBSERVE THE PROCESS FINISHES*/

