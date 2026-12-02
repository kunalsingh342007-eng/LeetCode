class Solution {

private:
    vector<int>parent;
    vector<int>rank;
    
    int find(int x){
        if(parent[x]!=x){
            parent[x]=find(parent[x]);}

                return parent[x];}

    void unite(int a,int b){
        int rootA=find(a);
        int rootB=find(b);
            if(rootA==rootB){
                return;}

            if(rank[rootA]<rank[rootB]){
                parent[rootA]=rootB;
                }
            else if(rank[rootA]>rank[rootB]){
                parent[rootB]=rootA;
            }
            else{
                    parent[rootB]=rootA;
                    rank[rootA]++;
                }
            }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n=s.size();
        parent.resize(n);
        rank.resize(n,0);

        for(int i=0;i<n;i++){
            parent[i]=i;
        }

        for(auto&p:pairs){
            unite(p[0],p[1]);
        }

        unordered_map<int,vector<int>>component;

        for(int i=0;i<n;i++){
            component[find(i)].push_back(i);
        }

        for(auto&entry:component){
            vector<int>&indices=entry.second;
            string chars="";

            for(int idx:indices){
                chars += s[idx];
            }
            sort(chars.begin(),chars.end());

            for(int j=0;j<indices.size();j++){
                s[indices[j]]=chars[j];
            }
        }
return s;


        
            
        
    }
};