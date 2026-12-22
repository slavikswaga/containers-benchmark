#include "vector.hpp"
#include "list.hpp"
#include "hash_map.hpp"
#include "alloc_tracker.hpp"
#include "scenarios.hpp"

#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <stdexcept>


TEST(VectorCtor, Default) {
    Vector<int> v;
    EXPECT_EQ(v.size(), 0u);
    EXPECT_EQ(v.capacity(), 0u);
    EXPECT_TRUE(v.empty());
}

TEST(VectorCtor, Sized) {
    Vector<int> v(5);
    EXPECT_EQ(v.capacity(), 5u);
    EXPECT_EQ(v.size(), 0u);
}

TEST(VectorCtor, MoveCtor) {
    Vector<int> v(5);
    v.push_back(1);
    Vector<int> v2(std::move(v));
    EXPECT_EQ(v2.size(), 1u);
    EXPECT_EQ(v.size(), 0u);
    EXPECT_EQ(v.capacity(), 0u);
}

TEST(VectorCtor, MoveAssign) {
    Vector<int> v(5);
    v.push_back(1);
    Vector<int> v2;
    v2 = std::move(v);
    EXPECT_EQ(v2.size(), 1u);
    EXPECT_EQ(v.size(), 0u);
}

TEST(VectorCtor, MoveAssignSelf) {
    Vector<int> v;
    v.push_back(1);
    v = std::move(v);
    EXPECT_EQ(v.size(), 1u);
}

TEST(VectorReserve, Increase) {
    Vector<int> v;
    v.push_back(1);
    v.reserve(10);
    EXPECT_GE(v.capacity(), 10u);
    EXPECT_EQ(v.size(), 1u);
    EXPECT_EQ(v[0], 1);
}

TEST(VectorReserve, NoOp) {
    Vector<int> v(10);
    v.reserve(5);
    EXPECT_EQ(v.capacity(), 10u);
}

TEST(VectorPushBack, Basic) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    EXPECT_EQ(v.size(), 2u);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_GE(v.capacity(), 2u);
}

TEST(VectorPopBack, Basic) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    EXPECT_EQ(v.pop_back(), 2);
    EXPECT_EQ(v.size(), 1u);
}

TEST(VectorPopBack, Empty) {
    Vector<int> v;
    EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(VectorInsert, AtEnd) {
    Vector<int> v;
    v.push_back(1);
    v.insert(1, 2);
    EXPECT_EQ(v.size(), 2u);
    EXPECT_EQ(v[1], 2);
}

TEST(VectorInsert, Middle) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(3);
    v.insert(1, 2);
    EXPECT_EQ(v.size(), 3u);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v[2], 3);
}

TEST(VectorInsert, OutOfRange) {
    Vector<int> v;
    v.push_back(1);
    EXPECT_THROW(v.insert(5, 2), std::out_of_range);
}

TEST(VectorErase, Middle) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.erase(1);
    EXPECT_EQ(v.size(), 2u);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[1], 3);
}

TEST(VectorErase, OutOfRange) {
    Vector<int> v;
    v.push_back(1);
    EXPECT_THROW(v.erase(5), std::out_of_range);
}

TEST(VectorIndex, ConstAndNonConst) {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    EXPECT_EQ(v[0], 10);
    const Vector<int>& cv = v;
    EXPECT_EQ(cv[1], 20);
}

TEST(VectorAt, Ok) {
    Vector<int> v;
    v.push_back(10);
    EXPECT_EQ(v.at(0), 10);
    const Vector<int>& cv = v;
    EXPECT_EQ(cv.at(0), 10);
}

TEST(VectorAt, OutOfRange) {
    Vector<int> v(5);
    EXPECT_THROW(v.at(10), std::out_of_range);
}

TEST(VectorBack, Basic) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    EXPECT_EQ(v.back(), 2);
    const Vector<int>& cv = v;
    EXPECT_EQ(cv.back(), 2);
}

TEST(VectorBack, Empty) {
    Vector<int> v;
    EXPECT_THROW(v.back(), std::out_of_range);
}

TEST(VectorShrink, Normal) {
    Vector<int> v;
    v.reserve(100);
    v.push_back(1);
    v.shrink_to_fit();
    EXPECT_LT(v.capacity(), 100u);
    EXPECT_EQ(v.size(), 1u);
    EXPECT_EQ(v[0], 1);
}

TEST(VectorShrink, Empty) {
    Vector<int> v;
    v.reserve(10);
    v.push_back(1);
    v.pop_back();
    EXPECT_EQ(v.capacity(), 0u);
    EXPECT_EQ(v.size(), 0u);
}

