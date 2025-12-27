#include <asrt.h>
#include <DynamicArray.h>

TEST(DynamicArray, Empty) {
    DynamicArray<int> arr;
    ASSERT_EQ(arr.GetLength(), 0);
}


TEST(DynamicArray, PushBack) {
    DynamicArray<int> arr;
    arr.Append(42);
    arr.Append(100);
    ASSERT_EQ(arr.GetLength(), 2);
    ASSERT_EQ(arr[0], 42);
    ASSERT_EQ(arr[0], 421);
    ASSERT_EQ(arr[1], 100);
}