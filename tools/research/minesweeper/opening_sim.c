// Opening-size simulation. Rules match minimalist-games.com: mines placed after the first
// click, the clicked cell and its 8 neighbours are mine-free, then the zero cascades.
// Output: for every first-click cell, mean cells opened and P(opening >= T) over N boards.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static uint64_t s=88172645463325252ULL;
static inline uint64_t xr(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}
int R,C,M,N;
int main(int argc,char**argv){
  R=atoi(argv[1]);C=atoi(argv[2]);M=atoi(argv[3]);int G=atoi(argv[4]);int T=atoi(argv[5]);s^=(uint64_t)atoi(argv[6])*2654435761ULL;N=R*C;
  int mine[480],num[480],rev[480],pos[480],st[480*9];
  printf("{\"R\":%d,\"C\":%d,\"M\":%d,\"games\":%d,\"T\":%d,\"mean\":[",R,C,M,G,T);
  double *pt=malloc(sizeof(double)*N);
  for(int cell=0;cell<N;cell++){
    int sr=cell/C,sc=cell%C; long sum=0,big=0;
    int np=0; for(int i=0;i<N;i++){int r=i/C,c=i%C; if(abs(r-sr)<=1&&abs(c-sc)<=1)continue; pos[np++]=i;}
    for(int g=0;g<G;g++){
      for(int i=np-1;i>0;i--){int j=xr()%(i+1);int t=pos[i];pos[i]=pos[j];pos[j]=t;}
      memset(mine,0,sizeof(int)*N); for(int i=0;i<M;i++)mine[pos[i]]=1;
      for(int i=0;i<N;i++){int r=i/C,c=i%C,n=0;for(int dr=-1;dr<=1;dr++)for(int dc=-1;dc<=1;dc++){if(!dr&&!dc)continue;int rr=r+dr,cc=c+dc;if(rr<0||cc<0||rr>=R||cc>=C)continue;n+=mine[rr*C+cc];}num[i]=n;}
      memset(rev,0,sizeof(int)*N); int sp=0,cnt=0; st[sp++]=cell;
      while(sp){int x=st[--sp];if(rev[x])continue;rev[x]=1;cnt++;if(num[x]==0){int r=x/C,c=x%C;for(int dr=-1;dr<=1;dr++)for(int dc=-1;dc<=1;dc++){if(!dr&&!dc)continue;int rr=r+dr,cc=c+dc;if(rr<0||cc<0||rr>=R||cc>=C)continue;int y=rr*C+cc;if(!rev[y])st[sp++]=y;}}}
      sum+=cnt; if(cnt>=T)big++;
    }
    printf("%.2f%s",(double)sum/G,cell<N-1?",":""); pt[cell]=(double)big/G;
  }
  printf("],\"pBig\":["); for(int i=0;i<N;i++)printf("%.4f%s",pt[i],i<N-1?",":""); printf("]}\n");
}