TEST(VectorShrink, NoOpWhenExact) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.shrink_to_fit();
    EXPECT_EQ(v.capacity(), 4u);
}

TEST(VectorIter, BeginEnd) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    int sum = 0;
    for (auto it = v.begin(); it != v.end(); ++it) sum += *it;
    EXPECT_EQ(sum, 3);
}

TEST(VectorIter, ConstBeginEnd) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    int sum = 0;
    for (auto it = v.cbegin(); it != v.cend(); ++it) sum += *it;
    EXPECT_EQ(sum, 3);
}

TEST(VectorIter, Operators) {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    auto it = v.begin();
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*++it, 20);
    EXPECT_EQ(*it++, 20);
    EXPECT_EQ(*it, 30);
    EXPECT_EQ(*--it, 20);
    EXPECT_EQ(*it--, 20);
    EXPECT_EQ(*it, 10);
    it += 2;
    EXPECT_EQ(*it, 30);
    it -= 2;
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*(it + 2), 30);
    EXPECT_EQ(*(it - 0), 10);
    EXPECT_EQ(*(it + 2 - 1), 20);
    EXPECT_EQ(it[1], 20);
    EXPECT_TRUE(it < v.end());
    EXPECT_TRUE(v.end() > it);
    EXPECT_TRUE(it <= it);
    EXPECT_TRUE(it >= it);
    EXPECT_EQ(v.end() - v.begin(), 3);
}

TEST(VectorIter, ConstIterOperators) {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    auto it = v.cbegin();
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*++it, 20);
    EXPECT_EQ(*it++, 20);
    EXPECT_EQ(*it, 30);
    EXPECT_EQ(*--it, 20);
    EXPECT_EQ(*it--, 20);
    EXPECT_EQ(*it, 10);
    it += 2;
    EXPECT_EQ(*it, 30);
    it -= 2;
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*(it + 2), 30);
    EXPECT_EQ(*(it - 0), 10);
    EXPECT_EQ(*(it + 2 - 1), 20);
    EXPECT_EQ(it[1], 20);
    EXPECT_TRUE(it < v.cend());
    EXPECT_TRUE(v.cend() > it);
    EXPECT_EQ(v.cend() - v.cbegin(), 3);
}

TEST(VectorIter, Constness) {
    Vector<unsigned int> vec(5);
    auto it = vec.cbegin();
    EXPECT_TRUE(std::is_const_v<std::remove_reference_t<decltype(*it)>>);
    auto it2 = vec.begin();
    EXPECT_FALSE(std::is_const_v<std::remove_reference_t<decltype(*it2)>>);
}

TEST(VectorSwap, Basic) {
    Vector<int> a, b;
    a.push_back(1);
    b.push_back(2);
    a.swap(b);
    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(a[0], 2);
    EXPECT_EQ(b[0], 1);
}

TEST(ListTest, EmptyAndSize)
{
    DoubleLinkedList<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);


    list.push_back(1);

    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 1u);
}

TEST(ListTest, FrontBackThrowOnEmpty)
{
    DoubleLinkedList<int> list;

    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
}

TEST(ListTest, PushFrontBackAndFrontBack)
{
    DoubleLinkedList<int> list;

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 3);

    list.push_front(0);
    EXPECT_EQ(list.front(), 0);
    EXPECT_EQ(list.back(), 3);
    EXPECT_EQ(list.size(), 4u);
}

TEST(ListTest, PopFrontBack)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.pop_front();
    EXPECT_EQ(list.front(), 2);
    EXPECT_EQ(list.size(), 2u);

    list.pop_back();
    EXPECT_EQ(list.back(), 2);
    EXPECT_EQ(list.size(), 1u);

    list.pop_back();
    EXPECT_TRUE(list.empty());

    // pop на пустом не должен падать
    EXPECT_NO_THROW(list.pop_front());
    EXPECT_NO_THROW(list.pop_back());
    EXPECT_TRUE(list.empty());
}

TEST(ListTest, GetAtAndSubscript)
{
    DoubleLinkedList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    EXPECT_EQ(list.getAt(0), 10);
    EXPECT_EQ(list.getAt(1), 20);
    EXPECT_EQ(list.getAt(2), 30);

    EXPECT_EQ(list[0], 10);
    EXPECT_EQ(list[1], 20);
    EXPECT_EQ(list[2], 30);

    EXPECT_THROW(list.getAt(3), std::out_of_range);
    EXPECT_THROW(list[3], std::out_of_range);
}

