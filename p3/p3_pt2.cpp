#include <fstream>
#include <string>
#include <cstdlib>
#include <map>
#include <vector>

int main () {
    std::string temp_line;
    std::ifstream file ("input3.txt");

    static const uint64_t NUM_DIGITS {12};
    uint64_t s2 {0};
    while(file >> temp_line) {
	size_t ind {0};
	std::array<size_t, NUM_DIGITS> indices;
	std::array<uint64_t, NUM_DIGITS> digits;
	size_t previous_ind {100000};
	uint64_t curr_val {0};
	for (size_t curr_dig {0}; curr_dig < NUM_DIGITS; ++curr_dig) {
		size_t curr_ind {100000};
		uint64_t dig_val {0};
		if (previous_ind != 100000) {ind = previous_ind + 1;}
		while (dig_val != 9 && (ind < temp_line.size() - (NUM_DIGITS - 1 - curr_dig))) {
			if (curr_ind ==100000 || (temp_line.at(ind) - '0' > dig_val)) {
				dig_val = temp_line.at(ind) - '0';
				curr_ind = ind;
			}
			++ind;
		}
		curr_val = curr_val*10 + dig_val;
		previous_ind = curr_ind;
		indices.at(curr_dig) = curr_ind;
		digits.at(curr_dig) = dig_val;
	}
	s2 += curr_val;;
	printf("added %llu\n", curr_val);
    }
    printf("s2=%llu\n", s2);

}
