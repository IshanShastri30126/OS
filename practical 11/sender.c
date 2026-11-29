#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
struct msgbuf {
long mtype;
char mtext[100];
};
int main() {
key_t key = ftok(".", 65);
int msgid = msgget(key, 0666 | IPC_CREAT);
if (msgid < 0) { perror("msgget"); exit(1); }
struct msgbuf msg;
msg.mtype = 1;
printf("Enter message: ");
fgets(msg.mtext, sizeof(msg.mtext), stdin);
msg.mtext[strcspn(msg.mtext, "\n")] = '\0';
if (msgsnd(msgid, &msg, strlen(msg.mtext) + 1, 0) < 0) { perror("msgsnd"); exit(1); }
printf("Message sent: %s\n", msg.mtext);
return 0;
}
