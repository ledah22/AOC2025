#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>

int main () {
    std::string temp_line;
    std::ifstream file ("input6_dbg.txt");

    std::getline(file, temp_line);
    std::vector<bool> is_addition;
    for (auto const& sign_c : temp_line) {
	if(sign_c=='+') {
		is_addition.push_back(true);
	} else if (sign_c=='*') {
		is_addition.push_back(false);
	}
    }
    std::vector<uint64_t> results;
    results.reserve(is_addition.size());
    std::getline(file, temp_line);
    std::istringstream ss(temp_line);
    uint64_t curr_val;
    while(ss >> curr_val) {
	results.push_back(curr_val);
        //printf("%llu sz=%zu\n", results.back(), results.size());
    }

    while(std::getline(file, temp_line)) {
	ss = std::istringstream(temp_line);
	size_t ind {};
	while(ss>>curr_val) {
  		//printf("%llu ", curr_val);
		if (is_addition.at(ind)) {
  		//printf("add to %llu at index %zu\n", results.at(ind), ind);
		results.at(ind) += curr_val;}
		else {
  		//printf("mul with %llu at index %zu\n", results.at(ind), ind);
		results.at(ind) *= curr_val;}
		++ind;
	}
    }

    uint64_t sol1 {};
    for(auto const& val : results) {
	sol1 += val;
}

    printf("Sol1 is %llu, sol2 is 0\n", sol1);
}
