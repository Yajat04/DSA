class Solution {
    // Note: XOR with same num twice results in the same number
public:
    int flipLights(int n, int presses) {

        // All 4 buttons can either be pressed an ODD or EVEN number of times.
        // 1 = button is pressed an odd number of times.
        // 0 = button is pressed an even number of times.
        //
        // Therefore, 4 buttons give us 2^4 = 16 possible combinations.
        //
        // mask ranges from 0 to 15:
        // 0000, 0001, 0010, ..., 1111.
        //
        // Each bit represents one button:
        // Bit 0 (value 1) = Button 1 (flips all bulbs)
        // Bit 1 (value 2) = Button 2 (flips even-numbered bulbs)
        // Bit 2 (value 4) = Button 3 (flips odd-numbered bulbs)
        // Bit 3 (value 8) = Button 4 (flips bulbs 1, 4, 7, 10, ...)


        // The bulb pattern repeats every 6 positions:
        // Button 1: period 1 (all bulbs)
        // Button 2 and 3: period 2
        // Button 4: period 3
        //
        // LCM(1, 2, 3) = 6.
        //
        // Hence, if the first 6 bulbs are identical in two configurations,
        // all remaining bulbs will also be identical.
        //
        // So we only need to simulate min(n, 6) bulbs.

        int m = min(n, 6);

        // Stores distinct final bulb configurations.
        // set automatically ignores duplicate strings.
        set<string> st;


        // Enumerate all 16 possible combinations of button parities.
        for(int mask = 0; mask < 16; mask++){

            // Count how many buttons are pressed an ODD number of times.
            //
            // Example:
            // mask = 1010
            // cnt = 2
            //
            // This means two buttons must be pressed an odd number of times.

            int cnt = __builtin_popcount(mask);
            // Check whether this combination is possible using
            // EXACTLY 'presses' operations.
            //
            // Each button selected in the mask needs at least 1 press. (min odd times = 1)
            // A button pressed (k)odd times results in equivalence to pressing it once as the (k-1) evens are cancelled out
            // Therefore, cnt cannot exceed presses.
            //
            // Any additional presses must come in pairs (even times) because:
            // Pressing the same button twice cancels its effect.
            //
            // Hence, (presses - cnt) must be even.

            if(cnt > presses || (presses - cnt) % 2 != 0)
                continue;


            // Initially, all bulbs are ON.
            // We simulate only the first m bulbs.
            string s = "";


            // i represents the actual bulb number (1-based indexing), for each mask
            for(int i = 1; i <= m; i++){

                int bulb = 1;  // Initially ON. curr bulb

                //The order of button presses does not matter, therefore we talk in respect of overall presses

                // Check bit 0: Button 1.
                // Button 1 flips every bulb.
                //
                // (mask & 1) checks whether the rightmost bit is 1.
                if(mask & 1)
                    bulb ^= 1;


                // Check bit 1: Button 2.
                // Button 2 flips even-numbered bulbs.
                //
                // mask & 2 checks whether the second bit is 1.
                if((mask & 2) && i % 2 == 0)
                    bulb ^= 1;


                // Check bit 2: Button 3.
                // Button 3 flips odd-numbered bulbs.
                //
                // mask & 4 checks whether the third bit is 1.
                if((mask & 4) && i % 2 == 1)
                    bulb ^= 1;


                // Check bit 3: Button 4.
                // Button 4 flips bulbs 1, 4, 7, 10, ...
                //
                // These positions satisfy (i - 1) % 3 == 0.
                //
                // mask & 8 checks whether the fourth bit is 1.
                if((mask & 8) && (i - 1) % 3 == 0)
                    bulb ^= 1;


                // Store the final state of this bulb.
                s += to_string(bulb);
            }


            // Insert the resulting configuration.
            // If another combination produces the same configuration,
            // set will automatically ignore the duplicate.
            st.insert(s);
        }


        // Number of distinct final configurations.
        return st.size();
    }
};