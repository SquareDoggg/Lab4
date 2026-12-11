// /*
//  * solver.c - Starter for Cache Lab Bonus.
//  * solve() is called once per mystery cache. See solver.h and README.md.
//  */
// #include "solver.h"

// void solve(void)
// {
//     int b = 0;

//     /* Load block 0. The first power-of-two offset that misses is its size. */
//     cache_flush();
//     cache_load(0);
//     while (b < 31 && cache_load(1u << b))
//         b++;

//     /* TODO: Find s, E, policy and write_allocate, then report them here. */
//     report(b, 0, 0, POLICY_LRU, 1);
// }

#include "solver.h"
#include <stdio.h>

// void solve(void)
// {
//     // 推断块偏移位数b
//     int b = 0;

//     cache_flush();
//     cache_load(0);

//     while (b < 31 && cache_load(1u << b))
//         b++;

//     // 推断是否采用写分配
//     cache_flush();
//     cache_store(0);
//     int write_allocate = cache_load(0);

//     // 临时输出，检查推断结果
//     printf("b = %d, write_allocate = %d\n",
//            b, write_allocate);

//     // s、E、policy尚未实现，暂时使用占位值
//     report(b, 0, 0, POLICY_LRU, write_allocate);
// }


void solve(void)
{
    // 推断块偏移位数b
    int b = 0;

    cache_flush();
    cache_load(0);

    while (b < 31 && cache_load(1u << b)) {
        b++;
    }

    // 推断是否采用写分配
    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    // 推断相联度E
    uint32_t stride = 1u << (b + 9);
    int E = 0;

    for (int n = 1; n <= 17; n++) {
        cache_flush();

        // 先将n个不同内存块装入Cache
        for (int i = 0; i < n; i++) {
            cache_load((uint32_t)i * stride);
        }

        // 再访问一遍，判断所有块是否仍在Cache中
        int all_hit = 1;

        for (int i = 0; i < n; i++) {
            if (!cache_load((uint32_t)i * stride)) {
                all_hit = 0;
                break;
            }
        }

        if (!all_hit) {
            E = n - 1;
            break;
        }
    }

    // 4. 推断组索引位数s
    int s = 0;

    for (int k = 0; k <= 9; k++) {
        uint32_t step = 1u << (b + k);

        cache_flush();

        // 读取E+1个不同的块
        for (int i = 0; i <= E; i++) {
            cache_load((uint32_t)i * step);
        }

        // 检查第二轮是否全部命中
        int all_hit = 1;

        for (int i = 0; i <= E; i++) {
            if (!cache_load((uint32_t)i * step)) {
                all_hit = 0;
                break;
            }
        }

        // 第一次超过一组容量时，k就是s
        if (!all_hit) {
            s = k;
            break;
        }
    }

    // 暂时输出调试信息
    printf("b=%d, s=%d, E=%d, write_allocate=%d\n", b, s, E, write_allocate);

    // 替换策略尚未实现，先用LRU占位
    // report(b, s, E, POLICY_LRU, write_allocate);

    // 推断替换策略
    int policy = POLICY_LRU;

    if (E > 1) {
        int seen_hit = 0;
        int seen_miss = 0;

        // 多次重复，用于识别RANDOM
        for (int trial = 0; trial < 400; trial++) {
            cache_flush();

            // 依次填满同一个组
            for (int i = 0; i < E; i++) {
                cache_load((uint32_t)i * stride);
            }

            // 再次访问块0
            cache_load(0);

            // 加载一个新块，触发替换
            cache_load((uint32_t)E * stride);

            // 检查块0是否仍然存在
            if (cache_load(0)) {
                seen_hit = 1;
            } else {
                seen_miss = 1;
            }

            // 同时出现hit和miss，说明是RANDOM
            if (seen_hit && seen_miss) {
                break;
            }
        }

        if (seen_hit && seen_miss) {
            policy = POLICY_RANDOM;
        } else if (seen_hit) {
            policy = POLICY_LRU;
        } else {
            policy = POLICY_FIFO;
        }
    }

    // 输出最终推断结果
    printf("b=%d, s=%d, E=%d, policy=%d, write_allocate=%d\n", b, s, E, policy, write_allocate);

    report(b, s, E, policy, write_allocate);
}
