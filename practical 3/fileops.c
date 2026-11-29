#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
int main() {
int fd;
char buf[100];
ssize_t n;
const char *msg = "Hello from Linux system calls!\n";
/* 1. create + write */
fd = open("test.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
if (fd < 0) { perror("open"); exit(1); }
write(fd, msg, strlen(msg));
3
CEUC301-FOSID:
24ce115
close(fd);
printf("File created and written.\n");
/* 2. read */
fd = open("test.txt", O_RDONLY);
n=read(fd, buf, sizeof(buf)- 1);
buf[n] = '\0';
printf("Read %zd bytes: %s", n, buf);
/* 3. lseek */
lseek(fd, 6, SEEK_SET);
n=read(fd, buf, 4);
buf[n] = '\0';
printf("After lseek(6), read 4 bytes: %s\n", buf);
close(fd);
/* 4. append */
fd = open("test.txt", O_WRONLY | O_APPEND);
write(fd, "Appended line\n", 14);
close(fd);
/* 5. stat */
struct stat st;
stat("test.txt", &st);
printf("Size: %ld bytes, Inode: %ld, Mode: %o, Links: %ld\n",
(long)st.st_size, (long)st.st_ino, st.st_mode & 0777, (long)st.st_nlink);
/* 6. chmod, rename */
chmod("test.txt", 0600);
rename("test.txt", "renamed.txt");
printf("Permissions changed and file renamed.\n");
/* 7. directory ops */
mkdir("mydir", 0755);
printf("Directory created.\n");
rmdir("mydir");
printf("Directory removed.\n");
/* 8. dup */
fd = open("renamed.txt", O_RDONLY);
int fd2 = dup(fd);
printf("fd = %d, duplicated fd = %d\n", fd, fd2);
close(fd); close(fd2);
/* 9. delete */
unlink("renamed.txt");
printf("File deleted.\n");
return 0;
}
