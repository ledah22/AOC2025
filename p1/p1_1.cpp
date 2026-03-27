#include <fstream>
#include <string>
#include <cstdlib>
#include <map>

int main () {
    std::string temp_line;
    std::ifstream file ("input1.txt");

    static const uint32_t MAX_DIAL_VAL {99u};
    static const uint32_t STARTING_DIAL_VAL {50u};
    int32_t pos {STARTING_DIAL_VAL};
    bool is_curr_dir_left;
    uint32_t zero_counter {0};
    uint32_t cross_counter {0};
    while(file >> temp_line) {
        is_curr_dir_left = false;
        //printf("Input: %s\n", temp_line.c_str());
        if (temp_line.at(0) == 'L') {
            is_curr_dir_left = true;
        }
        uint32_t jump_val (stoul(temp_line.substr(1)));
        //printf("Sign: %s, jump: %u.\n", is_curr_dir_left? "L-" : "R+", jump_val);
        //printf("New interim is %d, jump is %d, mod is %u.\n", (pos + (is_curr_dir_left ? (0-int(jump_val)) : jump_val)), is_curr_dir_left ? (0-int(jump_val)) : jump_val, MAX_DIAL_VAL+1);
        int32_t jump_vec = (is_curr_dir_left ? (0-int(jump_val)) : jump_val);
        int32_t new_pos = (pos + jump_vec);
        bool modified = false;
	if (is_curr_dir_left) {
            if (jump_val > pos && pos!=0) {
            ++cross_counter;
            jump_val -= pos;
		modified = true;
            }
        } else {
           if (jump_val > (MAX_DIAL_VAL - pos) && pos !=0) {
               ++cross_counter;
               jump_val -= (MAX_DIAL_VAL - pos);
		modified = true;
           }
        }
        while (jump_val > MAX_DIAL_VAL) {
        ++cross_counter;
        jump_val -= (MAX_DIAL_VAL+1);
	modified = true;
        }
        while (new_pos < 0) {
        new_pos += (MAX_DIAL_VAL + 1);
        }
        while (new_pos > MAX_DIAL_VAL) {
        new_pos -= (MAX_DIAL_VAL + 1);
        }
        if (new_pos == 0) {
        ++zero_counter;
        	if (!modified) {
        		++cross_counter;
        	}
        }
        pos = new_pos;
        printf("New pos is %u, counter is %u, cross_counter is %u.\n", pos, zero_counter, cross_counter);
    }
    printf("Sol1 %u, sol2 is %u.\n", zero_counter, cross_counter);

}
