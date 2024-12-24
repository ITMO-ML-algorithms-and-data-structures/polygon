#include <vector>
#include <iomanip>

#ifndef COORD
#define COORD

struct Coordinate {
    long double lat, lon;


    // это треш
    bool operator==(const Coordinate& other) const {
        return (this->lat == other.lat && this->lon == other.lon);
    }
};

// это мне мозг ***** *** ********
namespace std {
    template<>
    struct hash<Coordinate> {
        size_t operator()(const Coordinate& p) const {
            return std::hash<long double>()(p.lat) ^ std::hash<long double>()(p.lon);
        }
    };
}
#endif

#ifndef NODE
#define NODE

struct Node {
    Coordinate* coords;
    std::vector<std::pair<Node*, Coordinate*>> edges;

    // если бы не codestral я бы стол разбил с вопросом "почему 4 знака после запятой"
    std::string toString() const {
        if (!coords) return "(null | null)";
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(8);
        oss << "(" << coords->lat << " | " << coords->lon << ")";
        return oss.str();
    }
};

#endif
