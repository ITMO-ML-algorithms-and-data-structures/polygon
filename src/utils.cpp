#include <unordered_map>
#include <fstream>
#include <cmath>

long double calculateDistance(long double lat1, long double lon1, long double lat2, long double lon2) {
    long double dLat = (lat2 - lat1) * M_PI / 180.0;
    long double dLon = (lon2 - lon1) * M_PI / 180.0;
    long double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
                     std::cos(lat1 * M_PI / 180.0) * std::cos(lat2 * M_PI / 180.0) *
                     std::sin(dLon / 2) * std::sin(dLon / 2);
    long double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    return 6371000 * c;
}

size_t calculateMemoryUsage(std::unordered_map<Coordinate, Node*>& nodes) {
    size_t mem = 0;
    for (const auto& pair : nodes) {
        mem += sizeof(Node) + sizeof(Coordinate);
        mem += pair.second->edges.capacity() \
            * sizeof(std::pair<Node*, long double>);
    }
    return mem;
}

Node* findClosestNode(std::unordered_map<Coordinate, Node*>& nodes, long double tlat, long double tlon) {
    long double minDistance = std::numeric_limits<long double>::max();
    Node* closest = nullptr;

    for (const auto& pair : nodes) {
        long double distance = calculateDistance(pair.second->coords->lat, pair.second->coords->lon, tlat, tlon);
        if (distance < minDistance) {
            minDistance = distance;
            closest = pair.second;
        }
    }

    return closest;
}


// мозги высосало
size_t readGraphFromFile(const std::string& fname, std::unordered_map<Coordinate, Node*>& nodes) {
    size_t count = 0;
    std::ifstream file(fname);
    std::string line;

    while (std::getline(file, line)) {
        size_t pos = line.find(':');

        std::istringstream issParent(line.substr(0, pos));
        Coordinate parentCoord;
        std::string val;
        getline(issParent, val, ',');
        parentCoord.lon = stold(val);
        getline(issParent, val);
        parentCoord.lat = stold(val);

        Node* parentNode = nullptr;
        auto parentIt = nodes.find(parentCoord);
        if (parentIt == nodes.end()) {
            parentNode = new Node{
                new Coordinate{parentCoord},
                std::vector<std::pair<Node*, Coordinate*>>()
            };
            nodes[parentCoord] = parentNode;
        } else {
            parentNode = parentIt->second;
        }

        std::istringstream ss(line.substr(pos + 1));
        std::string childToken;
        while (std::getline(ss, childToken, ';')) {
            std::istringstream issChild(childToken);
            Coordinate childCoord;
            long double weight;
            getline(issChild, val, ',');
            childCoord.lon = stold(val);
            getline(issChild, val, ',');
            childCoord.lat = stold(val);
            getline(issChild, val);
            weight = stold(val);

            Node* childNode = nullptr;
            auto childIt = nodes.find(childCoord);
            if (childIt == nodes.end()) {
                childNode = new Node{
                    new Coordinate{childCoord},
                    std::vector<std::pair<Node*, Coordinate*>>()
                };
                nodes[childCoord] = childNode;
            } else {
                childNode = childIt->second;
            }

            Coordinate* weightCoord = new Coordinate{weight, weight}; // костылёчик
            parentNode->edges.push_back({childNode, weightCoord});
            count++;
        }
    }

    return count;
}