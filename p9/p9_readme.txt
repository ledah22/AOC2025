Solution submitted did not use ChatGPT but it ran horribly long.
For the future, I asked ChatGPT for advice on optimisations and it produced a very useful idea.
Instead of checking if points are inside the convex shape, store a total number of points from the insides of the convex shape in (0, 0) to (x, y)

bool convex_shape(Coord const & a, Coord const & b, std::array<std::array<uint64_t, sz + 1>, sz+1>& area_count) {
    size_t x_st {a.x > b.x ? b.x : a.x};
    size_t x_end {a.x < b.x ? b.x : a.x};
    size_t y_st {a.y > b.y ? b.y : a.y};
    size_t y_end {a.y < b.y ? b.y : a.y};
    uint64_t area {(x_end-x_st + 1)*(y_end-y_st + 1)};
    uint64_t point_count {area_count.at(x_end + 1).at(y_end + 1) - area_count.at(x_end + 1).at(y_st) - area_count.at(x_st).at(y_end + 1)  + area_count.at(x_st).at(y_st)};
}


for (size_t i {0}; i <= sz; ++i) {
        uint64_t row_count {};
        for (size_t j {0}; j <= sz; ++j) {
            if(display.at(j).at(i)) {
                ++row_count;
            }
            area_count.at(i+1).at(j+1) = (i > 0 ? area_count.at(i).at(j + 1) : 0) + row_count;
        }
    }
