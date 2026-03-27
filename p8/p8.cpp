#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <set>
#include <cmath>

struct Coord {
    int64_t x {};
    int64_t y {};
    int64_t z {};

    bool operator<(const Coord& other) const { // lexicographic is simpler than calc_dist(this, (0,0,0))
        if (x != other.x) return x < other.x;
        if (y != other.y) return y < other.y;
        return z < other.z;
    }
};

double calc_dist(Coord& a, Coord& b) {
    return sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y) + (a.z-b.z)*(a.z-b.z));
}

struct Connection {
    double len {};
    Coord first {};
    Coord second {};
    bool operator<(Connection& other) {
        return len < other.len;
    }
    bool operator>(Connection& other) {
        return len > other.len;
    }
};

struct Circuit {
    std::set<Coord> boxes;
    double total_len {};
};

static size_t sz {1000};

int main () {
    std::string temp_line;
    std::ifstream file ("input8.txt");
    std::vector<Coord> avail;

    while(file >> temp_line) {
        std::stringstream ss(temp_line);
        std::string temp;
        Coord curr {};
        std::getline(ss,temp, ',');
        curr.x = std::stoul(temp);
        std::getline(ss,temp, ',');
        curr.y = std::stoul(temp);
        std::getline(ss,temp, ',');
        curr.z = std::stoul(temp);
        avail.push_back(curr);
        //printf("Added (%lld, %lld, %lld)\n", curr.x, curr.y, curr.z);
    }

    std::vector<Connection> top_connections;
    size_t indc {};
    for (auto c {avail.begin()}; c != avail.end(); std::advance(c, 1)) {
        auto c_cmp {avail.begin()};
        std::advance(c_cmp, indc + 1);
        for (; c_cmp!=avail.end(); std::advance(c_cmp, 1)) {
            double dist {calc_dist(*c, *c_cmp)};
            //printf("(%lld, %lld, %lld) from (%lld, %lld, %lld) at dist %f\n", (*c).x, (*c).y, (*c).z, (*c_cmp).x, (*c_cmp).y, (*c_cmp).z, dist);
            Connection new_c(dist, *c, *c_cmp);
            if (top_connections.size() < sz) {
                auto it = top_connections.begin();
                while (it != top_connections.end() && it->len < dist) {
                    ++it;
                }
                top_connections.insert(it, new_c);
            } else if (dist < top_connections.back().len) {
                top_connections.pop_back();
                auto it = top_connections.begin();
                while (it != top_connections.end() && it->len < dist) {
                    ++it;
                }
                top_connections.insert(it, new_c);
            }
        }
        ++indc;
    }

    //for(auto c : top_connections) {
    //    printf("top (%lld, %lld, %lld) from (%lld, %lld, %lld) at dist %f\n", (c.first).x, (c.first).y, (c.first).z, (c.second).x, (c.second).y, (c.second).z, c.len);
    //}

    std::vector<Circuit> top_circuits;
    for (auto conn {top_connections.begin()}; conn != top_connections.begin() + sz; std::advance(conn, 1)) {
        auto first_containing {top_circuits.end()};
        auto second_containing {top_circuits.end()};
        for (auto circ {top_circuits.begin()}; circ != top_circuits.end(); std::advance(circ, 1)) {
            if (circ->boxes.find(conn->first) != circ->boxes.end()) {
                first_containing = circ;
            }
            if (circ->boxes.find(conn->second) != circ->boxes.end()) {
                second_containing = circ;
            }

            if (first_containing!=top_circuits.end() && second_containing!= top_circuits.end()) {break;}
        }

        if (first_containing!=top_circuits.end() && second_containing!= top_circuits.end() && first_containing!=second_containing) {
            Circuit merger {};
            for(auto& c : first_containing->boxes) {
                merger.boxes.insert(c);
            }
            for(auto& c : second_containing->boxes) {
                merger.boxes.insert(c);
            }
            merger.total_len = first_containing->total_len + second_containing->total_len + conn->len;
            size_t idx1 = std::distance(top_circuits.begin(), first_containing);
            size_t idx2 = std::distance(top_circuits.begin(), second_containing);
            if (idx1 > idx2) std::swap(idx1, idx2);
            top_circuits.erase(top_circuits.begin() + idx2);
            top_circuits.erase(top_circuits.begin() + idx1);

            top_circuits.push_back(std::move(merger));
        } else if (first_containing!=top_circuits.end() && second_containing!= top_circuits.end() && first_containing==second_containing) {

        }else if (first_containing != top_circuits.end()) {
            first_containing->boxes.insert(conn->second);
            first_containing->total_len += conn->len;
        } else if (second_containing != top_circuits.end()) {
            second_containing->boxes.insert(conn->first);
            second_containing->total_len += conn->len;
        } else {
            Circuit new_one {};
            new_one.boxes.insert(conn->first);
            new_one.boxes.insert(conn->second);
            new_one.total_len = conn->len;
            top_circuits.push_back(new_one);
        }

    }
    std::sort(top_circuits.begin(), top_circuits.end(), [](auto& circ1, auto& circ2){ return circ1.boxes.size() > circ2.boxes.size();});
    size_t res1 {top_circuits.at(0).boxes.size()*top_circuits.at(1).boxes.size()*top_circuits.at(2).boxes.size()};
    printf("Sol1 is %zu, with %zu, %zu, %zu\n", res1, top_circuits.at(0).boxes.size(), top_circuits.at(1).boxes.size(), top_circuits.at(2).boxes.size());
}
