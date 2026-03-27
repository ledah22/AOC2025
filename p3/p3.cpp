#include <fstream>
#include <string>
#include <cstdlib>
#include <map>

int main () {
    std::string temp_line;
    std::ifstream file ("input3.txt");

    uint64_t s1 {0};
    while(file >> temp_line) {
	size_t ind {0};
	size_t ind1 {100000};
        uint64_t dig1 {0};
	while(dig1!=9 && (ind < temp_line.size() - 1)) {
		if (ind1 == 100000 || (temp_line.at(ind)-'0') > dig1) {
			dig1 = temp_line.at(ind) - '0';
			ind1 = ind;
		}
		++ind;
	}
	size_t ind2 {100000};
	uint64_t dig2 {0};
	ind = ind1 + 1;
	while(dig2!=9 && (ind < temp_line.size())) {
                if (ind2 == 100000 || (temp_line.at(ind) - '0') > dig2) {
                        dig2 = temp_line.at(ind) - '0';
                        ind2 = ind;
                }
                ++ind;
        }

	s1 += 10*dig1 + dig2;
	printf("added %llu\n", 10*dig1 + dig2);
    }
    printf("s1=%llu\n", s1);

}
