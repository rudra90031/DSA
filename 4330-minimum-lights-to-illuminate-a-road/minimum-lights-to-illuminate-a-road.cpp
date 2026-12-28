class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> seen(n);
        for(int i=0;i<n;i++) {
            if(!lights[i]) continue;
            int l = max(0, i - lights[i]);
            int r = min(n - 1, i + lights[i]);
            seen[l]++;
            if(r + 1 < n) seen [r + 1]--;
        }
        int cur = 0, ans = 0;
        for (int i=0;i<n;i++){
            cur += seen[i];
            if(cur == 0){
                ans++;
                cur = 1;
                if(i + 3 < n)
                    seen[i + 3]--;
            }
        }
        return ans;
    }
};