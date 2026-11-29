#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>
int main() {
char buf[50]; struct stat st;
int fd = open("test123", O_RDONLY);
lseek(fd, 8, SEEK_SET);
int n = read(fd, buf, 5); buf[n] = '\0';
printf("After lseek(8), read 5 bytes: %s\n", buf);
int fd2 = dup(fd);
printf("fd = %d, dup fd = %d\n", fd, fd2);
close(fd); close(fd2);
fd = open("test123", O_WRONLY | O_APPEND);
write(fd, "Appended line\n", 14); close(fd);
stat("test123", &st);
printf("Size: %ld bytes, Inode: %ld, Links: %ld, Mode: %o\n",
(long)st.st_size, (long)st.st_ino, (long)st.st_nlink, st.st_mode & 0777);
chmod("test123", 0600);
rename("test123", "renamed123");
printf("Permission changed to 600 and file renamed\n");
mkdir("mydir", 0755); printf("Directory created\n");
rmdir("mydir");
printf("Directory removed\n");
return 0;
}
