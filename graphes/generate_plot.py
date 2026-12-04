import matplotlib.pyplot as plt
import pandas as pd

# Paramètres communs
group_spacing = 1
bar_spacing = 0.25
edgecolor = 'black'

# Un fichier CSV (colonnes : N_Threads,Time,Primitive) par application
applications = {
    'Philosophes':               "results/philosophes.csv",
    'Producer Consumer':         "results/producer_consumer.csv",
    'Reader Writer':             "results/reader_writer.csv",
    'Compare Lock':              "results/compare_lock.csv",
}

fig, axes = plt.subplots(2, 2, figsize=(14, 9))
axes = axes.flatten()  # pour parcourir les 4 sous-graphes avec une simple boucle

for ax, (titre, fichier) in zip(axes, applications.items()):
    data = pd.read_csv(fichier, sep=',')

    # Temps moyen pour chaque (nombre de threads, primitive) :
    # une ligne par nombre de threads, une colonne par primitive
    moyennes = data.pivot_table(index='N_Threads', columns='Primitive',
                                values='Time', aggfunc='mean')

    # Une série de barres par primitive (toutes celles présentes dans le fichier)
    time_means = {}
    for primitive in moyennes.columns:
        time_means[primitive] = moyennes[primitive].values
    
        # Écart-type du temps pour chaque (nombre de threads, primitive)
    ecarts = data.pivot_table(index='N_Threads', columns='Primitive',
                              values='Time', aggfunc='std')

    res = ax.grouped_bar(time_means, tick_labels=list(moyennes.index),
                         group_spacing=group_spacing, bar_spacing=bar_spacing,
                         edgecolor=edgecolor)

    # Barres de variance : un trait vertical (moyenne ± écart-type) sur chaque barre
    for conteneur, primitive in zip(res.bar_containers, moyennes.columns):
        x = []
        for barre in conteneur:
            x.append(barre.get_x() + barre.get_width() / 2)  # milieu de la barre
        ax.errorbar(x, moyennes[primitive].values, yerr=ecarts[primitive].values,
                    fmt='none', ecolor='black', capsize=3)

    ax.set_xlabel('Nombre de threads')
    ax.set_ylabel('Temps moyen (secondes)')
    ax.set_title(titre + ' - Comparaison des performances')
    ax.legend(loc='upper left')
    ax.grid(True)

plt.tight_layout()
plt.savefig("results/performances.png", dpi=150)
plt.show()
plt.close()