#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main()
{
int fd[2];
pid_t pid;
char message[] = "Hello from parent process";
char buffer[100];
if (pipe(fd) ==-1)
{
perror("Pipe creation failed");
return 1;
}
pid = fork();
if (pid < 0)
{
perror("Fork failed");

    return1;
  }
  if(pid>0)
  {
    /*Parentwrites,soitdoesnotneedthereadingend.*/
    close(fd[0]);
    write(fd[1],message,strlen(message)+1);
    printf("Parentsent:%s\n",message);
    close(fd[1]);
    wait(NULL);
  }
  else
  {
    /*Childreads,soitdoesnotneedthewritingend.*/
    close(fd[1]);
    read(fd[0],buffer,sizeof(buffer));
    printf("Childreceived:%s\n",buffer);
    close(fd[0]);
  }
  return0;
}
