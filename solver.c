/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"


void solve(void)
{
    int b = 0;
    int s = 0;
    int E = 0;
    int policy = POLICY_LRU;
    int write_allocate;
    int i, n, d, r;
    int all_hit;
    int hit_a = 0, hit_b = 0;
    uint32_t stride;

    // 1. Block offset bits
    cache_flush();
    cache_load(0);

    while (b < 31 && cache_load(1u << b))
        b++;

    // 2. Associativity
    stride = 1u << (b + 9);

    for (n = 1; n <= 17; n++)
    {
        cache_flush();

        for (i = 0; i < n; i++)
            cache_load(i * stride);

        all_hit = 1;

        for (i = 0; i < n; i++)
        {
            if (!cache_load(i * stride))
            {
                all_hit = 0;
                break;
            }
        }

        if (!all_hit)
        {
            E = n - 1;
            break;
        }
    }

    // 3. Set index bits
    for (d = 1; d <= 9; d++)
    {
        stride = 1u << (b + d);

        cache_flush();

        for (i = 0; i <= E; i++)
            cache_load(i * stride);

        all_hit = 1;

        for (i = 0; i <= E; i++)
        {
            if (!cache_load(i * stride))
            {
                all_hit = 0;
                break;
            }
        }

        if (!all_hit)
        {
            s = d;
            break;
        }
    }

    // 4. Write allocation
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    // 5. Replacement policy
    stride = 1u << (b + s);

    if (E > 1)
    {
        for (r = 0; r < 256; r++)
        {
            // Test whether block A survives
            cache_flush();

            for (i = 0; i < E; i++)
                cache_load(i * stride);

            cache_load(0);
            cache_load(E * stride);

            hit_a += cache_load(0);

            // Independently test whether block B survives
            cache_flush();

            for (i = 0; i < E; i++)
                cache_load(i * stride);

            cache_load(0);
            cache_load(E * stride);

            hit_b += cache_load(stride);
        }

        if (hit_a == 256 && hit_b == 0)
            policy = POLICY_LRU;
        else if (hit_a == 0 && hit_b == 256)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    // 6. Report results
    report(b, s, E, policy, write_allocate);
}
