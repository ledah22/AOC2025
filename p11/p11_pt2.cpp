#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

struct Device {
    std::uint64_t name;
    std::vector<uint64_t> prev;
    std::uint64_t count_none {};
    std::uint64_t count_dac {};
    std::uint64_t count_fft {};
    std::uint64_t count_both {};
};

void process_all(std::unordered_map<uint64_t, Device>& devices, uint64_t curr, uint64_t seen_none, uint64_t seen_dac, uint64_t seen_fft, uint64_t seen_both, std::unordered_set<uint64_t>& seen) {
    if(!seen.insert(curr).second) return;
    printf("Processing %llu\n", curr);
    if(curr != 2051 && curr != 19621) {
        devices[curr].count_none += seen_none;
        devices[curr].count_dac += seen_dac;
        devices[curr].count_fft += seen_fft;
        devices[curr].count_both += seen_both;
    } else if(curr == 2051) {
        if(seen_fft == 0) {
            devices[curr].count_dac += seen_none;
        } else {
            devices[curr].count_both += seen_fft;
            devices[curr].count_fft = 0;
        }
        devices[curr].count_none = 0;
    } else if (curr == 19621) {
        if(seen_dac == 0) {
            devices[curr].count_fft += seen_none;
        } else {
            devices[curr].count_both += seen_dac;
            devices[curr].count_dac = 0;
        }
        devices[curr].count_none = 0;
    }

    printf("New vals %llu %llu %llu %llu\n", devices[curr].count_none, devices[curr].count_dac, devices[curr].count_fft, devices[curr].count_both);
    for (auto& pr : devices[curr].prev) {
        printf("Potential prev %llu\n", pr);
        process_all(devices, devices[pr].name, devices[curr].count_none, devices[curr].count_dac, devices[curr].count_fft, devices[curr].count_both, seen);
    }

    seen.erase(curr);
}

uint64_t stodn(std::string const inp) {
    printf("word %s is ", inp.c_str());
    size_t ind {0};
    uint64_t res {};
    for (auto c : inp) {
        res |= (c-'a') << (ind*5);
        ++ind;
    }
    printf("%llu\n", res);
    return res;
}

// svr is 18098
// out is 20110
// dac is 2051
// fft is 19621

int main () {
    std::string temp_line;
    std::ifstream file ("input11_dbg_pt2.txt");
    //std::ifstream file ("input11.txt");
    std::unordered_map<uint64_t, Device> devices;

    while(std::getline(file, temp_line)) {
        std::stringstream ss(temp_line);
        std::string tmp;
        std::getline(ss, tmp, ':');
        uint64_t precedent {stodn(tmp)};
        std::getline(ss, tmp);
        ss = std::stringstream(tmp);
        while (ss >> tmp) {
            devices[stodn(tmp)].name = stodn(tmp);
            devices[stodn(tmp)].prev.push_back(precedent);
        }
    }
    devices[stodn("svr")].name = stodn("svr");
    std::unordered_set<uint64_t> seen {};

    process_all(devices, stodn("out"), 1, 0, 0, 0, seen);

    printf("Sol2 is %llu\n", devices[18098].count_both);
}