TEST(ListTest, Insert)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(3);

    list.insert(1, 2);   // вставка в середину

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.getAt(0), 1);
    EXPECT_EQ(list.getAt(1), 2);
    EXPECT_EQ(list.getAt(2), 3);

    list.insert(0, 0);   // вставка в начало
    EXPECT_EQ(list.front(), 0);
    EXPECT_EQ(list.size(), 4u);

    list.insert(list.size(), 4); // вставка в конец
    EXPECT_EQ(list.back(), 4);
    EXPECT_EQ(list.size(), 5u);
}

TEST(ListTest, Erase)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.erase(1);   // удалить 2

    EXPECT_EQ(list.size(), 2u);
    EXPECT_EQ(list.getAt(0), 1);
    EXPECT_EQ(list.getAt(1), 3);

    list.erase(0);
    EXPECT_EQ(list.front(), 3);
    EXPECT_EQ(list.size(), 1u);

    list.erase(0);
    EXPECT_TRUE(list.empty());

    EXPECT_THROW(list.erase(0), std::out_of_range);
}

TEST(ListTest, Clear)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.clear();

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);

    list.push_back(4);
    EXPECT_EQ(list.front(), 4);
    EXPECT_EQ(list.back(), 4);
    EXPECT_EQ(list.size(), 1u);
}

TEST(ListTest, Iterators)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();

    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, list.end());

    auto last = list.end();
    --last;
    EXPECT_EQ(*last, 3);
    --last;
    EXPECT_EQ(*last, 2);
    --last;
    EXPECT_EQ(*last, 1);
}

TEST(ListTest, ConstIterators)
{
    DoubleLinkedList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    const auto& c = list;

    auto it = c.cbegin();

    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    ++it;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, c.cend());

    auto last = c.cend();
    --last;
    EXPECT_EQ(*last, 3);
}

TEST(ListTest, CopyConstructor)
{
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);

    DoubleLinkedList<int> b(a);

    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.front(), 1);
    EXPECT_EQ(b.back(), 2);

    b.front() = 100;

    EXPECT_EQ(a.front(), 1);
    EXPECT_EQ(b.front(), 100);
}

TEST(ListTest, MoveCtor) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);
    DoubleLinkedList<int> b(std::move(a));
    EXPECT_EQ(b.size(), 2u);
    EXPECT_EQ(b.front(), 1);
    EXPECT_EQ(a.size(), 0u);
}

TEST(ListTest, MoveAssign) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    DoubleLinkedList<int> b;
    b.push_back(2);
    b = std::move(a);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(b.front(), 1);
    EXPECT_EQ(a.size(), 0u);
}

TEST(ListTest, MoveAssignSelf) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    a = std::move(a);
    EXPECT_EQ(a.size(), 1u);
}

TEST(ListTest, ConstFrontBack) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);
    const auto& ca = a;
    EXPECT_EQ(ca.front(), 1);
    EXPECT_EQ(ca.back(), 2);
}

TEST(ListTest, NonConstFrontBack) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);
    a.front() = 10;
    a.back() = 20;
    EXPECT_EQ(a.front(), 10);
    EXPECT_EQ(a.back(), 20);
}

TEST(ListTest, Swap) {
    DoubleLinkedList<int> a, b;
    a.push_back(1);
    b.push_back(2);
    a.swap(b);
    EXPECT_EQ(a.front(), 2);
    EXPECT_EQ(b.front(), 1);
}

TEST(ListTest, PushPopEmpty) {
    DoubleLinkedList<int> a;
    EXPECT_NO_THROW(a.pop_front());
    EXPECT_NO_THROW(a.pop_back());
    EXPECT_TRUE(a.empty());
    a.push_back(1);
    a.pop_front();
    EXPECT_TRUE(a.empty());
    a.push_front(2);
    a.pop_back();
    EXPECT_TRUE(a.empty());
}

TEST(ListTest, GetAtOutOfRange) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    EXPECT_THROW(a.getAt(1), std::out_of_range);
    EXPECT_THROW(a[1], std::out_of_range);
}

TEST(ListTest, ConstIterOperators) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);
    const auto& ca = a;
    auto it = ca.cbegin();
    EXPECT_EQ(*it, 1);
    auto it2 = it++;
    EXPECT_EQ(*it2, 1);
    EXPECT_EQ(*it, 2);
    auto it3 = it--;
    EXPECT_EQ(*it3, 2);
    EXPECT_EQ(*it, 1);
    ++it;
    ++it;
    EXPECT_EQ(it, ca.cend());
}

TEST(ListTest, EraseOutOfRange) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    EXPECT_THROW(a.erase(5), std::out_of_range);
}

