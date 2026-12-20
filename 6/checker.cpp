#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using Clause = std::set<int>;

std::string show(const Clause& c) {
    if (c.empty()) return "[]";
    std::string s;
    for (int l : c) s += (s.empty() ? "" : " ") + std::to_string(l);
    return s;
}

Clause read_clause(const std::string& text) {
    std::istringstream in(text);
    Clause c;
    for (int l; in >> l && l != 0;) c.insert(l);
    return c;
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cout << "checker файл\n";
        return 2;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cout << "не удалось открыть файл\n";
        return 2;
    }
    std::string line;
    std::getline(in, line);
    std::istringstream header(line);
    std::string p, cnf;
    int vars = 0;
    int count = 0;
    header >> p >> cnf >> vars >> count;
    std::vector<Clause> clauses(1);
    for (int i = 0; i < count; i++) {
        std::getline(in, line);
        clauses.push_back(read_clause(line));
    }
    bool ok = true;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        int number = clauses.size();
        size_t colon = line.find(':');
        if (colon == std::string::npos) {
            std::cout << "шаг " << number << ": нет двоеточия\n";
            ok = false;
            clauses.push_back(Clause());
            continue;
        }
        Clause c = read_clause(line.substr(0, colon));
        std::istringstream parents(line.substr(colon + 1));
        int p1 = 0;
        int p2 = 0;
        parents >> p1 >> p2;
        std::cout << "шаг " << number << ": " << show(c) << " из " << p1 << ", " << p2 << ": ";
        if (p1 < 1 || p2 < 1 || p1 >= number || p2 >= number) {
            std::cout << "неверно, родителя с таким номером нет\n";
            ok = false;
            clauses.push_back(c);
            continue;
        }
        std::vector<Clause> options;
        for (int l : clauses[p1]) {
            if (!clauses[p2].count(-l)) continue;
            Clause r = clauses[p1];
            r.erase(l);
            for (int x : clauses[p2]) {
                if (x != -l) r.insert(x);
            }
            options.push_back(r);
        }
        bool match = false;
        for (const Clause& r : options) {
            if (r == c) match = true;
        }
        if (match) {
            std::cout << "верно\n";
        } else if (options.empty()) {
            std::cout << "неверно, у родителей нет противоположных литералов\n";
            ok = false;
        } else {
            std::cout << "неверно, резольвента: " << show(options[0]) << "\n";
            ok = false;
        }
        clauses.push_back(c);
    }
    if (!ok) {
        std::cout << "итог: вывод неверный\n";
        return 1;
    }
    if (clauses.size() <= 1 || !clauses.back().empty()) {
        std::cout << "итог: шаги верные, но пустой дизъюнкт не получен\n";
        return 1;
    }
    std::cout << "итог: вывод верный, получен пустой дизъюнкт\n";
    return 0;
}
