#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int m, n;
    if (!(cin >> m >> n)) return 0;

    vector<vector<int>> p(m, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> p[i][j];
        }
    }

    for (int r = 0; r < 3 * m; ++r) {
        for (int c = 0; c < 3 * n; ++c) {
            int i = r / 3;
            int j = c / 3;
            int dr = r % 3;
            int dc = c % 3;

            if (dr == 1 && dc == 1) {
                cout << p[i][j] << (c == 3 * n - 1 ? "" : " ");
                continue;
            }

            vector<int> A, B;
            // Check nearby center points. 
            // Center points are at (3*ni+1, 3*nj+1).
            // We only need to check ni in [i-1, i+1] and nj in [j-1, j+1].
            for (int ni = i - 1; ni <= i + 1; ++ni) {
                for (int nj = j - 1; nj <= j + 1; ++nj) {
                    if (ni >= 0 && ni < m && nj >= 0 && nj < n) {
                        int cr = 3 * ni + 1;
                        int cc = 3 * nj + 1;
                        int dist = abs(r - cr) + abs(c - cc);
                        if (dist == 1) {
                            A.push_back(p[ni][nj]);
                        } else if (dist == 2) {
                            B.push_back(p[ni][nj]);
                        }
                    }
                }
            }

            double val = 0;
            if (A.empty() && !B.empty()) {
                double sumB = 0;
                for (int x : B) sumB += x;
                val = sumB / B.size();
            } else if (!A.empty() && B.empty()) {
                double sumA = 0;
                for (int x : A) sumA += x;
                val = sumA / A.size();
            } else if (!A.empty() && !B.empty()) {
                double sumA = 0;
                for (int x : A) sumA += x;
                double sumB = 0;
                for (int x : B) sumB += x;
                val = (sumA / A.size()) * 0.8 + (sumB / B.size()) * 0.2;
            }

            int res = (int)floor(val + 1e-9);
            if (res < 0) res = 0;
            if (res > 100) res = 100;
            cout << res << (c == 3 * n - 1 ? "" : " ");
        }
        cout << "\n";
    }

    return 0;
}