TEST(ListTest, InsertAtFrontBack) {
    DoubleLinkedList<int> a;
    a.insert(0, 1);
    EXPECT_EQ(a.front(), 1);
    a.insert(1, 2);
    EXPECT_EQ(a.back(), 2);
    a.insert(0, 0);
    EXPECT_EQ(a.front(), 0);
    EXPECT_EQ(a.size(), 3u);
}

TEST(ListTest, ClearThenReuse) {
    DoubleLinkedList<int> a;
    a.push_back(1);
    a.push_back(2);
    a.clear();
    EXPECT_TRUE(a.empty());
    a.push_front(3);
    EXPECT_EQ(a.front(), 3);
    EXPECT_EQ(a.size(), 1u);
}

TEST(HashMapTest, EmptyAndSize)
{
    Hash_map<int, int> map;

    EXPECT_TRUE(map.empty());
    EXPECT_EQ(map.size(), 0u);
    EXPECT_EQ(map.bucket_count(), 4u);

    map.insert(1, 10);

    EXPECT_FALSE(map.empty());
    EXPECT_EQ(map.size(), 1u);
}

TEST(HashMapTest, InsertAndFind)
{
    Hash_map<int, int> map;

    map.insert(1, 10);
    map.insert(2, 20);

    EXPECT_EQ(map.size(), 2u);

    auto it1 = map.find(1);
    ASSERT_NE(it1, map.end());
    EXPECT_EQ(it1->first, 1);
    EXPECT_EQ(it1->second, 10);

    auto it2 = map.find(2);
    ASSERT_NE(it2, map.end());
    EXPECT_EQ(it2->second, 20);

    EXPECT_EQ(map.find(3), map.end());
}

TEST(HashMapTest, InsertExistingKeyDoesNotOverwrite)
{
    Hash_map<int, int> map;

    map.insert(1, 10);
    map.insert(1, 20);

    EXPECT_EQ(map.size(), 1u);
    EXPECT_EQ(map.at(1), 10);
}

TEST(HashMapTest, AtThrowsOnMissingKey)
{
    Hash_map<int, int> map;

    EXPECT_THROW(map.at(1), std::out_of_range);

    map[1] = 10;
    EXPECT_EQ(map.at(1), 10);
    EXPECT_THROW(map.at(2), std::out_of_range);
}

TEST(HashMapTest, Count)
{
    Hash_map<int, int> map;

    EXPECT_EQ(map.count(1), 0u);

    map[1] = 10;
    EXPECT_EQ(map.count(1), 1u);
    EXPECT_EQ(map.count(2), 0u);
}

TEST(HashMapTest, Erase)
{
    Hash_map<int, int> map;

    map[1] = 10;
    map[2] = 20;

    EXPECT_TRUE(map.erase(1));
    EXPECT_EQ(map.size(), 1u);
    EXPECT_EQ(map.count(1), 0u);
    EXPECT_EQ(map.at(2), 20);

    EXPECT_FALSE(map.erase(1));
    EXPECT_EQ(map.size(), 1u);

    EXPECT_TRUE(map.erase(2));
    EXPECT_TRUE(map.empty());
}

TEST(HashMapTest, LoadFactorAndMaxLoadFactor)
{
    Hash_map<int, int> map;

    EXPECT_FLOAT_EQ(map.get_max_load_factor(), 1.5f);
    EXPECT_FLOAT_EQ(map.load_factor(), 0.0f);

    map[1] = 10;

    EXPECT_GT(map.load_factor(), 0.0f);
    EXPECT_LE(map.load_factor(), map.get_max_load_factor());

    map.set_max_load_factor(0.5f);
    EXPECT_FLOAT_EQ(map.get_max_load_factor(), 0.5f);

    map.set_max_load_factor(-1.0f);
    EXPECT_FLOAT_EQ(map.get_max_load_factor(), 0.5f);
}

TEST(HashMapTest, ReserveAndRehash)
{
    Hash_map<int, int> map;
    map.set_max_load_factor(1.0f);

    map.reserve(10);
    EXPECT_GE(map.bucket_count(), 10u);

    map.rehash(32);
    EXPECT_EQ(map.bucket_count(), 32u);

    map[1] = 10;
    map[2] = 20;

    map.rehash(64);
    EXPECT_EQ(map.bucket_count(), 64u);
    EXPECT_EQ(map.at(1), 10);
    EXPECT_EQ(map.at(2), 20);
}

TEST(HashMapTest, OperatorBracket) {
    Hash_map<int, int> map;
    map[1] = 10;
    map[2] = 20;
    EXPECT_EQ(map[1], 10);
    EXPECT_EQ(map[2], 20);
    EXPECT_EQ(map.size(), 2u);

    map[1] = 100;
    EXPECT_EQ(map[1], 100);
    EXPECT_EQ(map.size(), 2u);
}

