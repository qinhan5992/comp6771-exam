#include <catch2/catch.hpp>

#include "q3.h"

#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <iostream>
// int main () {
//     q3::record rc = q3::record();
//     rc.set_value("zid", "z5565186");
//     std::cout << rc.get_value("zid");

// }

using namespace q3;

namespace {

auto student(std::string name, std::string zid, std::string degree) -> record {
    auto value = record{};
    value.set_value("name", std::move(name));
    value.set_value("zid", std::move(zid));
    value.set_value("degree", std::move(degree));
    return value;
}

} // namespace

TEST_CASE("record attributes can be inserted, updated, and deleted", "[record]") {
    auto value = record{};
    REQUIRE(value.count() == 0);
    REQUIRE_FALSE(value.has_attribute("name"));

    value.set_value("name", "Ada");
    value.set_value("zid", "z1234567");
    REQUIRE(value.count() == 2);
    REQUIRE(value.get_value("name") == "Ada");

    value.set_value("name", "Grace");
    REQUIRE(value.count() == 2);
    REQUIRE(value.get_value("name") == "Grace");

    REQUIRE(value.delete_attribute("zid"));
    REQUIRE_FALSE(value.delete_attribute("missing"));
    REQUIRE(value.count() == 1);
}

TEST_CASE("record stream operators round-trip ordinary and escaped text", "[record][stream]") {
    auto original = record{};
    original.set_value("first=name!", "the = character is awesome!");
    original.set_value("zid", "z1234567");

    auto output = std::ostringstream{};
    output << original;

    auto restored = record{};
    auto input = std::istringstream{output.str()};
    input >> restored;

    REQUIRE(restored.count() == 2);
    REQUIRE(restored.get_value("first=name!") == "the = character is awesome!");
    REQUIRE(restored.get_value("zid") == "z1234567");
}

TEST_CASE("record output follows the required line format", "[record][stream]") {
    auto value = record{};
    value.set_value("name", "Ada");
    auto output = std::ostringstream{};
    output << value;
    REQUIRE(output.str() == "{\nname=Ada\n}\n");
}

TEST_CASE("simple queries match values and reject missing attributes", "[query]") {
    auto value = student("Ada", "z1234567", "COMP");

    REQUIRE(query_equals{"name", "Ada"}.matches(value));
    REQUIRE_FALSE(query_equals{"name", "Grace"}.matches(value));
    REQUIRE(query_less_than{"zid", "z2000000"}.matches(value));
    REQUIRE(query_greater_than{"zid", "z1000000"}.matches(value));
    REQUIRE(query_starts_with{"degree", "CO"}.matches(value));

    REQUIRE_FALSE(query_equals{"missing", ""}.matches(value));
    REQUIRE_FALSE(query_less_than{"missing", "x"}.matches(value));
    REQUIRE_FALSE(query_greater_than{"missing", "x"}.matches(value));
    REQUIRE_FALSE(query_starts_with{"missing", ""}.matches(value));
}

TEST_CASE("queries compare strings lexicographically", "[query]") {
    auto value = record{};
    value.set_value("code", "10");

    REQUIRE(query_less_than{"code", "2"}.matches(value));
    REQUIRE_FALSE(query_greater_than{"code", "2"}.matches(value));
    REQUIRE(query_starts_with{"code", ""}.matches(value));
    REQUIRE_FALSE(query_starts_with{"code", "101"}.matches(value));
}

TEST_CASE("logical queries compose polymorphically", "[query][composite]") {
    auto value = student("Ada Lovelace", "z1234567", "COMP");
    auto name = query_starts_with("name", "Ada");
    auto degree = query_equals("degree", "COMP");
    auto wrong_zid = query_equals("zid", "z0000000");

    REQUIRE(query_and{name, degree}.matches(value));
    REQUIRE_FALSE(query_and{name, wrong_zid}.matches(value));
    std::cout << "this s " << query_and{name, wrong_zid}.matches(value);

    REQUIRE(query_or{wrong_zid, degree}.matches(value));
    REQUIRE(query_not{wrong_zid}.matches(value));
    REQUIRE_FALSE(query_not{degree}.matches(value));
}

TEST_CASE("database insert, select, and delete_matching", "[database]") {
    auto db = database{};
    db.insert(student("Ada", "z1234567", "COMP"));
    db.insert(student("Grace", "z2345678", "MATH"));
    db.insert(student("Alan", "z3456789", "COMP"));
    REQUIRE(db.count() == 3);

    auto const comp = query_equals{"degree", "COMP"};
    auto selected = db.select(comp);
    REQUIRE(selected.count() == 2);
    REQUIRE(db.count() == 3);

    REQUIRE(db.delete_matching(comp) == 2);
    REQUIRE(db.count() == 1);
    REQUIRE(db.delete_matching(comp) == 0);
}

TEST_CASE("database stream operators concatenate and recover records", "[database][stream]") {
    auto db = database{};
    db.insert(student("Ada", "z1234567", "COMP"));
    db.insert(student("Grace", "z2345678", "MATH"));

    auto output = std::ostringstream{};
    output << db;

    auto restored = database{};
    auto input = std::istringstream{output.str()};
    input >> restored;

    REQUIRE(restored.count() == 2);
    REQUIRE(restored.select(query_equals{"name", "Ada"}).count() == 1);
    REQUIRE(restored.select(query_equals{"name", "Grace"}).count() == 1);
}

TEST_CASE("reading an empty stream produces an empty database", "[database][stream]") {
    auto db = database{};
    auto input = std::istringstream{};
    input >> db;
    REQUIRE(db.count() == 0);
}

