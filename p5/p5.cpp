#include <fstream>
#include <string>
#include <cstdlib>
#include <set>

int main () {
    std::string temp_line;
    std::ifstream file ("input5.txt");
    std::set<uint64_t> fresh;
    while(file >> temp_line) {
        size_t dash(temp_line.find('-'));
	printf("dash at %zu, ", dash);
	if (dash > 100000) break;
	uint64_t start {stoull(temp_line.substr(0, dash))};
	uint64_t end {stoull(temp_line.substr(dash+1, temp_line.size() - 1 - dash))};
	printf("(%llu,%llu) \n", start, end);
	for (uint64_t r_ind {start}; r_ind <= end; ++r_ind) {
		fresh.insert(r_ind);
	}
    }
    printf("Done adding fresh\n");
    uint64_t sol1 {};
    while(file >> temp_line) {
	if (fresh.find(stoull(temp_line)) != fresh.end()) {
		++sol1;
}
}
   printf("Sol1 is %llu.\n", sol1);
}