TEST(HashMapTest, FindConst) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    const auto& cmap = map;
    auto it = cmap.find(1);
    ASSERT_NE(it, cmap.end());
    EXPECT_EQ(it->first, 1);
    EXPECT_EQ(it->second, 10);
    EXPECT_EQ(cmap.find(2), cmap.end());
}

TEST(HashMapTest, AtConst) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    const auto& cmap = map;
    EXPECT_EQ(cmap.at(1), 10);
    EXPECT_THROW(cmap.at(2), std::out_of_range);
}

TEST(HashMapTest, Iterators) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    map.insert(2, 20);
    int sum = 0;
    for (auto it = map.begin(); it != map.end(); ++it) {
        sum += it->second;
    }
    EXPECT_EQ(sum, 30);

    const auto& cmap = map;
    int sum2 = 0;
    for (auto it = cmap.cbegin(); it != cmap.cend(); ++it) {
        sum2 += it->second;
    }
    EXPECT_EQ(sum2, 30);
}

TEST(HashMapTest, CopyAndMove) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    map.insert(2, 20);

    Hash_map<int, int> copy(map);
    EXPECT_EQ(copy.size(), 2u);
    EXPECT_EQ(copy.at(1), 10);

    Hash_map<int, int> moved(std::move(copy));
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_EQ(moved.at(2), 20);

    Hash_map<int, int> assigned;
    assigned = map;
    EXPECT_EQ(assigned.size(), 2u);

    Hash_map<int, int> moveAssigned;
    moveAssigned = std::move(assigned);
    EXPECT_EQ(moveAssigned.size(), 2u);
}

TEST(HashMapTest, SelfAssignment) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    map = map;
    EXPECT_EQ(map.size(), 1u);
    map = std::move(map);
    EXPECT_EQ(map.size(), 1u);
}

TEST(HashMapTest, Swap) {
    Hash_map<int, int> a, b;
    a.insert(1, 10);
    b.insert(2, 20);
    a.swap(b);
    EXPECT_EQ(a.at(2), 20);
    EXPECT_EQ(b.at(1), 10);
}

TEST(HashMapTest, RehashZero) {
    Hash_map<int, int> map;
    map.rehash(0);
    EXPECT_EQ(map.bucket_count(), 1u);
}

TEST(HashMapTest, ReserveZero) {
    Hash_map<int, int> map;
    map.reserve(0);
    EXPECT_GE(map.bucket_count(), 1u);
}

TEST(HashMapTest, EraseMissingOnEmpty) {
    Hash_map<int, int> map;
    EXPECT_FALSE(map.erase(1));
}

TEST(HashMapTest, FindOnEmpty) {
    Hash_map<int, int> map;
    EXPECT_EQ(map.find(1), map.end());
    const auto& cmap = map;
    EXPECT_EQ(cmap.find(1), cmap.end());
}

TEST(HashMapTest, CountOnEmpty) {
    Hash_map<int, int> map;
    EXPECT_EQ(map.count(1), 0u);
}

TEST(HashMapTest, AtOnEmpty) {
    Hash_map<int, int> map;
    EXPECT_THROW(map.at(1), std::out_of_range);
    const auto& cmap = map;
    EXPECT_THROW(cmap.at(1), std::out_of_range);
}

TEST(HashMapTest, IteratorIncrementPost) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    map.insert(2, 20);
    auto it = map.begin();
    auto it2 = it++;
    EXPECT_NE(it, it2);
}

TEST(HashMapTest, ConstIteratorIncrementPost) {
    Hash_map<int, int> map;
    map.insert(1, 10);
    map.insert(2, 20);
    const auto& cmap = map;
    auto it = cmap.cbegin();
    auto it2 = it++;
    EXPECT_NE(it, it2);
}

TEST(AllocTracker, Basic) {
    ScopedAllocTracking t;
    int* volatile p = new int(42);
    benchmark::DoNotOptimize(p);
    delete p;
    EXPECT_GE(t.allocs(), 1u);
    EXPECT_GE(t.total_bytes(), sizeof(int));
    EXPECT_GT(t.avg_block(), 0.0);
}

TEST(AllocTracker, PmrArena) {
    PmrArena a;
    a.release();
    EXPECT_EQ(PmrArena::buf_size, 4u * 1024 * 1024);
}

TEST(Scenarios, MakeBase) {
    auto v = make_base(100);
    EXPECT_EQ(v.size(), 100u);
}

TEST(Scenarios, MakeKeys) {
    auto k = make_keys(10);
    EXPECT_EQ(k.size(), 10u);
}