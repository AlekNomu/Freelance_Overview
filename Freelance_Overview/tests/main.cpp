#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QStandardPaths>

int main(int argc, char ** argv)
{
    // Database tests must never touch the real database: Qt's test mode moves
    // QStandardPaths to dedicated "qttest" folders.
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setApplicationName("Freelance_Overview_tests");
    QCoreApplication app(argc, argv);

    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
