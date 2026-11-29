#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
int main() {
int fd = open("newfile.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
if (fd < 0) { perror("open"); return 1; }
char *m ="Hello from write system call\n";
write(fd, m, strlen(m));
close(fd);
printf("File created and written, fd = %d\n", fd);
return 0;
}
