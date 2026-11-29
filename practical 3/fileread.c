#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
int main() {
char buf[100];
int fd = open("test123", O_RDONLY);
if (fd < 0) { perror("open"); return 1; }
int n = read(fd, buf, sizeof(buf)- 1);
buf[n] = '\0';
printf("Bytes read: %d\n%s", n, buf);
close(fd);
return 0;
}
