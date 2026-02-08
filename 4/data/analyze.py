import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

os.makedirs('plots', exist_ok=True)

# Загрузка данных
df_base = pd.read_csv('results.csv')          # Базовая версия
df_ens = pd.read_csv('results_ensemble.csv')  # Ансамбль

# Анализ точности и дисперсии
df_base['rel_error'] = np.abs(df_base['hll_estimate'] - df_base['exact']) / df_base['exact']
df_ens['rel_error'] = np.abs(df_ens['hll_estimate'] - df_ens['exact']) / df_ens['exact']

mean_err_base = df_base['rel_error'].mean()
std_err_base = df_base['rel_error'].std()
mean_err_ens = df_ens['rel_error'].mean()
std_err_ens = df_ens['rel_error'].std()

print("="*70)
print("СРАВНЕНИЕ БАЗОВОЙ ВЕРСИИ И АНСАМБЛЯ")
print("="*70)
print(f"Базовая версия (1 экземпляр):")
print(f"  Средняя ошибка:    {mean_err_base*100:.3f}%")
print(f"  Стандартное откл.: {std_err_base*100:.3f}%")
print()
print(f"Ансамбль (3 экземпляра, медиана):")
print(f"  Средняя ошибка:    {mean_err_ens*100:.3f}%")
print(f"  Стандартное откл.: {std_err_ens*100:.3f}%")
print()
reduction = (std_err_base - std_err_ens) / std_err_base * 100
print(f"Снижение дисперсии: {reduction:.1f}%")
print("="*70)

# Визуализация стабильности оценок
plt.figure(figsize=(12, 6))
steps = df_base[df_base['stream_id'] == 1]['step']
exact = df_base[df_base['stream_id'] == 1]['exact']

plt.plot(steps, exact, 'k-', label='Точное значение', linewidth=2.5)

# Показываем разброс оценок для 5 потоков
for sid in range(1, 6):
    base_vals = df_base[df_base['stream_id'] == sid]['hll_estimate']
    ens_vals = df_ens[df_ens['stream_id'] == sid]['hll_estimate']
    if sid == 1:
        plt.plot(steps, base_vals, 'b--', alpha=0.3, linewidth=1, label='Базовая (5 потоков)')
        plt.plot(steps, ens_vals, 'r-.', alpha=0.3, linewidth=1, label='Ансамбль (5 потоков)')
    else:
        plt.plot(steps, base_vals, 'b--', alpha=0.3, linewidth=1)
        plt.plot(steps, ens_vals, 'r-.', alpha=0.3, linewidth=1)

plt.xlabel('Доля потока'); plt.ylabel('Уникальные элементы')
plt.title('Сравнение стабильности: базовая версия vs ансамбль')
plt.legend(); plt.grid(True, alpha=0.3)
plt.tight_layout()
plt.savefig('plots/stability_comparison.png', dpi=150)
print("\nСохранён график стабильности: plots/stability_comparison.png")