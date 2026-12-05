#include "image/image.h"
#include "output/jpeg_saver.h"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <stdexcept>
#include <string>

TEST_CASE("JpegSaver writes a JPEG image")
{
    const std::string path = "test_jpeg_saver.jpg";
    Image image(2, 2);
    image.setPixel(1, 0, Colour(1, 0.5, 0));

    const JpegSaver saver;
    saver.save(image, path);

    std::ifstream input(path, std::ios::binary);
    REQUIRE(input.good());

    input.seekg(0, std::ios::end);
    REQUIRE(input.tellg() > 4);

    char start[2];
    input.seekg(0, std::ios::beg);
    input.read(start, 2);
    REQUIRE(static_cast<unsigned char>(start[0]) == 0xFF);
    REQUIRE(static_cast<unsigned char>(start[1]) == 0xD8);

    char end[2];
    input.seekg(-2, std::ios::end);
    input.read(end, 2);
    REQUIRE(static_cast<unsigned char>(end[0]) == 0xFF);
    REQUIRE(static_cast<unsigned char>(end[1]) == 0xD9);
}

TEST_CASE("JpegSaver reports a failed write")
{
    const JpegSaver saver;
    const Image image(1, 1);

    REQUIRE_THROWS_AS(
        saver.save(image, "missing-directory/test.jpg"),
        std::runtime_error);
}
