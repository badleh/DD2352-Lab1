#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

int n, k;
double p;
vector<vector<double>> dp;     // stores computed values
vector<vector<bool>> visited;  // marks computed states

double f(int x, int y) {

    // Base cases
    if (y <= 0) return 1.0;
    if (x == 0) return 0.0;

    // If already computed
    if (visited[x][y]) return dp[x][y];

    visited[x][y] = true;

    // Recurrence
    dp[x][y] = p * f(x - 1, y - 1)
             + (1 - p) * f(x - 1, k);

    return dp[x][y];
}

int main() {
    cin >> n >> k >> p;

    dp.resize(n + 1, vector<double>(k + 1, 0.0));
    visited.resize(n + 1, vector<bool>(k + 1, false));

    double answer = f(n, k);

    cout << fixed << setprecision(100) << answer << endl;
    return 0;
}
