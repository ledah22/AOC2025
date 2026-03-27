#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <utility>

int main () {
    std::string temp_line;
    std::ifstream file ("input5.txt");
    std::vector<std::pair<uint64_t, uint64_t>> fresh;
    while(file >> temp_line) {
        size_t dash(temp_line.find('-'));
	printf("dash at %zu, ", dash);
	if (dash > 100000) break;
	uint64_t start {stoull(temp_line.substr(0, dash))};
	uint64_t end {stoull(temp_line.substr(dash+1, temp_line.size() - 1 - dash))};
	printf("(%llu,%llu) \n", start, end);
	fresh.emplace_back(std::make_pair(start, end));
    }
    printf("Done adding fresh\n");
    uint64_t sol1 {};
    while(file >> temp_line) {
	uint64_t ingr {stoull(temp_line)};
	bool found {false};
	for (auto it {fresh.begin()}; it != fresh.end() && !found; std::advance(it, 1)) {
		if (ingr >= it->first && ingr <= it->second) {
			printf("%llu is in (%llu,%llu)\n", ingr, it->first, it->second);
			++sol1;
			found = true;
}
}
	if(!found) {
		printf("%llu is outside\n", ingr);
}
}
   printf("Sol1 is %llu.\n", sol1);
}
