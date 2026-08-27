#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;


long long countWays(const vector<int>& coins, int amount) {
    if (amount < 0) return 0;

    vector<long long> dp(amount + 1, 0);
    dp[0] = 1; 

    
    for (int coin : coins) {
        if (coin <= 0) throw invalid_argument("Coin denominations must be positive.");
        for (int j = coin; j <= amount; ++j) {
            dp[j] += dp[j - coin];
        }
    }
    return dp[amount];
}

int main() {
    int n, amount;

    cout << "Enter number of coin types: ";
    if (!(cin >> n) || n <= 0) {
        cerr << "Invalid number of coin types.\n";
        return 1;
    }

    vector<int> coins(n);
    cout << "Enter coin denominations: ";
    for (int i = 0; i < n; ++i) {
        if (!(cin >> coins[i]) || coins[i] <= 0) {
            cerr << "Invalid coin denomination.\n";
            return 1;
        }
    }

    cout << "Enter amount to make change for: ";
    if (!(cin >> amount) || amount < 0) {
        cerr << "Invalid amount.\n";
        return 1;
    }

    try {
        long long ways = countWays(coins, amount);
        cout << "Number of ways to make change for " << amount << " is: " << ways << endl;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
