#!/usr/bin/env python3
import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np

# Style
sns.set_style("whitegrid")
plt.rcParams['figure.figsize'] = (16, 10)

# Chargement
df = pd.read_csv('results/benchmark_results.csv')
df['word_range'] = df['word_min'].astype(str) + '-' + df['word_max'].astype(str)

# Figure
fig, axes = plt.subplots(2, 2, figsize=(16, 10))

# GRAPHIQUE 1 : Barres par alphabet
ax1 = axes[0, 0]

grouped = df.groupby(['alphabet', 'implementation'])['time_seconds'].mean().reset_index()
pivot = grouped.pivot(index='alphabet', columns='implementation', values='time_seconds')

x = np.arange(len(pivot.index))
width = 0.35

ax1.bar(x - width/2, pivot['matrice'], width, label='Matrice', color='#3498db', edgecolor='black')
ax1.bar(x + width/2, pivot['liste-chainee'], width, label='Liste chaînée', color='#e74c3c', edgecolor='black')

ax1.set_xlabel('Alphabet')
ax1.set_ylabel('Temps moyen (s)')
ax1.set_title('Performance par Alphabet')
ax1.set_xticks(x)
ax1.set_xticklabels(pivot.index)
ax1.legend()
ax1.grid(axis='y', alpha=0.3)

# GRAPHIQUE 2 : Courbes longueur mots
ax2 = axes[0, 1]

word_ranges = sorted(df['word_range'].unique(), key=lambda x: int(x.split('-')[0]))

for alpha in sorted(df['alphabet'].unique()):
    for impl in ['matrice', 'liste-chainee']:
        subset = df[(df['alphabet'] == alpha) & (df['implementation'] == impl)]
        times = [subset[subset['word_range'] == wr]['time_seconds'].mean() for wr in word_ranges]
        
        marker = 'o' if impl == 'matrice' else 's'
        linestyle = '-' if impl == 'matrice' else '--'
        
        ax2.plot(range(len(word_ranges)), times, marker=marker, linewidth=2, 
                label=f'{impl.capitalize()} α={alpha}', linestyle=linestyle)

ax2.set_xlabel('Longueur mots')
ax2.set_ylabel('Temps (s)')
ax2.set_title('Impact Longueur des Mots')
ax2.set_xticks(range(len(word_ranges)))
ax2.set_xticklabels(word_ranges)
ax2.legend(fontsize=8, ncol=2)
ax2.grid(alpha=0.3)

# GRAPHIQUE 3 : Heatmap Matrice
ax3 = axes[1, 0]

hm_mat = df[df['implementation'] == 'matrice'].pivot_table(
    index='word_range', columns='alphabet', values='time_seconds'
)

sns.heatmap(hm_mat, annot=True, fmt='.3f', cmap='YlOrRd', ax=ax3, 
            cbar_kws={'label': 'Temps (s)'})
ax3.set_title('Matrice - Temps d\'exécution')

# GRAPHIQUE 4 : Heatmap Liste chaînée
ax4 = axes[1, 1]

hm_hash = df[df['implementation'] == 'liste-chainee'].pivot_table(
    index='word_range', columns='alphabet', values='time_seconds'
)

sns.heatmap(hm_hash, annot=True, fmt='.3f', cmap='YlOrRd', ax=ax4, 
            cbar_kws={'label': 'Temps (s)'})
ax4.set_title('Liste chaînée - Temps d\'exécution')


plt.tight_layout()
plt.savefig('results/benchmark_analysis.png', dpi=300, bbox_inches='tight')

total_mat = df[df['implementation'] == 'matrice']['time_seconds'].sum()
total_hash = df[df['implementation'] == 'liste-chainee']['time_seconds'].sum()

print(f"\nTemps total Matrice : {total_mat:.4f}s")
print(f"Temps total Liste chaînée : {total_hash:.4f}s")

plt.show()