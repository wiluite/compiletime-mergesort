#include "merge_sort.h"
#include "types.h"
#include "integrals.h"
#include <string>

using namespace std;

// Compile-time предикаты сравнения элементов
template <class T, class U>
struct CT_CMP {
    static constexpr bool value = sizeof(T) < sizeof(U);
};

template <size_t T, size_t U>
struct CT_CMP<integral_constant<size_t, T>, integral_constant<size_t, U>> {
    static constexpr bool value = T < U;
};

// Проверка слияния двух сортированных списков
static_assert(is_same_v<CT_Merge<List<char, double>, List<short, int>, CT_CMP>, List<char, short, int, double>>);
static_assert(is_same_v<CT_Merge<index_sequence<1, 3, 5>, index_sequence<2, 4, 6>, CT_CMP>, index_sequence<1, 2, 3, 4, 5, 6>>);

// Проверка разделения списка на левую и правую половины
static_assert(is_same<CT_Split<List<int, int, char, char> >::Left, List<int, int>>::value);
static_assert(is_same<CT_Split<List<int, int, char, char> >::Right, List<char, char>>::value);
static_assert(is_same<CT_Split<index_sequence<1, 2, 3, 4, 5> >::Left, index_sequence<1, 2>>::value);
static_assert(is_same<CT_Split<index_sequence<1, 2, 3, 4, 5> >::Right, index_sequence<3, 4, 5>>::value);

// Проверка алгоритма MergeSort.
static_assert(std::is_same_v<CT_MergeSort<List<double, std::string, char, double, short>, CT_CMP>, List<char, short, double, double, std::string> >);
static_assert(std::is_same_v<CT_MergeSort<index_sequence<8, 0, 9, 3, 400, 2, 33, 13>, CT_CMP>, index_sequence<0, 2, 3, 8, 9, 13, 33, 400> >);

int main() {}
