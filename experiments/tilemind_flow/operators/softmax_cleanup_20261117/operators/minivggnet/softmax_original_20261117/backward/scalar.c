#include <math.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float DY[32][100];
float DX[32][100];
void kernel(void){
{
  for (int i = 0; i < 100; i++)
    for (int j = 0; j < 100; j++)
    DX[0][j] = (i == j) ? (DX[0][j] + (DY[0][j] * (1 - DY[0][i]))) : (DX[0][j] - (DY[0][j] * DY[0][i]));


}

{
  for (int i = 0; i < 100; i++)
    DX[0][i] = DX[0][i] / 100;

}

}
