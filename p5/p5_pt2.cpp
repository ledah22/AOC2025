#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <unordered_set>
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
    uint64_t sol2 {};
    uint64_t prev_size {0};
    std::vector<std::pair<uint64_t, uint64_t>> seen = fresh;
    std::vector<std::pair<uint64_t, uint64_t>> new_seen = fresh;
    while (prev_size != new_seen.size()) {
    prev_size = new_seen.size();
    seen = new_seen;
    new_seen = {};
    for (auto it {seen.begin()}; it != seen.end(); std::advance(it, 1)) {
	//printf("Pair (%llu, %llu)\n", it->first,  it->second);
	bool found = false;
	for (auto its {new_seen.begin()}; !found && its != new_seen.end(); ++its) {
		if (it->first <= its->first && it->second >= its->second) {
			//printf("1Old (%llu, %llu) new (%llu, %llu)\n",its->first,  its->second, it->first,  it->second);
			its->first = it->first;
			its->second = it->second;
			found = true;
		} else if (it->first <= its->first && it->second >= its->first) {
			//printf("2Old (%llu, %llu) new (%llu, %llu)\n",its->first,  its->second, it->first,  it->second);
			its->first = it->first;
			found = true;
		} else if (it->second >= its->second && it->first <=its->second ) {
			//printf("3Old (%llu, %llu) new (%llu, %llu)\n",its->first,  its->second, it->first,  it->second);
			its->second = it->second;
			found = true;
		} else if (it->first >= its->first && it->second <= its->second) {
			found = true;
		}
	}
	if (!found) {
		//printf("Added (%llu, %llu)\n", it->first,  it->second);
		new_seen.push_back(std::make_pair( it->first, it->second));
}
}

}
	for (auto it {seen.begin()}; it != seen.end(); std::advance(it, 1)) {
		printf("Adding (%llu, %llu)\n", it->first,  it->second);
		sol2 += (it->second - it->first + 1);
}
   printf("Sol2 is %llu.\n", sol2);
}
