class Solution {
public:
    bool canAliceWin(int n) {
        int i = 10;
        while(n > 0 && i > 0 && n >= i){
            n -= i;
            i--;
        }

        if(i > 0 && i % 2 == 0) return false;
        return true;
    }
};