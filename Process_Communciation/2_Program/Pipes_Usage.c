#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

/*MAIN ENTRY POINT*/
int main(){

	/*CREATE A FILE DESCRIPTOR FOR PIPE*/
	/*FD[0] --> READ*/
	/*FD[1] --> WRITE*/
	int fd[2];

	/*CHECK WEATHER ANY ERROR OCCURED*/
	if(pipe(fd) == -1){
		printf("An error occurred while opening the pipe\n");
		return 1;
	}


	/*CREATE A FORK*/
	int id = fork();

	/*APPLICATION LOGIC*/
	if(id == 0){
		/*CHILD PROCESS*/
		close(fd[0]);
		int x;

		/*ASK USER FOR INPUT FROM CHILD PROCESS*/
		printf("Enter a Number : ");
		scanf("%d",&x);

		/*WRITE TO THE PIPE*/
		write(fd[1],&x,sizeof(int));

		/*CLOSE FILE DESCRIPTOR*/
		close(fd[1]);
	}
	else
	{
		/*WAIT TILL CHILD TO YEILD*/
		wait(NULL);

		/*PARENT PROCESS*/
		close(fd[1]);

		int y;

		/*READ FROM THE PIPE*/
		read(fd[0],&y,sizeof(int));

		/*CLOSE FILE DESCRIPTOR*/
		close(fd[0]);

		/*PRINT DATA TO USER*/
		printf("Recieved from Child Process %d\n", y);


	}
	return 0;
}
