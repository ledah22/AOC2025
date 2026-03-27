#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

struct Device {
    std::uint64_t name;
    std::vector<uint64_t> next;
};

void all_paths(uint64_t curr, uint64_t goal, uint64_t& count, std::unordered_map<uint64_t, Device>& devices, std::unordered_set<uint64_t>& seen) {
    if (curr == goal) {
        ++count;
    } else {
        for(uint64_t n : devices[curr].next) {
            if (seen.insert(n).second) {
                all_paths(n, goal, count, devices, seen);
                seen.erase(n);
            }
        }
    }
}

uint64_t all_paths_pt2(uint64_t curr, uint64_t goal, uint64_t next1, uint64_t next2, std::unordered_map<uint64_t, Device>& devices, std::unordered_set<uint64_t>& seen) {
    //printf("Checking %llu (towards %llu) (next are %llu %llu)\n", curr, goal, next1, next2);
    uint64_t sol {};
    if(!seen.insert(curr).second) {return 0;}
    if (curr == goal) {
        printf("Made it to %llu\n", goal);
        if(goal == 20110) {
            sol = 1;
        } else {
            seen.erase(curr);
            sol = all_paths_pt2(goal, next1, next2, 0, devices, seen);;
        }
    } else {

        for(uint64_t n : devices[curr].next) {
            //printf("Considering child %llu of %llu\n", n, curr);
            if ((next1==0 || n!=next1) && (next2==0 || n!=next2) && seen.count(n)==0) {
                //printf("Picking child %llu\n", n);
                sol += all_paths_pt2(n, goal, next1, next2, devices, seen);
            }
        }
    }

    //printf("Removed %llu\n", curr);
    seen.erase(curr);
    return sol;
}

uint64_t stodn(std::string const inp) {
    //printf("word %s is ", inp.c_str());
    size_t ind {0};
    uint64_t res {};
    for (auto c : inp) {
        res |= (c-'a') << (ind*5);
        ++ind;
    }
    //printf("%llu\n", res);
    return res;
}

int main () {
    std::string temp_line;
    std::ifstream file ("input11.txt");
    //std::ifstream file ("input11.txt");
    std::unordered_map<uint64_t, Device> devices;

    while(std::getline(file, temp_line)) {
        Device d {};
        std::stringstream ss(temp_line);
        std::string tmp;
        std::getline(ss, tmp, ':');
        d.name = stodn(tmp);
        std::getline(ss, tmp);
        ss = std::stringstream(tmp);
        while (ss >> tmp) {
            d.next.push_back(stodn(tmp));
        }
        devices[d.name] = d;
    }

    uint64_t sol1 {};
    uint64_t sol2 {};
    std::unordered_set<uint64_t> seen {};
    seen.insert(stodn("you"));
    //all_paths(stodn("you"), stodn("out"), sol1, devices, seen);

    uint64_t sol2_fft_dac {};
    seen.clear();
    sol2_fft_dac = all_paths_pt2(stodn("svr"), stodn("fft"), stodn("dac"), stodn("out"), devices, seen);
    printf("Here30\n");

    uint64_t sol2_dac_fft {};
    seen.clear();
    sol2_dac_fft = all_paths_pt2(stodn("svr"), stodn("dac"), stodn("fft"), stodn("out"), devices, seen);
    printf("Here33\n");
    sol2 = sol2_fft_dac + sol2_dac_fft;
    printf("Sol1 is %llu, sol2 is %llu\n", sol1, sol2);
}
