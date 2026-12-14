#pragma once

#include <cstdint>

#include "boost/multiprecision/cpp_int.hpp"

// используется для вывода порядка группы
using BigInt = boost::multiprecision::cpp_int;

// используется для хранения перестановок
// если вдруг нужно будет задавать перестановки на > 256 элементах,
// надо поставить беззнаковый тип большего ранга
using PointId = unsigned short;