#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>

int main () {
    std::string temp_line;
    std::ifstream file ("input6.txt");

    uint64_t sol2 {};
    std::getline(file, temp_line);
    std::vector<bool> is_addition;
    for (auto const& sign_c : temp_line) {
	if(sign_c=='+') {
		is_addition.push_back(true);
	} else if (sign_c=='*') {
		is_addition.push_back(false);
	}
    }
    std::vector<std::string> lines;
    while(std::getline(file, temp_line)) {
	lines.push_back(temp_line);
    }

    size_t sgn_ind {};
    uint64_t curr_result {};
    if (is_addition.at(sgn_ind)) {curr_result = 0;}
    else {curr_result = 1;}
    
    for (size_t i {0}; i < lines.at(0).size(); ++i) {
	std::string line;
	bool all_spaces {true};
	for (auto const& lines_ : lines) {
		line += lines_.at(i);
		if (lines_.at(i) != ' ') {
			all_spaces = false;
		}
	}
	if (all_spaces) {
		sol2 += curr_result;
		++sgn_ind;
		if (is_addition.at(sgn_ind)) {curr_result = 0;}
		else {curr_result = 1;}
		printf("All spaces, next sign is %s. Curr solution is %llu.\n", is_addition.at(sgn_ind)? "+":"*", sol2);
	} else {
                std::stringstream ss(line);
                uint64_t val {};
                if (ss>>val) {
	                if (is_addition.at(sgn_ind)) {curr_result += val;}
                        else {curr_result *= val;}
			printf("NOT all spaces, val is %llu new res is %llu\n", val, curr_result);
                }
	}

}

    sol2 += curr_result;

    printf("Sol2 is %llu\n", sol2);
}
