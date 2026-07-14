#include <catch2/catch_test_macros.hpp>

#include "List.h"

TEST_CASE("PushBack adds elements to the end of the list", "[List][PushBack]")
{
    List list;

    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);

    REQUIRE(list.Size() == 3);
    REQUIRE_FALSE(list.Empty());

    // Элементы должны извлекаться с начала
    // в том же порядке, в котором добавлялись.
    REQUIRE(list.PopFront() == 10);
    REQUIRE(list.PopFront() == 20);
    REQUIRE(list.PopFront() == 30);

    REQUIRE(list.Empty());
}

TEST_CASE("PushFront adds elements to the beginning of the list",
    "[List][PushFront]")
{
    List list;

    list.PushFront(10);
    list.PushFront(20);
    list.PushFront(30);

    REQUIRE(list.Size() == 3);

    // Каждый новый элемент добавляется в начало:
    // итоговый порядок: 30, 20, 10.
    REQUIRE(list.PopFront() == 30);
    REQUIRE(list.PopFront() == 20);
    REQUIRE(list.PopFront() == 10);

    REQUIRE(list.Empty());
}

TEST_CASE("PopBack removes elements from the end of the list", "[List][PopBack]")
{
    List list;

    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);

    REQUIRE(list.PopBack() == 30);
    REQUIRE(list.Size() == 2);

    REQUIRE(list.PopBack() == 20);
    REQUIRE(list.Size() == 1);

    REQUIRE(list.PopBack() == 10);
    REQUIRE(list.Size() == 0);

    REQUIRE(list.Empty());
}

TEST_CASE("PopBack throws an exception for an empty list", "[List][PopBack]")
{
    List list;

    REQUIRE(list.Empty());

    REQUIRE_THROWS_AS(
        list.PopBack(),
        std::runtime_error
    );
}

TEST_CASE("PopFront removes elements from the beginning of the list", "[List][PopFront]")
{
    List list;

    list.PushBack(10);
    list.PushBack(20);
    list.PushBack(30);

    REQUIRE(list.PopFront() == 10);
    REQUIRE(list.Size() == 2);

    REQUIRE(list.PopFront() == 20);
    REQUIRE(list.Size() == 1);

    REQUIRE(list.PopFront() == 30);
    REQUIRE(list.Size() == 0);

    REQUIRE(list.Empty());
}

TEST_CASE("PopFront throws an exception for an empty list", "[List][PopFront]")
{
    List list;

    REQUIRE(list.Empty());

    REQUIRE_THROWS_AS(
        list.PopFront(),
        std::runtime_error
    );
}

TEST_CASE("Complex list usage scenario", "[List][Scenario]")
{
    List list;

    // Список: 10
    list.PushBack(10);

    // Список: 5, 10
    list.PushFront(5);

    // Список: 5, 10, 20
    list.PushBack(20);

    // Список: 1, 5, 10, 20
    list.PushFront(1);

    REQUIRE(list.Size() == 4);
    REQUIRE_FALSE(list.Empty());

    // Удаляем первый элемент.
    REQUIRE(list.PopFront() == 1);

    // Список: 5, 10, 20
    REQUIRE(list.Size() == 3);

    // Удаляем последний элемент.
    REQUIRE(list.PopBack() == 20);

    // Список: 5, 10
    REQUIRE(list.Size() == 2);

    // Добавляем элементы с двух сторон.
    list.PushBack(15);
    list.PushFront(2);

    // Список: 2, 15, 5, 10
    REQUIRE(list.Size() == 4);

    REQUIRE(list.PopFront() == 2);
    REQUIRE(list.PopBack() == 15);
    REQUIRE(list.PopFront() == 5);
    REQUIRE(list.PopBack() == 10);

    REQUIRE(list.Size() == 0);
    REQUIRE(list.Empty());
}