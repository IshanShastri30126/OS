#include <stdio.h>
int P, R;
int alloc[10][10], max[10][10], need[10][10], avail[10];
int isSafe(int show) {
int work[10], finish[10] = {0}, seq[10], count = 0;
for (int j = 0; j < R; j++) work[j] = avail[j];
while (count < P) {
int found = 0;
for (int i = 0; i < P; i++) {
if (!finish[i]) {
int ok = 1;
for (int j = 0; j < R; j++)
if (need[i][j] > work[j]) { ok = 0; break; }
if (ok) {
for (int j = 0; j < R; j++) work[j] += alloc[i][j];
seq[count++] = i;
finish[i] = 1;
found = 1;
}
}
}
if (!found) { printf("System is in UNSAFE state (deadlock possible).\n"); return 0; }
}
if (show) {
printf("System is in SAFE state.\nSafe sequence: ");
for (int i = 0; i < P; i++) printf("P%d%s", seq[i], i < P- 1 ? "-> " : "\n");
}
return 1;
}
int main() {
printf("Enter number of processes and resources: ");
scanf("%d %d", &P, &R);
printf("Enter Allocation matrix:\n");
for (int i = 0; i < P; i++) for (int j = 0; j < R; j++) scanf("%d", &alloc[i][j]);
printf("Enter Max matrix:\n");
for (int i = 0; i < P; i++) for (int j = 0; j < R; j++) scanf("%d", &max[i][j]);
printf("Enter Available resources:\n");
for (int j = 0; j < R; j++) scanf("%d", &avail[j]);
for (int i = 0; i < P; i++)
for(intj=0;j<R;j++)need[i][j]=max[i][j]-alloc[i][j];
printf("\nNeedmatrix:\n");
for(inti=0;i<P;i++){
printf("P%d:",i);
for(intj=0;j<R;j++)printf("%d",need[i][j]);
printf("\n");
}
printf("\n");
isSafe(1);
intpid,req[10];
printf("\nEnterprocessnumbermakingarequest(-1toskip):");
scanf("%d",&pid);
if(pid>=0){
printf("Enterrequestvector:");
for(intj=0;j<R;j++)scanf("%d",&req[j]);
for(intj=0;j<R;j++){
if(req[j]>need[pid][j]){printf("Error:processexceededitsmaxclaim.\n");return
1;}
if(req[j]>avail[j]) {printf("ProcessP%dmustwait(resourcesnotavailable).\n",
pid);return0;}
}
for(intj=0;j<R;j++){
avail[j]-=req[j];alloc[pid][j]+=req[j];need[pid][j]-=req[j];
}
if(isSafe(1))printf("RequestcanbeGRANTED.\n");
else printf("RequestmustbeDENIED(unsafestate).\n");
}
return0;
}
