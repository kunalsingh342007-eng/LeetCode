class Solution {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n=nums.size();
        vector<int>ans;
        vector<bool>visit(n+1,false);
        for(int i:nums){
            visit[i]=true;

        }
        for(int x=1;x<=n;x++){
            if(!visit[x]){
                ans.push_back(x);
            }
        }

return ans;

    }
};