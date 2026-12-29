struct Solution
{
    using u32 = std::uint32_t;
    inline static constexpr int kMaxN = 22;
    inline static int dp[1u << kMaxN];
    static int maxProfit(
        u32 n,
        const std::vector<std::vector<int>>& edges,
        std::vector<int>& s)
    {
        if (edges.empty())
        {
            std::ranges::sort(s);
            int profit = 0;
            for (int pos = 1; int score : s)
            {
                profit += score * pos++;
            }
            return profit;
        }
        int weight[kMaxN];
        u32 deps[kMaxN]{};
        {
            u32 req[kMaxN]{};
            for (const auto& edge : edges)
            {
                req[edge[1]] |= 1u << edge[0];
            }
            for (u32 k = 0; k != n; ++k)
            {
                for (u32 i = 0; i != n; ++i)
                {
                    if (req[i] & (1u << k))
                    {
                        req[i] |= req[k];
                    }
                }
            }
            u32 groups[kMaxN]{};
            for (u32 i = 0; i != n; ++i)
            {
                groups[std::popcount(req[i])] |= 1u << i;
            }
            u32 bit[kMaxN];
            for (u32 count = 0, rank = 0; count != n; ++count)
            {
                for (u32 x = groups[count]; x; x &= x - 1)
                {
                    u32 i = std::countr_zero(x);
                    bit[i] = 1u << rank;
                    weight[rank] = s[i];
                    for (u32 y = req[i]; y; y &= y - 1)
                    {
                        deps[rank] |= bit[std::countr_zero(y)];
                    }
                    ++rank;
                }
            }
        }
        u32 required[33]{};
        const u32 all = (1u << n) - 1;
        for (u32 visited = 0, last = 0; visited != all;)
        {
            {
                u32 i = std::countr_one(visited);
                u32 higher = last & (visited + 1);
                required[i] = deps[i] | required[std::countr_zero(higher)];
                last = higher | (1u << i);
                visited = last | required[i];
            }
            int best = 0;
            int pos = std::popcount(visited);
            for (u32 x = last; x; x &= x - 1)
            {
                u32 j = std::countr_zero(x);
                u32 previous = visited ^ (1u << j);
                best = std::max(best, dp[previous] + weight[j] * pos);
            }
            dp[visited] = best;
        }
        return dp[all];
    }
};