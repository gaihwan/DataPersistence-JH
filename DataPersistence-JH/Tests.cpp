#ifdef _DEBUG

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cstdio>
#include "IRepository.h"
#include "Repository.h"
#include "FileRepository.h"

using ::testing::Return;

// ---------------------------------------------------------------------------
// MockRepository
// ---------------------------------------------------------------------------
class MockRepository : public IRepository {
public:
    MOCK_METHOD(void, add, (const std::string& name), (override));
    MOCK_METHOD(std::vector<Item>, getAll, (), (const, override));
    MOCK_METHOD(void, deleteAll, (), (override));
};

// ===========================================================================
// Repository (in-memory) tests
// ===========================================================================
TEST(RepositoryTest, InitiallyEmpty) {
    Repository repo;
    EXPECT_TRUE(repo.getAll().empty());
}

TEST(RepositoryTest, AddSingleItem) {
    Repository repo;
    repo.add("Alpha");
    const auto items = repo.getAll();
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0].id,   1);
    EXPECT_EQ(items[0].name, "Alpha");
}

TEST(RepositoryTest, AddMultipleItemsAssignsSequentialIds) {
    Repository repo;
    repo.add("Alpha");
    repo.add("Beta");
    const auto items = repo.getAll();
    ASSERT_EQ(items.size(), 2u);
    EXPECT_EQ(items[0].id, 1);
    EXPECT_EQ(items[1].id, 2);
}

TEST(RepositoryTest, DeleteAllClearsItems) {
    Repository repo;
    repo.add("Alpha");
    repo.add("Beta");
    repo.deleteAll();
    EXPECT_TRUE(repo.getAll().empty());
}

TEST(RepositoryTest, IdResetsToOneAfterDeleteAll) {
    Repository repo;
    repo.add("First");
    repo.deleteAll();
    repo.add("Second");
    const auto items = repo.getAll();
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0].id, 1);
}

// ===========================================================================
// MockRepository interaction tests
// ===========================================================================
TEST(MockRepositoryTest, AddIsCalledWithCorrectName) {
    MockRepository mock;
    EXPECT_CALL(mock, add("MockItem")).Times(1);
    mock.add("MockItem");
}

TEST(MockRepositoryTest, GetAllReturnsInjectedItems) {
    MockRepository mock;
    std::vector<Item> fakeItems = { {1, "X"}, {2, "Y"} };
    EXPECT_CALL(mock, getAll()).WillOnce(Return(fakeItems));
    const auto result = mock.getAll();
    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0].name, "X");
    EXPECT_EQ(result[1].name, "Y");
}

TEST(MockRepositoryTest, DeleteAllIsCalled) {
    MockRepository mock;
    EXPECT_CALL(mock, deleteAll()).Times(1);
    mock.deleteAll();
}

// ===========================================================================
// FileRepository persistence tests
// ===========================================================================
class FileRepositoryTest : public ::testing::Test {
protected:
    const std::string testFile = "test_repo.json";

    void SetUp()    override { std::remove(testFile.c_str()); }
    void TearDown() override { std::remove(testFile.c_str()); }
};

TEST_F(FileRepositoryTest, InitiallyEmptyWhenNoFile) {
    FileRepository repo(testFile);
    EXPECT_TRUE(repo.getAll().empty());
}

TEST_F(FileRepositoryTest, PersistsItemAcrossReload) {
    {
        FileRepository repo(testFile);
        repo.add("Persist");
    }
    FileRepository repo2(testFile);
    const auto items = repo2.getAll();
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0].name, "Persist");
    EXPECT_EQ(items[0].id,   1);
}

TEST_F(FileRepositoryTest, PersistsMultipleItemsAcrossReload) {
    {
        FileRepository repo(testFile);
        repo.add("Alpha");
        repo.add("Beta");
        repo.add("Gamma");
    }
    FileRepository repo2(testFile);
    const auto items = repo2.getAll();
    ASSERT_EQ(items.size(), 3u);
    EXPECT_EQ(items[0].name, "Alpha");
    EXPECT_EQ(items[1].name, "Beta");
    EXPECT_EQ(items[2].name, "Gamma");
}

TEST_F(FileRepositoryTest, DeleteAllPersistsAcrossReload) {
    {
        FileRepository repo(testFile);
        repo.add("Alpha");
        repo.add("Beta");
        repo.deleteAll();
    }
    FileRepository repo2(testFile);
    EXPECT_TRUE(repo2.getAll().empty());
}

TEST_F(FileRepositoryTest, IdContinuesAfterReload) {
    {
        FileRepository repo(testFile);
        repo.add("First");
        repo.add("Second");
    }
    FileRepository repo2(testFile);
    repo2.add("Third");
    const auto items = repo2.getAll();
    ASSERT_EQ(items.size(), 3u);
    EXPECT_EQ(items[2].id,   3);
    EXPECT_EQ(items[2].name, "Third");
}

TEST_F(FileRepositoryTest, IdResetsAfterDeleteAllAndReload) {
    {
        FileRepository repo(testFile);
        repo.add("Old");
        repo.deleteAll();
    }
    FileRepository repo2(testFile);
    repo2.add("New");
    const auto items = repo2.getAll();
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0].id,   1);
    EXPECT_EQ(items[0].name, "New");
}

TEST_F(FileRepositoryTest, EscapesSpecialCharactersInName) {
    const std::string special = R"(say "hello" \world)";
    {
        FileRepository repo(testFile);
        repo.add(special);
    }
    FileRepository repo2(testFile);
    const auto items = repo2.getAll();
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0].name, special);
}

#endif // _DEBUG
