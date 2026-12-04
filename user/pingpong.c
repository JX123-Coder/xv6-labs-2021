#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"

//父节点发送一个字节给子节点 子节点收到后写入父节点后退出，父节点读取后退出
    // int main(int argc, char *argv[])
    // {
    //     int p[2]; 
    //     pipe(p);  //创建了两个fd
    //     if(fork()==0)
    //     {
    //         char c;
    //         read(p[0],&c,1);
    //         printf("%d: received ping\n",getpid());
    //         write(p[1],&c,1);      
    //         exit(0);
    //     }   
    //     write(p[0],"x",1);
    //     wait(0);
    //     char message;
    //     read(p[1],&message,1);
    //     printf("%d: received pong\n",getpid());
    //     exit(0);
    // }

    int main(int argc, char *argv[])
    {
        int p1[2]; 
        int p2[2];
        pipe(p1);  //创建了两个fd 父亲写 儿子读
        pipe(p2);  //创建了两个fd  儿子写 父亲读
        if(fork()==0)
        {
            char c;
            read(p1[0],&c,1);
            printf("%d: received ping\n",getpid());
            write(p2[1],&c,1);      
            exit(0);
        }   
        write(p1[1],"x",1);
        wait(0);
        char message;
        read(p2[0],&message,1);
        printf("%d: received pong\n",getpid());
        exit(0);
    }