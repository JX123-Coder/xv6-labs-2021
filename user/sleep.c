#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"
// sleep 10 argc=2 
int main(int argc, char *argv[])
{
    if(argc!=2) 
    {
    printf( "error\n");
    exit(1);
    }
    else if(argc==2) sleep(atoi(argv[1]));
     exit(0);
}