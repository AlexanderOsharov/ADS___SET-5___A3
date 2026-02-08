#include <clocale>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include "ExactCounter.hpp"
#include "HyperLogLogEnsemble.hpp"
#include "RandomStreamGen.hpp"

int main() {
  setlocale(LC_CTYPE, "rus");
  std::cout << "\n=== УЛУЧШЕННАЯ ВЕРСИЯ: АНСАМБЛЬ ИЗ 3 ОЦЕНОК ===\n";

  // Сравнение дисперсии на 5 потоках
  std::cout << "Тест стабильности на 5 потоках по 1000 элементов:\n";
  const size_t TEST_SIZE = 1000;
  std::vector<double> estimates;

  for (int i = 0; i < 5; ++i) {
    HyperLogLogEnsemble hll(12);
    RandomStreamGen gen(TEST_SIZE, 100 + i);
    auto stream = gen.get_full_stream();
    for (const auto& item : stream) hll.add(item);
    estimates.push_back(hll.estimate());
  }

  double mean = 0.0;
  for (double e : estimates) mean += e;
  mean /= estimates.size();

  double stddev = 0.0;
  for (double e : estimates) stddev += (e - mean) * (e - mean);
  stddev = std::sqrt(stddev / estimates.size());

  std::cout << "  Оценки: ";
  for (double e : estimates)
    std::cout << std::fixed << std::setprecision(1) << e << " ";
  std::cout << "\n  Среднее: " << mean << ", Стандартное отклонение: " << stddev
            << "\n";
  std::cout << "  Относительная дисперсия: " << (stddev / mean * 100) << "%\n";

  // Основной эксперимент
  std::cout << "\n=== ОСНОВНОЙ ЭКСПЕРИМЕНТ ===\n";
  const int NUM_STREAMS = 5;
  const size_t STREAM_SIZE = 100000;
  const int B = 12;

#ifdef _WIN32
  system("if not exist data mkdir data");
#else
  system("mkdir -p data");
#endif

  std::ofstream out("data/results_ensemble.csv");
  out << "stream_id,step,exact,hll_estimate\n";

  for (int sid = 1; sid <= NUM_STREAMS; ++sid) {
    std::cout << "Поток " << sid << "...\n";
    RandomStreamGen gen(STREAM_SIZE, 42 + sid);
    HyperLogLogEnsemble hll(B);
    for (int step = 1; step <= 20; ++step) {
      double frac = step * 0.05;
      auto prefix = gen.get_prefix(frac);
      hll.reset();
      for (const auto& item : prefix) hll.add(item);
      size_t exact = ExactCounter::count(prefix);
      double estimate = hll.estimate();
      out << sid << "," << frac << "," << exact << "," << estimate << "\n";
    }
  }

  std::cout << "Результаты сохранены в data/results_ensemble.csv\n";
  return 0;
}
