#include "main.cpp"
#include <gtest/gtest.h>

TEST(HasDuplicatesTest, HandlesIntArray) {
  int arrNoDup[] = {1, 2, 3, 4, 5};
  int arrWithDup[] = {1, 2, 3, 2, 5};

  EXPECT_FALSE(hasDuplicates(arrNoDup, 5));
  EXPECT_TRUE(hasDuplicates(arrWithDup, 5));
}

TEST(HasDuplicatesTest, HandlesDoubleArray) {
  double arrNoDup[] = {1.1, 2.2, 3.3};
  double arrWithDup[] = {1.1, 2.2, 1.1};

  EXPECT_FALSE(hasDuplicates(arrNoDup, 3));
  EXPECT_TRUE(hasDuplicates(arrWithDup, 3));
}

class CircularDoublyListTest : public ::testing::Test {
protected:
  CircularDoublyList<int> list;
};

TEST_F(CircularDoublyListTest, AddAndFindElements) {
  list.add(10);
  list.add(20);

  EXPECT_TRUE(list.find(10));
  EXPECT_TRUE(list.find(20));
  EXPECT_FALSE(list.find(40));
}

TEST_F(CircularDoublyListTest, RemoveElements) {
  list.add(10);
  list.add(20);
  list.add(30);

  EXPECT_TRUE(list.remove(20));
  EXPECT_FALSE(list.find(20));
  EXPECT_TRUE(list.find(10));
  EXPECT_TRUE(list.find(30));
}

TEST_F(CircularDoublyListTest, RemoveLastElement) {
  list.add(100);
  EXPECT_TRUE(list.remove(100));
  EXPECT_FALSE(list.find(100));
}

TEST_F(CircularDoublyListTest, ClearList) {
  list.add(1);
  list.add(2);
  list.clear();
  EXPECT_FALSE(list.find(1));
  EXPECT_FALSE(list.find(2));
}

TEST(CircularDoublyListStringTest, HandlesStrings) {
  CircularDoublyList<std::string> strList;
  strList.add("Lviv");
  strList.add("Polytechnic");

  EXPECT_TRUE(strList.find("Lviv"));
  EXPECT_TRUE(strList.remove("Polytechnic"));
  EXPECT_FALSE(strList.find("Polytechnic"));
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}