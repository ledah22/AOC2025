#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <bitset>
    static const size_t dbg_sz {10};
    static const size_t sz {139};
    //static const size_t sz {dbg_sz};

bool can_access(std::vector<std::bitset<sz>>& rolls, size_t i, size_t j) {
	if (!rolls.at(i).test(j)) return false;
	size_t nbr_cnt {};
	size_t start_x {(i>0) ? (i-1) : 0};
	size_t start_y {(j>0) ? (j-1) : 0};
	size_t end_x {(i<rolls.size()-1) ? (i+1) : i};
	size_t end_y {(j<sz-1) ? (j+1) : j};
    printf("Checking for (x,y)=(%zu,%zu) x in range (%zu, %zu), y in range (%zu, %zu).\n", i, j, start_x, end_x, start_y, end_y);
    for (size_t k {start_x}; k <= end_x && nbr_cnt < 4; ++k) {
        for (size_t l {start_y}; l <= end_y && nbr_cnt < 4; ++l) {
		if (rolls.at(k).test(l) && !(k==i && l==j)) {
			++nbr_cnt;
}
	printf("(%zu,%zu)=%s is %s", k, l, rolls.at(k).test(l)  ? "@" : ".", (rolls.at(k).test(l) && !(k==i && l==j)) ? "@" : ".");

}}
        printf("\n");
	if (nbr_cnt >= 4) return false;
	return true;
}

int main () {
    std::string temp_line;
    std::ifstream file ("input4.txt");
    std::vector<std::bitset<sz>> rolls;

    while(file >> temp_line) {
	std::bitset<sz> line;
	line.reset();
	size_t ind {0};
	for (char& c : temp_line) {
	printf("j=%zu %c ", ind, c);
		if (c == '@') {
			line.set(ind);
		}
		++ind;
	}
	rolls.push_back(line);
        printf("\n");
    }

    uint64_t sol2 {};

    uint64_t temp_sol {0};
    uint64_t prev_sol {100000};
    do {
	sol2 += temp_sol;
	prev_sol = temp_sol;
	temp_sol = 0;
	std::vector<std::bitset<sz>> new_rolls = rolls;
	for (size_t i {0}; i < sz; ++i) {
		for (size_t j {0}; j < sz; ++j) {
			if (can_access(rolls, i, j)) {
				++temp_sol;
				new_rolls.at(i).reset(j);
}
}
}
	printf("Removed %llu rolls.\n", temp_sol);
	rolls = new_rolls;
} while (temp_sol > 0);

    printf("Sol2 is %llu.\n", sol2);

}
