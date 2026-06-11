#define BOOST_TEST_MODULE my_test_module
#include <boost/test/included/unit_test.hpp>

//NOTE: add ../boost.props to your project to include Boost libraries
//NOTE2: read about Boost.Test at https://www.boost.org/doc/libs/latest/libs/test/doc/html/index.html

BOOST_AUTO_TEST_CASE(my_test_case) {
    std::vector<int> a{ 1, 2 };
    std::vector<int> b{ 1, 2 };
    BOOST_TEST(a == b);
}
