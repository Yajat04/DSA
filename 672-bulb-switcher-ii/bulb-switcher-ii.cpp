class Solution {
    // bitset drawback : provide const size on compile time (dynamic size not permitted)
    void allPresses(bitset <1000> bulbs, int presses, bitset <1000> &flipAll, 
                    bitset <1000> &flipEven, bitset <1000> &flipOdd, 
                    bitset <1000> &flipCustom, set <string> &st, vector<set<string>> &vis){
        if(presses == 0){
            if(st.count(bulbs.to_string()) == 0) st.insert(bulbs.to_string());
            return;
        }

        string s = bulbs.to_string();
        if(vis[presses].count(s)) return; // if the current biset already in the set of the remaing presses then no need to go futher and perform same actions again
        vis[presses].insert(s); //prune

        allPresses(bulbs ^ flipAll, presses-1, flipAll, flipEven, flipOdd, flipCustom, st, vis);
        allPresses(bulbs ^ flipEven, presses-1, flipAll, flipEven, flipOdd, flipCustom, st, vis);
        allPresses(bulbs ^ flipOdd, presses-1, flipAll, flipEven, flipOdd, flipCustom, st, vis);
        allPresses(bulbs ^ flipCustom, presses-1, flipAll, flipEven, flipOdd, flipCustom, st, vis);
    }
public:
    int flipLights(int n, int presses) {
        bitset <1000> bulbs, flipAll, flipEven, flipOdd, flipCustom;
        for(int i = 0; i < n; i++) bulbs[i] = 1;

        //prepare masks, as per the first n bits only (may not be all 1000)
        for(int i = 0; i < n; i++) flipAll[i] = 1;
        for(int i = 0; i < n; i += 2) flipEven[i] = 1;
        for(int i = 1; i < n; i += 2) flipOdd[i] = 1;
        for(int i = 0; 3*i < n; i++) flipCustom[3*i] = 1; // here we took 0 based indexing for bulbs instead of 1 to n

        set <string> st;
        vector<set<string>> vis(presses + 1);
        //Think of vis as one separate set for every possible number of remaining presses.
        allPresses(bulbs, presses, flipAll, flipEven, flipOdd, flipCustom, st, vis);

        return st.size();
    }
};