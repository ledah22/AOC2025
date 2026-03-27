#include <fstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <map>

static const size_t MATRIX_SZ {141};
//static const size_t MATRIX_SZ {15};

void backTrackPaths(std::vector<std::bitset<MATRIX_SZ>>& in_map, size_t const row, size_t const col, uint64_t& count) {
	//printf("Analysing (%zu, %zu).\n", row, col);
	if (row == in_map.size()-1) {
		++count;
	} else {
		if (in_map.at(row+1).test(col)) {
			if (col > 0) {
				backTrackPaths(in_map, row + 1, col - 1, count);
			}
			if (col < MATRIX_SZ - 1) {
				backTrackPaths(in_map, row + 1, col + 1, count);
			}
		} else {
			backTrackPaths(in_map, row + 1, col, count);
		}
	}
}

int main () {
    std::string temp_line;
    std::ifstream file ("input7.txt");

    std::vector<std::bitset<MATRIX_SZ>> in_map {};
    std::vector<std::bitset<MATRIX_SZ>> solved_map {};
	std::vector<std::vector<uint64_t>> paths_map {};
    std::getline(file, temp_line);
    size_t pos_s {temp_line.size()/2};
    size_t curr_line_ind {};
    while(std::getline(file, temp_line)) {
	size_t curr_col_ind {};
	in_map.emplace_back(std::bitset<MATRIX_SZ>{});
	solved_map.emplace_back(std::bitset<MATRIX_SZ>{});
	paths_map.emplace_back(std::vector<uint64_t>(MATRIX_SZ));
	for (auto const& c : temp_line) {
		if (c=='^') {
		in_map.at(curr_line_ind).set(curr_col_ind);
		//printf("Found ^ at (%zu, %zu).\n", curr_line_ind, curr_col_ind);
		} else { //printf("Found . at (%zu, %zu). \n", curr_line_ind, curr_col_ind);
		}
		++curr_col_ind;
	}
        ++curr_line_ind;
    }

    std::vector<std::pair<size_t, size_t>> checks;
    checks.emplace_back(std::make_pair(0, pos_s));
    uint64_t splits1 {};
    while(!checks.empty()) {
	//printf("New line of checks, current count is %llu.\n", splits1);
	std::vector<std::pair<size_t, size_t>> next_checks;
	for (auto const check : checks) {
		//printf("Checking (%zu, %zu)\n", check.first, check.second);
		if (check.first < in_map.size() - 1 && in_map.at(check.first+1).test(check.second)) {
			++splits1;
			//printf("Passed (%zu, %zu).\n", check.first, check.second);
			if (check.second > 0 && !solved_map.at(check.first + 1).test(check.second - 1)) {
			next_checks.emplace_back(std::make_pair(check.first+1, check.second - 1));
			solved_map.at(check.first + 1).set(check.second - 1);
			//printf("Added the left side.\n");
			}
			if (check.second < MATRIX_SZ - 1 && !solved_map.at(check.first + 1).test(check.second + 1)) {
			next_checks.emplace_back(std::make_pair(check.first+1, check.second + 1));
			solved_map.at(check.first + 1).set(check.second + 1);
			//printf("Added the right side.\n");
			}
		} else if (check.first < in_map.size() - 1 && !solved_map.at(check.first + 1).test(check.second)) {
			next_checks.emplace_back(std::make_pair(check.first+1, check.second));
			solved_map.at(check.first + 1).set(check.second);
			//printf("Right below.\n");
		}
	}
	checks = next_checks;
    }

   for(auto const& row : solved_map) {
	printf("%s\n", row.to_string().c_str());
   }
   uint64_t count2 {};
   //backTrackPaths(in_map, 0, pos_s, count2);

   printf("Rows of paths_map = %zu.", paths_map.size());
   printf("Cols of paths_map = %zu.", paths_map.at(0).size());
   solved_map.at(0).set(pos_s);
   for(size_t ind {0}; ind < MATRIX_SZ ; ++ind) {
	paths_map.at(MATRIX_SZ-1).at(ind) = 1;
   }
   //printf("Done with bottom row.\n");

   for (int row {MATRIX_SZ-2}; row >=0; --row) {
		for(size_t col {0}; col < MATRIX_SZ ; ++col) {
			if (in_map.at(row+1).test(col)) {
				paths_map.at(row).at(col) += (col > 0 ? paths_map.at(row+1).at(col - 1) : 0)\
										  + (col < (MATRIX_SZ-1) ? paths_map.at(row+1).at(col + 1) : 0);
				//printf("Dyn val (%d, %zu) = %llu\n", row, col, paths_map.at(row).at(col));
			} else {
				paths_map.at(row).at(col) += paths_map.at(row+1).at(col);
			}
		}
   }

   printf("Sol1 is %llu, sol2 is %llu.\n", splits1, paths_map.at(0).at(pos_s));
}
