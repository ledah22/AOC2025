#include <fstream>
#include <string>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

bool is_invalidID(uint64_t const val) {
	std::string val_str {std::to_string(val)};
	size_t len {val_str.size()};
	if (len % 2 != 0) {
		return false;
	}
	size_t len_half {len/2};
	for(size_t ind {0}; ind < len_half; ++ind) {
		if (val_str.at(ind) != val_str.at(ind+len_half)) {
			return false;
		}
	}
	return true;
}

bool is_invalidID_extended(uint64_t const val) {
	std::string val_str {std::to_string(val)};
	size_t len {val_str.size()};
	for (int sequence_l {1}; sequence_l <= len/2; ++sequence_l) {
		if (len%sequence_l!=0) { continue; }
		bool broken = false;
		for (size_t ind {0}; ind < sequence_l && !broken; ++ind) {
			size_t comparison {ind + sequence_l};
			while (comparison < len) {
				if (val_str.at(ind)!= val_str.at(comparison)) {
					broken = true;
				}
				comparison += sequence_l;
			}
		}
		if (!broken) {return true;}
	}
	return false;
}

int main () {
    std::string temp_line;
    std::ifstream file ("input2.txt");
    uint64_t sum {0};
    uint64_t sum2 {0};

    while(file >> temp_line) {
	std::stringstream ss(temp_line);
	std::string range_str;
	while (std::getline(ss, range_str, ',')) {
		std::stringstream ss1(range_str);
		std::string low_bound;
		std::string up_bound;
		std::getline(ss1, low_bound, '-');
		std::getline(ss1, up_bound, '-');
		printf("Low bound is %s, upper is %s.\n", low_bound.c_str(), up_bound.c_str());
		for (uint64_t curr_val {stoul(low_bound)}; curr_val <= stoul(up_bound); ++curr_val) {
			if (is_invalidID(curr_val)) {
				sum += curr_val;
			}
			if (is_invalidID_extended(curr_val)) {
				sum2 += curr_val;
			}
		}
	}
    }
    printf("Sol1 is %llu, sol2 is %llu.\n", sum, sum2);
}
