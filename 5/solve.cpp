#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "sat.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        puts("solve файл.cnf [uniq] [ширина]");
        return 1;
    }
    int n = 0;
    Cnf cnf;
    if (!read_dimacs(argv[1], n, cnf)) {
        puts("не удалось прочитать файл");
        return 1;
    }
    bool uniq = false;
    int width = 0;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "uniq") == 0) {
            uniq = true;
        } else {
            width = atoi(argv[i]);
        }
    }
    std::vector<int> val(n + 1, 0);
    if (!solve_cnf(cnf, val)) {
        puts("UNSAT");
        return 0;
    }
    puts("SAT");
    printf("v");
    for (int v = 1; v <= n; v++) printf(" %d", val[v] * v);
    puts(" 0");
    if (width > 0) {
        for (int v = 1; v <= n; v++) {
            putchar(val[v] > 0 ? '*' : '.');
            if (v % width == 0) putchar('\n');
        }
    }
    if (uniq) {
        std::vector<int> block;
        for (int v = 1; v <= n; v++) block.push_back(-val[v] * v);
        cnf.push_back(block);
        std::vector<int> val2(n + 1, 0);
        if (solve_cnf(cnf, val2)) {
            puts("есть другое решение");
        } else {
            puts("решение единственное");
        }
    }
    return 0;
}
