#ifdef _DEBUG

#include <gtest/gtest.h>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

#else

#include "CLI.h"
#include "FileRepository.h"

int main() {
    FileRepository repo("data.json");
    CLI cli(repo);
    cli.run();
    return 0;
}

#endif
