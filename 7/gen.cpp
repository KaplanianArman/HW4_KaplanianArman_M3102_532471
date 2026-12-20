#include <cstdio>
#include <cstdlib>
#include <vector>

struct Builder {
    int vars = 0;
    std::vector<std::vector<int>> cnf;

    int fresh() {
        return ++vars;
    }

    int gate_and(int a, int b) {
        int v = fresh();
        cnf.push_back({-v, a});
        cnf.push_back({-v, b});
        cnf.push_back({v, -a, -b});
        return v;
    }

    int gate_or(int a, int b) {
        int v = fresh();
        cnf.push_back({v, -a});
        cnf.push_back({v, -b});
        cnf.push_back({-v, a, b});
        return v;
    }

    int gate_xor(int a, int b) {
        int v = fresh();
        cnf.push_back({-v, a, b});
        cnf.push_back({-v, -a, -b});
        cnf.push_back({v, -a, b});
        cnf.push_back({v, a, -b});
        return v;
    }
};

int or_tree(Builder& b, std::vector<int> level) {
    while (level.size() > 1) {
        std::vector<int> next;
        for (size_t i = 0; i + 1 < level.size(); i += 2) {
            next.push_back(b.gate_or(level[i], level[i + 1]));
        }
        if (level.size() % 2 == 1) next.push_back(level.back());
        level = next;
    }
    return level[0];
}

void build(int n, bool fixed, const char* path) {
    Builder b;
    std::vector<int> x;
    for (int i = 0; i < n; i++) x.push_back(b.fresh());
    int z = b.fresh();
    b.cnf.push_back({-z});
    int one = 0;
    if (fixed) {
        one = b.fresh();
        b.cnf.push_back({one});
    }
    std::vector<int> left(x.begin(), x.end() - 1);
    left.push_back(z);
    std::vector<int> right = x;
    if (fixed) {
        for (int i = 0; i < n; i++) right[i] = b.gate_and(x[i], i == n - 1 ? z : one);
    }
    std::vector<int> d;
    for (int i = 0; i < n; i++) d.push_back(b.gate_xor(left[i], right[i]));
    int out = or_tree(b, d);
    b.cnf.push_back({out});
    FILE* f = fopen(path, "w");
    fprintf(f, "p cnf %d %d\n", b.vars, (int)b.cnf.size());
    for (const auto& c : b.cnf) {
        for (int l : c) fprintf(f, "%d ", l);
        fprintf(f, "0\n");
    }
    fclose(f);
    printf("%s: переменных %d, дизъюнктов %d\n", path, b.vars, (int)b.cnf.size());
}

int main(int argc, char** argv) {
    int n = argc > 1 ? atoi(argv[1]) : 4;
    build(n, false, "miter1.cnf");
    build(n, true, "miter2.cnf");
    return 0;
}
