class Solution {
public:
    int mod = 1e9 + 7;
    int N, M, K;
    int dp[51][101][51];

    int numOfArrays(int n, int m, int k) {
        N = n;
        M = m;
        K = k;

        memset(dp, -1, sizeof(dp));

        return solve(0, 0, 0);
    }

private:
    int solve(int i, int maxiS, int cost) {
        if(cost > K) return 0;

        if(i == N) {
            if(cost == K) return 1;
            return 0;
        }

        if(dp[i][maxiS][cost] != -1)
            return dp[i][maxiS][cost];

        long long res = 0;

        for(int j = 1; j <= M; j++) {
            if(j > maxiS) {
                res += solve(i + 1, j, cost + 1);
            }
            else {
                res += solve(i + 1, maxiS, cost);
            }

            res %= mod;
        }

        return dp[i][maxiS][cost] = res;
    }
};