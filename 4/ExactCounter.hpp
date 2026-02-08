#pragma once
#include <string>
#include <unordered_set>
#include <vector>

/**
 * Точный счётчик уникальных элементов.
 * Используется для сравнения с оценкой HyperLogLog.
 *
 * ВНИМАНИЕ: Требует O(N) памяти, где N — число уникальных элементов.
 * Не подходит для реальных больших потоков, только для тестирования.
 */
class ExactCounter {
 public:
  /**
   * Подсчитывает точное число уникальных элементов в векторе.
   * @param items Вектор строк
   * @return Количество уникальных элементов
   */
  static size_t count(const std::vector<std::string>& items) {
    // Используем хеш-таблицу для хранения уникальных элементов
    std::unordered_set<std::string> seen;
    for (const auto& item : items) {
      seen.insert(item);
    }
    return seen.size();
  }
};
