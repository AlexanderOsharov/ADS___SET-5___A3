#include <clocale>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include "ExactCounter.hpp"
#include "HyperLogLog.hpp"
#include "RandomStreamGen.hpp"

int main() {
  setlocale(LC_CTYPE, "rus");

  // === ТЕСТ 1: Проверка на малых данных ===
  std::cout << "\n=== ТЕСТ НА МАЛЫХ ДАННЫХ (69 уникальных элементов) ===\n";
  HyperLogLog test_hll(12);
  std::vector<std::string> test_stream = {
      "a", "b", "c", "d",    "e",      "f",       "g",   "h",   "i",  "j",
      "k", "l", "m", "n",    "o",      "p",       "q",   "r",   "s",  "t",
      "u", "v", "w", "x",    "y",      "z",       "A",   "B",   "C",  "D",
      "E", "F", "G", "H",    "I",      "J",       "K",   "L",   "M",  "N",
      "O", "P", "Q", "R",    "S",      "T",       "U",   "V",   "W",  "X",
      "Y", "Z", "0", "1",    "2",      "3",       "4",   "5",   "6",  "7",
      "8", "9", "-", "test", "unique", "element", "123", "456", "789"};

  for (const auto& item : test_stream) {
    test_hll.add(item);
  }
  double estimate = test_hll.estimate();
  std::cout << "Точное количество: " << test_stream.size() << "\n";
  std::cout << "Оценка HLL:        " << estimate << "\n";
  std::cout << "Относительная ошибка: "
            << std::abs(estimate - test_stream.size()) / test_stream.size()
            << " ("
            << std::abs(estimate - test_stream.size()) / test_stream.size() *
                   100
            << "%)\n";

  // === ТЕСТ 2: Проверка распределения хешей ===
  std::cout << "\n=== ТЕСТ РАСПРЕДЕЛЕНИЯ ХЕШЕЙ ===\n";
  const int NUM_HASHES = 100000;
  std::vector<int> buckets(1000, 0);
  for (int i = 0; i < NUM_HASHES; ++i) {
    std::string s = "test" + std::to_string(i);
    uint32_t h = HashFuncGen::hash(s);
    buckets[h % 1000]++;
  }
  double mean = NUM_HASHES / 1000.0;
  double variance = 0.0;
  for (int b : buckets) {
    variance += (b - mean) * (b - mean);
  }
  variance /= buckets.size();
  std::cout << "Среднее значение в бакете: " << mean << "\n";
  std::cout << "Дисперсия: " << variance << "\n";
  std::cout << "Ожидаемая дисперсия для равномерного распределения: ~" << mean
            << "\n";
  if (std::abs(variance - mean) < mean * 0.2) {
    std::cout << "✅ Хеш-функция даёт равномерное распределение\n";
  } else {
    std::cout << "⚠️  Возможны проблемы с равномерностью хеша\n";
  }

  // === ОСНОВНОЙ ЭКСПЕРИМЕНТ ===
  std::cout << "\n=== ОСНОВНОЙ ЭКСПЕРИМЕНТ ===\n";
  const int NUM_STREAMS = 5;
  const size_t STREAM_SIZE = 100000;
  const int B = 12;  // 4096 регистров -> теоретическая ошибка ~1.6%

  // Убедимся, что папка существует
#ifdef _WIN32
  system("if not exist data mkdir data");
#else
  system("mkdir -p data");
#endif

  std::ofstream out("data/results.csv");
  if (!out.is_open()) {
    std::cerr << "Ошибка: не удалось создать файл data/results.csv\n";
    return 1;
  }
  out << "stream_id,step,exact,hll_estimate\n";

  for (int sid = 1; sid <= NUM_STREAMS; ++sid) {
    std::cout << "Обработка потока " << sid << "...\n";
    RandomStreamGen gen(STREAM_SIZE, 42 + sid);
    HyperLogLog hll(B);

    // Обрабатываем поток частями по 5% (всего 20 шагов)
    for (int step = 1; step <= 20; ++step) {
      double frac = step * 0.05;
      auto prefix = gen.get_prefix(frac);

      // Сбрасываем HLL и добавляем все элементы до текущего момента
      // (в реальном потоке мы бы просто продолжали добавлять без сброса)
      hll.reset();
      for (const auto& item : prefix) {
        hll.add(item);
      }

      size_t exact = ExactCounter::count(prefix);
      double estimate = hll.estimate();

      out << sid << "," << frac << "," << exact << "," << estimate << "\n";
    }
  }

  std::cout << "Готово. Результаты сохранены в data/results.csv\n";
  return 0;
}
