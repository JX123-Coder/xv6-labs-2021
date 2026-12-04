#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

char *get_name(char *path)
{
    char *p = path;

    for(char *q = path; *q; q++)
    {
        if(*q == '/')
            p = q + 1;
    }

    return p;
}
// path是路径 filename是文件名 de.name是./里面的内容
void find(char *path, char *filename) 
{
    char buf[512], *p;
    int fd; //文件描述符
    struct dirent de;  //目录项
    struct stat st;  //文件的元信息

  if((fd = open(path, 0)) < 0){
    fprintf(2, "ls: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type){
  case T_FILE:  //文件
    break;

  case T_DIR:
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf)
    {
      printf("ls: path too long\n");
      break;
    }

    strcpy(buf, path);   // .给了buf
    p = buf+strlen(buf);   
    *p++ = '/';    //p=./

    while(read(fd, &de, sizeof(de)) == sizeof(de))  //读./里的目录和文件
    {
      if(de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0) continue;
      memmove(p, de.name, DIRSIZ);  // ./a   de.name给了p->给了buf
      p[DIRSIZ] = 0;
      if(strcmp(get_name(buf), filename) == 0) 
      {
      printf("%s\n",buf);

      }
       find(buf, filename);  //递归调用
     
    }
    break;
  }
  close(fd);
  }

//find . b
int main(int argc, char *argv[])
{
  if(argc < 3)
  {
    printf("Usage: find <path> <filename>\n");
    exit(1);
  }
  else if(argc==3)
  {
    find(argv[1], argv[2]);
  }
 
  

   return 0;
}