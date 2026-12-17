/* Independent scatter backward-data reference, using original F[k][c][r][s]. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "flat.h"
static int dy(int n,int k,int h,int w) {
  return n-31+(k*5+h*3+w)%7-3;
}
static int original_weight(int k,int c,int r,int s) {
  return (k*3+c*5+r*7+s*11)%13-6;
}
static size_t index_of(int n,int c,int h,int w) {
  return (((size_t)n*C+c)*P+h)*Q+w;
}
int main(void) {
  int n,c,k,h,w,r,s;
  size_t size=(size_t)N*C*P*Q;
  int64_t *ref=calloc(size,sizeof(*ref));
  if(!ref)return 2;
  for(n=0;n<N;n++) for(k=0;k<K;k++)
    for(h=0;h<P+2;h++) for(w=0;w<Q+2;w++)
      INPUT(n,k,h,w)=(h>0 && h<=P && w>0 && w<=Q)?dy(n,k,h-1,w-1):0;
  for(c=0;c<C;c++) for(k=0;k<K;k++)
    for(r=0;r<3;r++) for(s=0;s<3;s++)
      WEIGHT(c,k,r,s)=original_weight(k,c,2-r,2-s);
  for(n=0;n<N;n++) for(c=0;c<C;c++)
    for(h=0;h<P;h++) for(w=0;w<Q;w++) OUTPUT(n,c,h,w)=1234567.0f;
  /* Scatter each dY contribution back to its original forward input position. */
  uint64_t contributions=0;
  for(n=0;n<N;n++) for(k=0;k<K;k++)
    for(h=0;h<P;h++) for(w=0;w<Q;w++)
      for(c=0;c<C;c++) for(r=0;r<3;r++) for(s=0;s<3;s++) {
        int x=h+r-1,y=w+s-1;
        if(x>=0 && x<P && y>=0 && y<Q) {
          ref[index_of(n,c,x,y)]+=(int64_t)dy(n,k,h,w)*original_weight(k,c,r,s);
          contributions++;
        }
      }
  for(n=0;n<N;n++) for(k=0;k<K;k++) {
    I[n][k][(P+2)*WP]=0.0f;
    I[n][k][(P+2)*WP+1]=0.0f;
  }
  for(n=0;n<N;n++) for(c=0;c<C;c++) for(h=0;h<P;h++)
    for(w=Q;w<WP;w++) O[n][c][h*WP+w]=1234567.0f;

  FILE *dump=fopen("reference.bin","wb"); if(!dump)return 4;
  for(size_t z=0;z<size;z++) { float v=(float)ref[z]; if(fwrite(&v,sizeof(v),1,dump)!=1)return 5; }
  if(fclose(dump))return 6;

  dinput();
  size_t garbage_written=0;
  for(n=0;n<N;n++) for(c=0;c<C;c++) for(h=0;h<P;h++)
    for(w=Q;w<WP;w++) if(O[n][c][h*WP+w]!=1234567.0f)garbage_written++;
  if(garbage_written!=(size_t)N*C*P*2) return 3;
  printf("STREAM stream_macs=%llu garbage_outputs_written=%zu extra_input_guards=2\n",
         (unsigned long long)N*C*K*STREAM*9,garbage_written);
  size_t mismatches=0,checked=0;
  int64_t checksum=0;
  for(n=0;n<N;n++) {
    int64_t sample=0;
    for(c=0;c<C;c++) for(h=0;h<P;h++) for(w=0;w<Q;w++) {
      int64_t expected=ref[index_of(n,c,h,w)];
      float got=OUTPUT(n,c,h,w);
      if(got!=(float)expected) {
        if(mismatches<3)printf("MISMATCH %d %d %d %d %.9g %lld\n",n,c,h,w,got,(long long)expected);
        mismatches++;
      }
      checked++;sample+=expected*((c*31+h*7+w)%13+1);
    }
    checksum+=sample;printf("SAMPLE %d checksum %lld\n",n,(long long)sample);
  }
  printf("RESULT %s checked=%zu mismatches=%zu checksum=%lld valid_contributions=%llu dense_macs=%llu datasets=1\n",
         mismatches?"FAIL":"PASS",checked,mismatches,(long long)checksum,
         (unsigned long long)contributions,(unsigned long long)N*C*K*P*Q*9);
  free(ref);
  return mismatches?1:0;
}
