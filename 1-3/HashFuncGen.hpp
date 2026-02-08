#pragma once
#include <cstdint>
#include <string>

/**
 * Генератор хеш-функций для строк.
 * Использует FNV-1a (32-bit), который обеспечивает отличное равномерное
 * распределение.
 *
 * Источник: http://www.isthe.com/chongo/tech/comp/fnv/
 */
class HashFuncGen {
 public:
  /**
   * Вычисляет 32-битный хеш строки с использованием FNV-1a.
   * @param key Входная строка
   * @return 32-битное хеш-значение
   */
  static uint32_t hash(const std::string& key) {
    // FNV-1a константы
    const uint32_t FNV_prime = 16777619U;
    const uint32_t FNV_offset_basis = 2166136261U;

    uint32_t h = FNV_offset_basis;
    for (char c : key) {
      h ^= static_cast<uint32_t>(c);
      h *= FNV_prime;
    }
    return h;
  }
};
