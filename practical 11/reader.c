
//nano receiver.c
#include <stdio.h>
#include <stdlib.h>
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
if (msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0) < 0) { perror("msgrcv"); exit(1); }
printf("Message received: %s\n", msg.mtext);
msgctl(msgid, IPC_RMID, NULL);

printf("Message queue removed.\n");
return 0;
}
