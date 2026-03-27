#include <fstream>
#include <string>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <cmath>
#include <vector>

//static const size_t sz {14};
static const size_t sz {100000};

struct Coord {
    uint64_t x {};
    uint64_t y {};

    bool operator<(const Coord& other) const { // lexicographic is simpler than calc_dist(this, (0,0,0))
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

uint64_t calc_dist(Coord& a, Coord& b) {
    uint64_t side1 {(a.x > b.x) ? (a.x-b.x+1) : (b.x-a.x + 1) };
    uint64_t side2 {(a.y > b.y) ? (a.y-b.y+1) : (b.y-a.y + 1) };
    return side1*side2;
}

struct Connection {
    uint64_t len {};
    Coord first {};
    Coord second {};
    bool operator<(const Connection& a) const {
        return len < a.len;
    }
};

bool convex_shape(Coord const & a, Coord const & b, std::vector<std::vector<bool>>& display) {
    for (uint64_t x_ {(a.x > b.x) ? b.x : a.x}; x_ <= ((a.x > b.x) ? a.x : b.x); ++x_) {
        for (uint64_t y_ {(a.y > b.y) ? b.y : a.y}; y_ <= ((a.y > b.y) ? a.y : b.y); ++y_) {
            if(!display.at(y_).at(x_)) {
                return false;
            }
        }
    }
    return true;
}

bool contains_points(Coord const & a, Coord const & b, std::vector<Coord>& avail) {
    for (auto c : avail) {
        if ((c.x > a.x && c.x < b.x) || (c.x < a.x && c.x > b.x) ) {
            if ((c.y > a.y && c.y < b.y) || (c.y < a.y && c.y > b.y) ) {
                return true;
            }
        }
    }
    return false;
}

int main () {
    std::string temp_line;
    std::ifstream file ("input9.txt");
    std::vector<Coord> avail;
    std::vector<Coord> line;
    std::vector<std::vector<bool>> display {};
    std::vector<std::vector<bool>> display_processed {};
    for (size_t i {0}; i < sz; ++i) {
        display.emplace_back(std::vector<bool>(sz));
    }

    while(file >> temp_line) {
        std::stringstream ss(temp_line);
        std::string temp;
        Coord curr {};
        std::getline(ss,temp, ',');
        curr.x = std::stoul(temp);
        std::getline(ss,temp, ',');
        curr.y = std::stoul(temp);
        avail.push_back(curr);
        if (avail.size() > 1) {
            size_t x_start {avail.at(avail.size() - 2).x};
            size_t x_end {avail.at(avail.size() - 1).x};
            size_t y_start {avail.at(avail.size() - 2).y};
            size_t y_end {avail.at(avail.size() - 1).y};
            size_t tmp;
            if (x_start > x_end) {
                tmp = x_start;
                x_start = x_end;
                x_end = tmp;
            }

            if (y_start > y_end) {
                tmp = y_start;
                y_start = y_end;
                y_end = tmp;
            }

            for(size_t x {x_start}; x <= x_end; ++x) {
                for(size_t y {y_start}; y <= y_end; ++y) {
                    display.at(y).at(x) = true;
                }
            }
        }
    }

    if (avail.size() > 1) {
        size_t x_start {avail.at(0).x};
        size_t x_end {avail.at(avail.size() - 1).x};
        size_t y_start {avail.at(0).y};
        size_t y_end {avail.at(avail.size() - 1).y};
        size_t tmp;
        if (x_start > x_end) {
            tmp = x_start;
            x_start = x_end;
            x_end = tmp;
        }

        if (y_start > y_end) {
            tmp = y_start;
            y_start = y_end;
            y_end = tmp;
        }

        for(size_t x {x_start}; x <= x_end; ++x) {
            for(size_t y {y_start}; y <= y_end; ++y) {
                display.at(y).at(x) = true;
            }
        }
    }

    //for (auto& row : display) {
    //    for (auto c : row) {
    //        if (c) {
    //            printf("#");
    //        } else {printf(".");}
    //    }
    //    printf("\n");
    //}
    //printf("\n");

    display_processed = display;
    for (size_t j {0}; j < sz; ++j) {
        bool marking_insides {false};
        for (size_t i {0}; i < sz; ++i) {
            if (display.at(j).at(i)) {
                marking_insides = false;
            } else {
                if (i > 0 && display.at(j).at(i-1) && j > 0 && display.at(j-1).at(i)) {
                    marking_insides = !marking_insides;
                }
                if (marking_insides) {
                    display_processed.at(j).at(i) = true;
                }
            }
        }
        display = display_processed;
    }

    //for (auto& row : display) {
    //    for (auto c : row) {
    //        if (c) {
    //            printf("#");
    //        } else {printf(".");}
    //    }
    //    printf("\n");
    //}
    //printf("\n");

    std::vector<Connection> top_connections;
    size_t indc {};
    uint64_t max_area1 {};
    for (auto c {avail.begin()}; c != avail.end(); std::advance(c, 1)) {
        auto c_cmp {avail.begin()};
        std::advance(c_cmp, indc + 1);
        for (; c_cmp!=avail.end(); std::advance(c_cmp, 1)) {
            uint64_t dist {calc_dist(*c, *c_cmp)};
            if (max_area1 < dist) {max_area1 = dist;}
            // Copy-paste is convenient but saving all is actually not needed...
            top_connections.emplace_back(Connection(dist, *c, *c_cmp));
        }
        ++indc;
    }

    std::sort(top_connections.begin(), top_connections.end());
    for (int i (top_connections.size()-1); i > 0; --i) {
        //printf("Here11\n");
        if (!contains_points(top_connections.at(i).first, top_connections.at(i).second, avail) && convex_shape(top_connections.at(i).first, top_connections.at(i).second, display)) {
            //printf("Here10\n");
            printf("Sol2 is %llu, ind=%zu, from (%llu, %llu) and (%llu, %llu)\n", top_connections.at(i).len, top_connections.size() - i, top_connections.at(i).first.x, top_connections.at(i).first.y, top_connections.at(i).second.x, top_connections.at(i).second.y);
            break;
        }
    }
    printf("Maxarea1 is %llu\n", max_area1);
    printf("Sol1 is %llu, from (%llu, %llu) and (%llu, %llu)\n", top_connections.back().len, top_connections.back().first.x, top_connections.back().first.y, top_connections.back().second.x, top_connections.back().second.y);
}