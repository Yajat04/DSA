class Solution {
    // observations:
    // starting the bub is off
    // the bulbs which are toggled even times are remained off
    // ex: 4 times: off -> on -> off -> on -> off
    // hence the bulbs which are toggled odd times are on at the end of the n rounds
    // for n bulbs the the xth bulbs which will be on are the ones which have odd number of factors
    // As the factors of a number exist in pairs like : 
    // for 12th bulb : (1,12), (3,4), (6,2) hence 6 factors (even), for the rounds of these factors the 12th bulb will be toggled as it is multiple of them
    // and hence they toggle off -> on -> off for each pair on the respective rounds like at 1 its on but the 12th round will cancel it, similarly 4 cancels 3 and 6 cancels 2 hence 12 goes off at the end
    // therefore, only the perfect squares allow the number of factors to be odd numbered, Ex: 9 : (1, 9), (3, 3)
    // 3 factors: 1, 3, 9 since 3 repeats, no cancel for 3
    // hence for n bulbs those bulbs remain on which are at position of perfect square 
    // the number perfect squares exist from 1 to n is sqrt(n)  
public:
    int bulbSwitch(int n) {
        return int(sqrt(n));
    }
};