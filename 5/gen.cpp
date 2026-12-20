#include <cstdio>

#include "mines.h"

void write_file(const char* path, const std::vector<Hint>& hints) {
    Cnf cnf;
    for (const Hint& h : hints) cnf.push_back({-var_of(h.row, h.col)});
    for (const Hint& h : hints) {
        Cnf c = hint_clauses(h);
        cnf.insert(cnf.end(), c.begin(), c.end());
    }
    FILE* f = fopen(path, "w");
    fprintf(f, "p cnf 16 %d\n", (int)cnf.size());
    for (const auto& c : cnf) {
        for (int l : c) fprintf(f, "%d ", l);
        fprintf(f, "0\n");
    }
    fclose(f);
    printf("%s: переменных 16, дизъюнктов %d\n", path, (int)cnf.size());
}

int main() {
    std::vector<Hint> hints = field();
    write_file("mines.cnf", hints);
    hints[3].k = 0;
    write_file("mines_changed.cnf", hints);
    return 0;
}
