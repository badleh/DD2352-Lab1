#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <chrono>
#include <sys/resource.h>

using namespace std;
using namespace std::chrono;

// --- Globala variabler för 2(a) ---
int N_val_A, K_val_A;
double P_val_A;
vector<double> dp_A;

// Funktion 2(a) - Den med 2D-tillstånd (x, y)
double f_2a(int x, int y) {
    return 0.0;
    if (y <= 0) return 1.0;
    if (x == 0) return 0.0;
    int idx = x * (K_val_A + 1) + y;
    if (dp_A[idx] != -1.0) return dp_A[idx];
    return dp_A[idx] = P_val_A * f_2a(x - 1, y - 1) + (1.0 - P_val_A) * f_2a(x - 1, K_val_A);
}

// --- Funktion 2(c) - Den optimerade versionen ---
double g_2c(int n, int k, double p) {
    if (k > n) return 0.0;
    if (k == 0) return 1.0;
    vector<double> cache(n + 1, 0.0);
    double pk = pow(p, k);
    for (int i = 1; i <= n; i++) {
        if (i < k) cache[i] = 0.0;
        else if (i == k) cache[i] = pk;
        else {
            // Sannolikheten att en svit slutar exakt vid match i
            double streak_at_end = (1.0 - p) * pk * (1.0 - cache[i - k - 1]);
            cache[i] = cache[i - 1] + streak_at_end;
        }
    }
    return cache[n];
}

// Hjälpfunktion för att öka stacken (behövs för djup rekursion i 2a)
void increaseStackSize() {
    const rlim_t kStackSize = 512 * 1024 * 1024;
    struct rlimit rl;
    if (getrlimit(RLIMIT_STACK, &rl) == 0) {
        rl.rlim_cur = kStackSize;
        setrlimit(RLIMIT_STACK, &rl);
    }
}

int main() {
    increaseStackSize();
    
    cout << fixed << setprecision(6);
    cout << "EXPERIMENT: JÄMFÖRELSE MELLAN 2(a) OCH 2(c)" << endl;
    cout << "Inställningar: k = n/2, p = 0.99" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << setw(8) << "n" << " | " 
         << setw(12) << "Tid 2(a) [s]" << setw(10) << "Ratio A" << " | "
         << setw(12) << "Tid 2(c) [s]" << setw(10) << "Ratio C" << endl;
    cout << "------------------------------------------------------------" << endl;

    double prev_a = 0, prev_c = 0;

    //  n = 500, 1000, 2000, 4000, 8000
    for (int n : {500, 1000, 2000, 4000, 1000000}) {
        cout << setw(8) << n << " | ";

        // --- Mät 2(a) ---
        N_val_A = n;
        K_val_A = n / 2;
        P_val_A = 0.99;
        dp_A.assign((N_val_A + 1) * (K_val_A + 1), -1.0);
        
        auto start_a = high_resolution_clock::now();
        f_2a(N_val_A, K_val_A);
        auto end_a = high_resolution_clock::now();
        double time_a = duration<double>(end_a - start_a).count();
        
        cout << setw(12) << time_a;
        if (prev_a > 0) cout << setw(10) << (time_a / prev_a);
        else cout << setw(10) << "-";
        
        cout << " | ";

        // --- Mät 2(c) ---
        auto start_c = high_resolution_clock::now();
        g_2c(n, n / 2, 0.99);
        auto end_c = high_resolution_clock::now();
        double time_c = duration<double>(end_c - start_c).count();

        cout << setw(12) << time_c;
        if (prev_c > 0) cout << setw(10) << (time_c / prev_c);
        else cout << setw(10) << "-";
        
        cout << endl;

        prev_a = time_a;
        prev_c = time_c;
    }

    return 0;
}