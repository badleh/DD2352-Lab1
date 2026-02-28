#include <iostream>
#include <map>
#include <cmath>
#include <iomanip>

using namespace std;

int n, k;
double p;
vector<double> cache; //memo table

double g(int x) {
    if (x < k) {
        return 0.0;
    }
    if (x == k) {
        return pow(p, k);
    }
    if (cache.find(x) != cache.end()) {
        return cache[x];
    }
    
    double result = g(x - 1) + pow(p, k) * (1 - p) * (1 - g(x - k - 1));
    cache[x] = result;
    return result;
}

int main() {
    cin >> n;
    cin >> k;
    cin >> p;
    
    cout << setprecision(15) << g(n) << endl;
    
    return 0;
}

 