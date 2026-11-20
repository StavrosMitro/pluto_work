// Minimal AArch64 Linux helper: bounded, read-only mmap of reserved CVA6 DDR.
// Emits bytes to stdout; used to copy JTAG-staged files onto the SD card.
// No libc dependency. It never writes /dev/mem or executes staged memory.
typedef unsigned long U;
static long syscall6(long n,long a,long b,long c,long d,long e,long f) {
    register long x8 __asm__("x8")=n;
    register long x0 __asm__("x0")=a;
    register long x1 __asm__("x1")=b;
    register long x2 __asm__("x2")=c;
    register long x3 __asm__("x3")=d;
    register long x4 __asm__("x4")=e;
    register long x5 __asm__("x5")=f;
    __asm__ volatile("svc 0" : "+r"(x0) : "r"(x8),"r"(x1),"r"(x2),"r"(x3),"r"(x4),"r"(x5) : "memory","cc");
    return x0;
}
static U number(const char *s) {
    U n=0,b=10;
    if(s[0]=='0' && s[1]=='x'){b=16;s+=2;}
    if(!*s)return ~0UL;
    for(;*s;s++){
        U v=(*s>='0'&&*s<='9')?(U)(*s-'0'):(*s>='a'&&*s<='f')?(U)(*s-'a'+10):(*s>='A'&&*s<='F')?(U)(*s-'A'+10):~0UL;
        if(v>=b || n>(~0UL-v)/b)return ~0UL;
        n=n*b+v;
    }
    return n;
}
static int error(void){
    static const char msg[]="memread: invalid arguments or read/write failure\n";
    syscall6(64,2,(long)msg,sizeof(msg)-1,0,0,0);
    return 1;
}
int entry(long argc,char **argv){
    if(argc!=3)return error();
    U addr=number(argv[1]),size=number(argv[2]);
    if(addr<0x40000000UL || addr>=0x50000000UL || size==0 || size>0x1000000UL || size>0x50000000UL-addr || (addr&3))return error();
    long fd=syscall6(56,-100,(long)"/dev/mem",0x101000,0,0,0);
    if(fd<0)return error();
    U off=addr&4095,base=addr-off,len=(size+off+4095)&~4095UL;
    long mapped=syscall6(222,0,len,1,1,fd,base);
    if(mapped<0){syscall6(57,fd,0,0,0,0,0);return error();}
    volatile unsigned int *src=(volatile unsigned int *)((U)mapped+off);
    unsigned char buffer[4096];
    for(U at=0;at<size;){
        U n=size-at;if(n>sizeof(buffer))n=sizeof(buffer);
        for(U j=0;j<n;j+=4){
            unsigned int word=src[(at+j)/4];
            for(U k=0;k<4 && j+k<n;k++)buffer[j+k]=(unsigned char)(word>>(8*k));
        }
        for(U sent=0;sent<n;){
            long wrote=syscall6(64,1,(long)(buffer+sent),n-sent,0,0,0);
            if(wrote<=0){syscall6(215,mapped,len,0,0,0,0);syscall6(57,fd,0,0,0,0,0);return error();}
            sent+=(U)wrote;
        }
        at+=n;
    }
    syscall6(215,mapped,len,0,0,0,0);syscall6(57,fd,0,0,0,0,0);
    return 0;
}
__asm__(".global _start\n_start:\nldr x0,[sp]\nadd x1,sp,8\nbl entry\nmov x8,93\nsvc 0\n");
