// Randomized DFS for Golomb rulers 0=b0<...<bN with b_k <= floor(V*k^2).
// Usage: search Vnum Vden N seed node_limit restarts spread outfile
// Appends each found witness (one line) to outfile (checkpoint) and prints it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int N, capN; static long Vnum,Vden,node_limit,spread;
static int *b; static unsigned char *diffused;
static uint64_t rngstate; static long nodes; static int found;
static uint64_t xr(void){uint64_t x=rngstate;x^=x<<13;x^=x>>7;x^=x<<17;rngstate=x;return x;}
static int cmpkey(const void*A,const void*B){long a=((const long*)A)[1],c=((const long*)B)[1];return (a>c)-(a<c);}
static void dfs(int k){
  if(found||nodes>node_limit) return;
  if(k>N){found=1;return;}
  long cap=Vnum*(long)k*k/Vden;
  // collect feasible candidates
  long *cand=malloc(sizeof(long)*2*(cap+2)); int nc=0;
  for(long x=b[k-1]+1;x<=cap;x++){
    int ok=1;
    for(int i=0;i<k;i++){ if(diffused[x-b[i]]){ok=0;break;} }
    if(ok){cand[2*nc]=x;cand[2*nc+1]=x+(spread?(long)(xr()%(uint64_t)spread):0);nc++;}
  }
  qsort(cand,nc,sizeof(long)*2,cmpkey);
  for(int c=0;c<nc&&!found&&nodes<=node_limit;c++){
    long x=cand[2*c]; nodes++;
    for(int i=0;i<k;i++) diffused[x-b[i]]=1;
    b[k]=(int)x;
    dfs(k+1);
    if(found){free(cand);return;}
    for(int i=0;i<k;i++) diffused[x-b[i]]=0;
  }
  free(cand);
}
int main(int argc,char**argv){
  if(argc!=9){fprintf(stderr,"usage: search Vnum Vden N seed node_limit restarts spread outfile\n");return 2;}
  Vnum=atol(argv[1]);Vden=atol(argv[2]);N=atoi(argv[3]);
  uint64_t seed=strtoull(argv[4],0,10);node_limit=atol(argv[5]);
  int restarts=atoi(argv[6]);spread=atol(argv[7]);
  capN=(int)(Vnum*(long)N*N/Vden)+2;
  b=malloc(sizeof(int)*(N+1));diffused=calloc(capN+1,1);
  for(int r=0;r<restarts;r++){
    rngstate=seed+0x9e3779b97f4a7c15ULL*(uint64_t)(r+1); if(!rngstate)rngstate=1;
    memset(diffused,0,capN+1); b[0]=0; nodes=0; found=0;
    dfs(1);
    printf("restart %d nodes %ld found %d\n",r,nodes,found); fflush(stdout);
    if(found){
      FILE*f=fopen(argv[8],"a");
      for(int k=0;k<=N;k++){fprintf(f,"%d%s",b[k],k<N?",":"\n");printf("%d%s",b[k],k<N?",":"\n");}
      fclose(f); return 0;
    }
  }
  return 1;
}
