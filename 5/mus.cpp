#include <cstdio>

#include "mines.h"

bool satisfiable(const std::vector<Hint>& hints, int mask) {
    Cnf cnf;
    for (size_t i = 0; i < hints.size(); i++) {
        if (!((mask >> i) & 1)) continue;
        cnf.push_back({-var_of(hints[i].row, hints[i].col)});
        Cnf c = hint_clauses(hints[i]);
        cnf.insert(cnf.end(), c.begin(), c.end());
    }
    std::vector<int> val(17, 0);
    return solve_cnf(cnf, val);
}

int main() {
    const char* cols[] = {"а", "б", "в", "г"};
    std::vector<Hint> hints = field();
    hints[3].k = 0;
    int m = hints.size();
    for (int mask = 1; mask < (1 << m); mask++) {
        if (satisfiable(hints, mask)) continue;
        bool minimal = true;
        for (int i = 0; i < m; i++) {
            if (((mask >> i) & 1) && !satisfiable(hints, mask ^ (1 << i))) minimal = false;
        }
        if (!minimal) continue;
        for (int i = 0; i < m; i++) {
            if ((mask >> i) & 1) printf("%s%d=%d ", cols[hints[i].col - 1], hints[i].row, hints[i].k);
        }
        printf("\n");
    }
    return 0;
}
