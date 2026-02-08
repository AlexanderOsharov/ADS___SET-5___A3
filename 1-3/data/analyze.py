import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

os.makedirs('../plots', exist_ok=True)

df = pd.read_csv('results.csv')

# === График №1: сравнение F0 и Nt для первого потока ===
stream1 = df[df['stream_id'] == 1]
plt.figure(figsize=(10, 6))
plt.plot(stream1['step'], stream1['exact'], label='F₀ (точное)', marker='o', linewidth=2)
plt.plot(stream1['step'], stream1['hll_estimate'], label='Nₜ (HLL)', marker='x', linewidth=2)
plt.xlabel('Доля обработанного потока')
plt.ylabel('Число уникальных элементов')
plt.title('График №1: Точное значение vs оценка HyperLogLog')
plt.legend()
plt.grid(True, linestyle='--', alpha=0.7)
plt.tight_layout()
plt.savefig('../plots/plot1.png', dpi=150)
print("Сохранён график №1: ../plots/plot1.png")

# === График №2: среднее и ±σ ===
stats = df.groupby('step').agg(
    mean_hll=('hll_estimate', 'mean'),
    std_hll=('hll_estimate', 'std')
).reset_index()

plt.figure(figsize=(10, 6))
plt.plot(stats['step'], stats['mean_hll'], label='E[Nₜ]', color='blue', linewidth=2)
plt.fill_between(
    stats['step'],
    stats['mean_hll'] - stats['std_hll'],
    stats['mean_hll'] + stats['std_hll'],
    color='blue',
    alpha=0.2,
    label='±σ'
)
plt.xlabel('Доля обработанного потока')
plt.ylabel('Оценка числа уникальных')
plt.title('График №2: Среднее и стандартное отклонение оценки')
plt.legend()
plt.grid(True, linestyle='--', alpha=0.7)
plt.tight_layout()
plt.savefig('../plots/plot2.png', dpi=15.)
print("Сохранён график №2: ../plots/plot2.png")

# === Анализ точности ===
df['rel_error'] = np.abs(df['hll_estimate'] - df['exact']) / df['exact']
mean_rel_err = df['rel_error'].mean()
std_rel_err = df['rel_error'].std()

m = 2**12
theoretical_error = 1.04 / np.sqrt(m)
theoretical_error_pess = 1.3 / np.sqrt(m)

print("\n=== Анализ точности ===")
print(f"Эмпирическая средняя относительная ошибка: {mean_rel_err:.4f} ({mean_rel_err*100:.2f}%)")
print(f"Теоретическая ошибка (1.04/√m):       {theoretical_error:.4f} ({theoretical_error*100:.2f}%)")
print(f"Пессимистическая (1.3/√m):           {theoretical_error_pess:.4f} ({theoretical_error_pess*100:.2f}%)")
print(f"Стандартное отклонение ошибки:       {std_rel_err:.4f}")

if mean_rel_err <= theoretical_error_pess * 1.2:
    print("✅ Эмпирическая точность укладывается в теоретические рамки.")
else:
    print("⚠️  Эмпирическая ошибка выше ожидаемой.")