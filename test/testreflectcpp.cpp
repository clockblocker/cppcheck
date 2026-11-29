#include "fixture.h"

#include <rfl/json.hpp>

#include <string>
#include <vector>

namespace {
    struct ReflectSmokePayload {
        std::string name;
        int severity{};
        std::vector<std::string> tags;
    };
}

class TestReflectCpp : public TestFixture {
public:
    TestReflectCpp() : TestFixture("TestReflectCpp") {}

private:
    void run() override {
        TEST_CASE(jsonRoundTrip);
    }

    void jsonRoundTrip() const {
        const ReflectSmokePayload original{"cppcheck-smoke", 42, {"c++20", "json"}};
        const std::string encoded = rfl::json::write(original);
        const auto decoded = rfl::json::read<ReflectSmokePayload>(encoded);
        ASSERT_EQUALS(true, decoded.has_value());
        ASSERT_EQUALS(original.name, decoded.value().name);
        ASSERT_EQUALS(original.severity, decoded.value().severity);
        ASSERT_EQUALS(original.tags.size(), decoded.value().tags.size());
        ASSERT_EQUALS(original.tags[0], decoded.value().tags[0]);
        ASSERT_EQUALS(original.tags[1], decoded.value().tags[1]);
    }
};

REGISTER_TEST(TestReflectCpp)
