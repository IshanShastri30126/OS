#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
int main()
{
int fd;
char message[] = "Hello from writer process";
/* Create named pipe */
if (mkfifo("mypipe", 0666) ==-1)
{
perror("mkfifo");
}
printf("Waiting for reader...\n");
/* Openpipe in write mode*/
fd = open("mypipe", O_WRONLY);
if (fd ==-1)
{
perror("Failed to open pipe");
return 1;
}
write(fd, message, strlen(message) + 1);
printf("Writer sent: %s\n", message);
close(fd);
return 0;
}
