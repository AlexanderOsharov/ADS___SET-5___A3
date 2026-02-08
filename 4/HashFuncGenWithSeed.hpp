#pragma once
#include <cstdint>
#include <string>

/**
 * Хеш-функция FNV-1a с параметром сида для генерации независимых хешей.
 * Позволяет создавать несколько независимых потоков оценок.
 */
class HashFuncGenWithSeed {
 public:
  static uint32_t hash(const std::string& key, uint32_t seed = 2166136261U) {
    const uint32_t FNV_prime = 16777619U;
    uint32_t h = seed;
    for (char c : key) {
      h ^= static_cast<uint32_t>(static_cast<unsigned char>(c));
      h *= FNV_prime;
    }
    return h;
  }
};
