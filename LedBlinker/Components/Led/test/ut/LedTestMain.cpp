// ======================================================================
// \title  LedTestMain.cpp
// \author valedictorian101
// \brief  cpp file for Led component test main function
// ======================================================================

#include "LedTester.hpp"

TEST(Nominal, TestBlinking) {
    Components::LedTester tester;
    tester.testBlinking();
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
