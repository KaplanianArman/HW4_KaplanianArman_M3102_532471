#pragma once
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using Cnf = std::vector<std::vector<int>>;

inline bool read_dimacs(const char* path, int& n, Cnf& cnf) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    std::vector<int> cur;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == 'c') continue;
        std::istringstream s(line);
        if (line[0] == 'p') {
            std::string p, f;
            int m;
            s >> p >> f >> n >> m;
            continue;
        }
        for (int l; s >> l;) {
            if (l == 0) {
                cnf.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(l);
            }
        }
    }
    return true;
}

inline bool propagate(const Cnf& cnf, std::vector<int>& val) {
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& c : cnf) {
            int free_lit = 0;
            int free_count = 0;
            bool satisfied = false;
            for (int l : c) {
                int v = val[std::abs(l)];
                if (v == 0) {
                    free_lit = l;
                    free_count++;
                } else if ((l > 0) == (v > 0)) {
                    satisfied = true;
                    break;
                }
            }
            if (satisfied) continue;
            if (free_count == 0) return false;
            if (free_count == 1) {
                val[std::abs(free_lit)] = free_lit > 0 ? 1 : -1;
                changed = true;
            }
        }
    }
    return true;
}

inline bool solve_cnf(const Cnf& cnf, std::vector<int>& val) {
    if (!propagate(cnf, val)) return false;
    int pick = 0;
    for (size_t v = 1; v < val.size(); v++) {
        if (val[v] == 0) {
            pick = v;
            break;
        }
    }
    if (pick == 0) return true;
    for (int s : {1, -1}) {
        std::vector<int> copy = val;
        copy[pick] = s;
        if (solve_cnf(cnf, copy)) {
            val = copy;
            return true;
        }
    }
    return false;
}
