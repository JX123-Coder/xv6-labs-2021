// #define MAXARG       32  // max exec arguments
// #include "kernel/types.h"
// #include "user/user.h"
// #include "kernel/stat.h"

// //   输出echo hello too |   输入xargs echo bye  输出
//     int main(int argc, char *argv[])
//     {
//         char argv1[2][MAXARG];
//         char *child_argv[MAXARG];
//         int i=0;
//         int j=0;
//         int len;
//         if(fork()==0)
//         {   
//            // clean();
//           // exec("echo",argv1);  //运行echo程序 参数argv
//           // len=read(0,argv1[0],MAXARG);  //就是读到的总数
//           for(int k=1;k<argc;k++)
//           {
//             child_argv[k-1]=argv[k];  //child_argv[0]=xargs  child_argv[1]=echo  child_argv[2]=bye
//           }
//            while(read(0,&argv1[j][i],1)>0)
//            {
//             if(argv1[j][i]!='\n')     //1/n
//             {
//            i++;
//             }
//             else
//             {
//                 j++;    //23
//                 i=0;
//             }
//            }    
//            argv1[0][strlen(argv1[0])-1]='\0';  //"1/n '0'"
//            argv1[1][strlen(argv1[1])-1]='\0';  //"2'0'"
           
//            child_argv[argc]=argv1[0];  //child_argv[3]=hello
//            child_argv[argc+1]=argv1[1];  //child_argv[4]=too
//            child_argv[argc+2]=0;  //child_argv[5]=0
//            exec(argv[1],child_argv);  //运行echo      
        
//         }
//         wait(0);
//         exit(0);
//      }  



#define MAXARG 32
#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    char buf[512];
    char *child_argv[MAXARG];
    int i;

    if (argc < 2) {
        fprintf(2, "usage: xargs command\n");
        exit(1);
    }
    //echo hello too |xargs echo bye 
    // 固定的命令参数只复制一次
    for (i = 1; i < argc; i++) {
        child_argv[i - 1] = argv[i];    //echo bye  child_argv[0]=echo  child_argv[1]=bye
    }

    while (1) {
        int n = 0;
        char ch;
        int read_ret;

        // 逐字符读，直到遇到换行或输入结束
        while (1) {
            read_ret = read(0, &ch, 1); 
            if (read_ret == 0) break;   // 标准输入读完
            if (ch == '\n') break;      // 读到换行，一行结束
            buf[n++] = ch;
        }

        // 输入结束且没有读到新内容，正常退出
        if (read_ret == 0 && n == 0) {
            break;
        }

        buf[n] = '\0';  // 补字符串结束符

        // 拼接参数：当前行作为最后一个参数，数组末尾固定为NULL
        child_argv[argc - 1] = buf;
        child_argv[argc] = 0;

        int pid = fork();
        if (pid == 0) {
            // 子进程执行命令
            exec(child_argv[0], child_argv);
            fprintf(2, "xargs: exec %s failed\n", child_argv[0]);
            exit(1);
        } else if (pid > 0) {
            wait(0); // 父进程等待当前行执行完毕，再处理下一行
        } else {
            fprintf(2, "xargs: fork failed\n");
            exit(1);
        }
    }

    exit(0);
}

