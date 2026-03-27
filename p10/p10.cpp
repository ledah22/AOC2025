#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <iostream>
#include <unordered_set>

static const size_t max_ligths {12};

struct Machine {
    std::bitset<max_ligths> goal;
    std::vector<std::bitset<max_ligths>> buttons;
    std::array<uint16_t, max_ligths> joltages;
    size_t sz {max_ligths};
};

struct JoltagesHash {
    std::size_t operator()(const std::array<uint16_t, max_ligths>& a) const {
        std::size_t h = 0;
        for (auto v : a) {
            // mix in each value
            std::size_t hv = std::hash<uint16_t>{}(v);
            // classic hash combine
            h ^= hv + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        }
        return h;
    }
};

struct JoltagesEq {
    bool operator()(const std::array<uint16_t, max_ligths>& a,
                    const std::array<uint16_t, max_ligths>& b) const {
        return a == b;
    }
};

uint64_t solve_machine(Machine& m) {
    uint64_t curr_res {};
    std::vector<std::bitset<max_ligths>> curr_products;
    curr_products.push_back(std::bitset<max_ligths>{});
    if (m.goal == curr_products.back()) return curr_res;
    while (!curr_products.empty()) {
        ++curr_res;
        std::vector<std::bitset<max_ligths>> next_products;
        for (auto curr_prod : curr_products) {
            //printf("Curr res is %llu, product is %s\n", curr_res, curr_prod.to_string().c_str());
            for(auto& button : m.buttons) {
                //printf("Checking button %s\n", button.to_string().c_str());
                std::bitset<max_ligths> temp_prod {curr_prod};
                for (size_t ind {}; ind < m.sz; ++ind) {
                    if (button.test(ind)) {
                        temp_prod.flip(ind);
                    }
                }
                if (temp_prod == m.goal) {
                    //printf("Goal reached!\n");
                    return curr_res;
                }
                //printf("Adding product %s\n", temp_prod.to_string().c_str());
                next_products.push_back(temp_prod);
            }
        }

        //printf("Continuing the hassle...\n");
        curr_products = next_products;
    }

    return curr_res;
}

uint64_t solve_machine_joltages(Machine& m, std::unordered_set<std::array<uint16_t, max_ligths>, JoltagesHash, JoltagesEq>& used) {
    uint64_t curr_res {};
    std::vector<std::array<uint16_t, max_ligths>> curr_products;
    curr_products.push_back(std::array<uint16_t, max_ligths>{});
    if (m.joltages == curr_products.back()) return curr_res;
    while (!curr_products.empty()) {
        ++curr_res;
        std::vector<std::array<uint16_t, max_ligths>> next_products;
        for (auto curr_prod : curr_products) {
            //printf("Curr res is %llu, product is %s\n", curr_res, curr_prod.to_string().c_str());
            for(auto& button : m.buttons) {
                //printf("Checking button %s\n", button.to_string().c_str());
                std::array<uint16_t, max_ligths> temp_prod {curr_prod};
                bool no_prod_exceed_jolt {true};
                for (size_t ind {}; ind < m.sz; ++ind) {
                    if (button.test(ind)) {
                        ++temp_prod.at(ind);
                        if (temp_prod.at(ind) > m.joltages.at(ind)) {
                            no_prod_exceed_jolt = false;
                        }
                    }
                }
                if (temp_prod == m.joltages) {
                    //printf("Goal reached!\n");
                    return curr_res;
                }
                //printf("Adding product %s\n", temp_prod.to_string().c_str());
                if (no_prod_exceed_jolt && used.insert(temp_prod).second) {
                    next_products.push_back(temp_prod);
                    used.insert(temp_prod);
                } else {
                    //printf("Excluded this option\n");
                }
            }
        }

        //printf("Continuing the hassle...\n");
        curr_products = next_products;
    }

    return curr_res;
}

int main () {
    std::string temp_line;
    std::ifstream file ("input10.txt");
    uint64_t sol1 {};
    uint64_t sol2 {};
    std::unordered_set<std::array<uint16_t, max_ligths>, JoltagesHash, JoltagesEq> used {};

    while(getline(file, temp_line)) {
        std::stringstream ss(temp_line);
        std::string tmp;
        ss>>tmp;
        size_t curr_sz {};
        Machine m {};
        for(auto c: tmp) {
            if (c=='.' || c=='#') {
                if (c=='#') {
                    m.goal.set(curr_sz);
                }
                ++curr_sz;
            }
        }
        m.sz = curr_sz;

        while(ss>>tmp) {
            if (tmp.at(0) == '(') {
                std::stringstream ss2(tmp.substr(1, tmp.size()-2));
                std::string tmp2;
                size_t ind {};
                std::bitset<max_ligths> button {};
                while (getline(ss2, tmp2, ',')) {
                    button.set(stoul(tmp2));
                }
                //printf("Adding button %s\n", button.to_string().c_str());
                m.buttons.push_back(button);
            }
            else {
                std::stringstream ss2(tmp.substr(1, tmp.size()-2));
                std::string tmp2;
                size_t ind {};
                while (getline(ss2, tmp2, ',')) {
                    m.joltages.at(ind++) = stoul(tmp2);
                    //printf("Adding %lu at %zu\n", stoul(tmp2), ind-1);
                }
            }
        }
        //printf("Solving machine with goal %s\n", m.goal.to_string().c_str());
        //sol1 += solve_machine(m);
        //std::cout << "Solving machine with joltages";
        //for (auto jolt : m.joltages) {
        //    std::cout << " " << jolt;
        //}
        //std::cout << std::endl;
        used.clear();
        used.reserve(1024);
        sol2 += solve_machine_joltages(m, used);
    }
    printf("Sol1 is %llu, sol2 is %llu\n", sol1, sol2);
}
