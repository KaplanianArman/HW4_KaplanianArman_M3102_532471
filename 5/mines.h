#pragma once
#include <vector>

#include "sat.h"

struct Hint {
    int row;
    int col;
    int k;
};

inline int var_of(int row, int col) {
    return 4 * (row - 1) + col;
}

inline std::vector<Hint> field() {
    return {{2, 2, 3}, {2, 3, 1}, {2, 4, 1}, {3, 2, 1}, {3, 3, 0}, {3, 4, 0}, {4, 2, 1}, {4, 3, 0}, {4, 4, 0}};
}

inline std::vector<int> neighbors(int row, int col) {
    std::vector<int> result;
    for (int a = row - 1; a <= row + 1; a++) {
        for (int b = col - 1; b <= col + 1; b++) {
            if ((a != row || b != col) && a >= 1 && a <= 4 && b >= 1 && b <= 4) {
                result.push_back(var_of(a, b));
            }
        }
    }
    return result;
}

inline void choose(const std::vector<int>& items, int size, size_t start, std::vector<int>& cur, int sign, Cnf& out) {
    if ((int)cur.size() == size) {
        out.push_back(cur);
        return;
    }
    for (size_t i = start; i < items.size(); i++) {
        cur.push_back(sign * items[i]);
        choose(items, size, i + 1, cur, sign, out);
        cur.pop_back();
    }
}

inline Cnf hint_clauses(const Hint& h) {
    std::vector<int> nb = neighbors(h.row, h.col);
    Cnf out;
    std::vector<int> cur;
    choose(nb, h.k + 1, 0, cur, -1, out);
    choose(nb, (int)nb.size() - h.k + 1, 0, cur, 1, out);
    return out;
}
