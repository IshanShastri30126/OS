#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
int main()
{
int fd;
char buffer[100];
/* Openpipe in read mode*/
fd = open("mypipe", O_RDONLY);
if (fd ==-1)
{
perror("Failed to open pipe");
return 1;
}
read(fd, buffer, sizeof(buffer)- 1);
buffer[99] = '\0';
printf("Reader received: %s\n", buffer);
close(fd);

return 0;
}
