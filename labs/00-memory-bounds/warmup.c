/*
 * 00-memory-bounds.c
 *
 * 用越界下标读局部变量，观察栈上的内存布局。
 *
 * 编译：  gcc -O0 -o warmup warmup.c
 * 运行：  ./warmup
 *
 * 注意：仅用于本地学习。越界访问是未定义行为，结果依赖编译器与平台，
 *       换一台机器跑出来的数字可能完全不同——这本身就是结论的一部分。
 */

#include <stdio.h>

int main(void)
{
    int  a[4]    = {10, 20, 30, 40};
    char name[8] = "sec";

    printf("&a    = %p\n", (void *)a);
    printf("&name = %p\n", (void *)name);

    /*
     * 从 -2 扫到 8：
     *   负数 = 往低地址走，走到 name 的地盘
     *   正数 = 往高地址走，走到填充值和函数控制信息
     */
    for (int i = -2; i <= 8; i++) {
        printf("a[%d]  addr=%p  value=%d  hex=0x%08x\n",
               i, (void *)&a[i], a[i], (unsigned int)a[i]);
    }

    return 0;
}
