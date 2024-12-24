#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <unordered_map>

using namespace std;


class Solution {
public:
    long long minCost(vector<int>& basket1, vector<int>& basket2) {
        vector<int> elementsToSwap; 
        unordered_map<int, int> frequencyDifference; 
        int basketSize = basket1.size(); 

        int smallestElement = INT_MAX; 

        for (int i = 0; i < basketSize; ++i) {
            int elementFromFirstBasket = basket1[i];
            int elementFromSecondBasket = basket2[i];
            smallestElement = min(smallestElement, elementFromFirstBasket);
            smallestElement = min(smallestElement, elementFromSecondBasket);
            frequencyDifference[elementFromFirstBasket] += 1;
            frequencyDifference[elementFromSecondBasket] -= 1;
        }

        for (auto& elementFrequency : frequencyDifference) {
            int frequencyDifferenceValue = elementFrequency.second;
            int elementValue = elementFrequency.first;

            if (frequencyDifferenceValue % 2 != 0) {
                return -1;
            }

            for (int i = 0; i < abs(frequencyDifferenceValue) / 2; ++i) {
                elementsToSwap.push_back(elementValue);
            }
        }

        sort(elementsToSwap.begin(), elementsToSwap.end());
        int numberOfSwaps = elementsToSwap.size() / 2;

        long long totalMinimumCost = 0; 
        for (int i = 0; i < numberOfSwaps; ++i) {
            int costUsingCurrentElement = elementsToSwap[i];
            int costUsingSmallestElement = 2 * smallestElement;
            totalMinimumCost += min(costUsingSmallestElement, costUsingCurrentElement);
        }

        return totalMinimumCost;
    }
};