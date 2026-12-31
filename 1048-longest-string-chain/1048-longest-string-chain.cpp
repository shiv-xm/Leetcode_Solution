class Solution {
public:
    int longestStrChain(vector<string>& words) {
        int n = words.size();

        sort(words.begin(), words.end(), [](string a, string b){
            return a.size() < b.size();
        });

        vector<int> dp(n, 1);
        int maxLis = 1;

        for(int i = 0; i < n; i++){
            for(int j = 0; j < i; j++){
                if(CheckP(words[j], words[i])){
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            maxLis = max(maxLis, dp[i]);
        }

        return maxLis;
    }

private:
    bool CheckP(string w1, string w2){
        int a = w1.size();
        int b = w2.size();

        if(b != a + 1) return false;

        int i = 0, j = 0;

        while(i < a && j < b){
            if(w1[i] == w2[j]){
                i++;
            }
            j++;
        }

        return i == a;
    }
};