# Compile-time MergeSort

Моя реализация во многом на основе примитивов из книги Йосьюттиса по шаблонам, 
плюс хитрости перевода из run-time в compile-time.

Модуль реализации.

```cpp
#pragma once

#include "primaries.h"
#include <type_traits>

// Реализация слияния двух сортированных списков

// Первичный шаблон
template <class L1, class L2, template <class, class> class Compare, bool = IsEmpty<L1>::value, bool = IsEmpty<L2>::value>
struct CT_MergeT;

// Шаблон псевдонима
template <class L1, class L2, template <class, class> class Compare>
using CT_Merge = typename CT_MergeT<L1, L2, Compare>::type;

// Первый базовый случай, когда при пустом списке возвращается второй список
template <class L1, class L2, template <class, class> class Compare>
struct CT_MergeT<L1, L2, Compare, true, false> {
    using type = L2;
};

// Второй базовый случай, симметричный
template <class L1, class L2, template <class, class> class Compare>
struct CT_MergeT<L1, L2, Compare, false, true> {
    using type = L1;
};

// Рекурсивный случай
template <class L1, class L2, template <class, class> class Compare, bool, bool>
struct CT_MergeT : std::conditional<Compare<Front<L1>, Front<L2>>::value,
                                    PushFront<CT_Merge<PopFront<L1>, L2, Compare>, Front<L1>>,
                                    PushFront<CT_Merge<L1, PopFront<L2>, Compare>, Front<L2>>
                                   > {};


// Реализация разделения списка на 2 половины

// Тип результата разделения
template <class L, class R>
struct CT_Parts {
    using Left = L;
    using Right = R;
};

// Первичный шаблон, совмещенный с рекурсивным случаем
template <class SourceList, class Left = EmptyList<SourceList>, std::size_t index = ListSize<SourceList> / 2>
struct CT_divide_2T : CT_divide_2T<PopFront<SourceList>, PushBack<Left, Front<SourceList>>, index - 1> {};

// Базовый случай когда половина исходного списка переброшена в левый список
template <class SourceList, class Left>
struct CT_divide_2T<SourceList, Left, 0> {
    using type = CT_Parts<Left, SourceList>;
};

// Шаблон псевдонима
template <class L>
using CT_divide_2 = typename CT_divide_2T<L>::type;

// Реализация главного алгоритма сортировки слиянием

// Первичный шаблон
template <class L, template <class, class> class Compare, int ListSize>
struct CT_MergeSortT;

// Шаблон псевдонима
template <class L, template <class, class> class Compare>
using CT_MergeSort = typename CT_MergeSortT<L, Compare, ListSize<L>>::type;

// Рекурсивный случай
template <class L, template <class, class> class Compare, int ListSize>
struct CT_MergeSortT {
    using LeftRight = CT_divide_2<L>;
    using Left = CT_MergeSort<typename LeftRight::Left, Compare>;
    using Right = CT_MergeSort<typename LeftRight::Right, Compare>;
    using type = CT_Merge<Left, Right, Compare>;
};

// Базовый случай, когда список пуст
template <class L, template <class, class> class Compare>
struct CT_MergeSortT<L, Compare, 0> {
    using type = L;    
};

// Базовый случай, когда в списке только 1 элемент 
template <class L, template <class, class> class Compare>
struct CT_MergeSortT<L, Compare, 1> {
    using type = L;    
};
```

Модуль проверки.

```cpp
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
static_assert(is_same<CT_divide_2<List<int, int, char, char> >::Left, List<int, int>>::value);
static_assert(is_same<CT_divide_2<List<int, int, char, char> >::Right, List<char, char>>::value);
static_assert(is_same<CT_divide_2<index_sequence<1, 2, 3, 4, 5> >::Left, index_sequence<1, 2>>::value);
static_assert(is_same<CT_divide_2<index_sequence<1, 2, 3, 4, 5> >::Right, index_sequence<3, 4, 5>>::value);

// Проверка алгоритма MergeSort.
static_assert(std::is_same_v<CT_MergeSort<List<std::string, char, double, short>, CT_CMP>, List<char, short, double, std::string> >);
static_assert(std::is_same_v<CT_MergeSort<index_sequence<8, 0, 9, 3, 2, 33, 13>, CT_CMP>, index_sequence<0, 2, 3, 8, 9, 13, 33> >);

int main() {}
```
