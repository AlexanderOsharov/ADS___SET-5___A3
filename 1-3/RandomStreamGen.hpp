#pragma once
#include <random>
#include <string>
#include <vector>

/**
 * Генератор случайных потоков строк для тестирования.
 * Генерирует строки длиной 1-30 символов из алфавита:
 *   - строчные буквы a-z
 *   - прописные буквы A-Z
 *   - цифры 0-9
 *   - тире '-'
 */
class RandomStreamGen {
 private:
  std::vector<std::string> stream_;  // Полный сгенерированный поток
  mutable std::mt19937 rng_;         // Генератор случайных чисел

  /**
   * Генерирует одну случайную строку заданной длины.
   * @param len Длина строки (1-30)
   * @param rng Генератор случайных чисел
   * @return Случайная строка
   */
  static std::string generate_random_string(int len, std::mt19937& rng) {
    const std::string chars =
        "abcdefghijklmnopqrstuvwxyz"  // 26 строчных
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"  // 26 прописных
        "0123456789"                  // 10 цифр
        "-";                          // 1 тире (итого 63 символа)

    std::uniform_int_distribution<> dis(0, static_cast<int>(chars.size()) - 1);
    std::string s;
    s.reserve(len);
    for (int i = 0; i < len; ++i) {
      s += chars[dis(rng)];
    }
    return s;
  }

 public:
  /**
   * Конструктор генератора.
   * @param total_size Общий размер потока (количество строк)
   * @param seed Семя для генератора случайных чисел (для воспроизводимости)
   */
  RandomStreamGen(size_t total_size, unsigned seed = 42) : rng_(seed) {
    stream_.reserve(total_size);
    // Распределение для случайной длины строки (1-30)
    std::uniform_int_distribution<> len_dis(1, 30);
    for (size_t i = 0; i < total_size; ++i) {
      int len = len_dis(rng_);
      stream_.push_back(generate_random_string(len, rng_));
    }
  }

  /**
   * Возвращает полный сгенерированный поток.
   */
  const std::vector<std::string>& get_full_stream() const { return stream_; }

  /**
   * Возвращает префикс потока заданной доли.
   * @param fraction Доля потока (0.0 - 1.0), например 0.05 = 5%
   * @return Вектор строк, составляющих префикс
   */
  std::vector<std::string> get_prefix(double fraction) const {
    size_t n = static_cast<size_t>(stream_.size() * fraction + 0.5);
    if (n > stream_.size()) n = stream_.size();
    return std::vector<std::string>(stream_.begin(), stream_.begin() + n);
  }
};
