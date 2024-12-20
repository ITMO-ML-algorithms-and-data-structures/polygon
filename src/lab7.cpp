class Solution {
public:
    int minimumOneBitOperations(int n) {
        int i = 32;
        while (i /= 2) {
            n ^= (n>>i);
        } return n;
    }
};

// runtime : 0ms