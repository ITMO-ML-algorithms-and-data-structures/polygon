#include <gtest/gtest.h>
#include <cmath>
#include <vector>


struct Coordinate {
    double lat;
    double lon;
    double value;
};


std::vector<Coordinate> coordinates = {
    {30.4141326, 59.9470649, 0.0001637131637985715},
    {30.4140936, 59.9469059, 0.00046443671258827494},
    {30.4143445, 59.9470481, 0.00021256496779227193},
    {30.4141166, 59.9468269, 0.0004337195487991376},
    {30.4140322, 59.9469092, 0.0005504170547006787},
    {30.4139099, 59.9468335, 0.0006139600351033276},
    {30.4141336, 59.9471609, 0.0003753216585547552},
    {30.4138421, 59.9466829, 0.0005541774586673545},
    {30.4141253, 59.9472111, 0.00035739910129633485},
    {30.4141916, 59.9471327, 0.00046308723504702025}
};


double haversine(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371000;
    double lat1_rad = lat1 * M_PI / 180.0;
    double lon1_rad = lon1 * M_PI / 180.0;
    double lat2_rad = lat2 * M_PI / 180.0;
    double lon2_rad = lon2 * M_PI / 180.0;

    double dlat = lat2_rad - lat1_rad;
    double dlon = lon2_rad - lon1_rad;

    double a = std::sin(dlat / 2) * std::sin(dlat / 2) +
               std::cos(lat1_rad) * std::cos(lat2_rad) * 
               std::sin(dlon / 2) * std::sin(dlon / 2);
    double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));
    return R * c; 
}

TEST(CoordinateTest, ValidCoordinates) {
    for (const auto& coord : coordinates) {
        EXPECT_GE(coord.lat, -90.0) << "Latitude is less than -90";
        EXPECT_LE(coord.lat, 90.0) << "Latitude is greater than 90";
        EXPECT_GE(coord.lon, -180.0) << "Longitude is less than -180";
        EXPECT_LE(coord.lon, 180.0) << "Longitude is greater than 180";
        EXPECT_GT(coord.value, 0.0) << "Value is not positive";
    }
}

TEST(CoordinateTest, ConsecutiveDistances) {
    for (size_t i = 0; i < coordinates.size() - 1; ++i) {
        double lat1 = coordinates[i].lat;
        double lon1 = coordinates[i].lon;
        double lat2 = coordinates[i + 1].lat;
        double lon2 = coordinates[i + 1].lon;

        double calculated_distance = haversine(lat1, lon1, lat2, lon2);

        EXPECT_GT(calculated_distance, 0.0) << "Distance between coordinates " << i << " and " << i + 1 << " is zero or negative";
    }
}

TEST(CoordinateTest, ValidValues) {
    for (const auto& coord : coordinates) {
        EXPECT_GT(coord.value, 0.0) << "Value is not positive";
        EXPECT_LT(coord.value, 1.0) << "Value exceeds threshold";
    }
}

TEST(CoordinateTest, NoMissingData) {
    for (const auto& coord : coordinates) {
        EXPECT_FALSE(std::isnan(coord.lat)) << "Latitude is missing";
        EXPECT_FALSE(std::isnan(coord.lon)) << "Longitude is missing";
        EXPECT_FALSE(std::isnan(coord.value)) << "Value is missing";
    }
}

TEST(CoordinateTest, DataLengthConsistency) {
    for (const auto& coord : coordinates) {
        EXPECT_EQ(sizeof(coord), sizeof(double) * 3) << "Coordinate does not have exactly three values";
    }
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
