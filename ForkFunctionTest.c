/*****************************
 @author: YuZhangWang
 @date: 2022-12-01 21:18:51
 @link: https://yuzhang.wang/
******************************/

#include <stdio.h>

#ifdef _WIN32

int main(void)
{
    printf("This fork demonstration requires a POSIX system.\n");
    return 0;
}

#else

#include <unistd.h>

int main(void)
{
    for (int Index = 1; Index < 2; Index++)
    {
        int FirstProcessId = fork();
        int SecondProcessId = fork();
        if (FirstProcessId == 0 || SecondProcessId == 0)
            fork();
    }
    printf("I am %d\n", getpid());
    return 0;
}

#endif
