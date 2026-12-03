import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

# Common parameters
group_spacing = 1
bar_spacing = 0.25
edgecolor = 'black'
ax_grid = True
ncols = 2

phil = pd.read_csv("results/philosophes.csv", sep=',')
prod_cons = pd.read_csv("results/producer_consumer.csv", sep=',')
# read_writ = pd.read_csv("results/reader_writer.csv", sep=',')
# compare_lock = pd.read_csv("results/copare_lock.csv", sep=',')

fig, (ax1, ax2) = plt.subplots(2, 1)

# Philosophes 
phil_posix = phil.query("Primitive == 'POSIX'")
phil_tas = phil.query("Primitive == 'TAS'")

phil_posix_2_mean   = phil_posix.query("N_Threads == 2")['Time'].values.mean()
phil_posix_4_mean   = phil_posix.query("N_Threads == 4")['Time'].values.mean()
phil_posix_8_mean   = phil_posix.query("N_Threads == 8")['Time'].values.mean()
phil_posix_16_mean  = phil_posix.query("N_Threads == 16")['Time'].values.mean()
phil_posix_32_mean  = phil_posix.query("N_Threads == 32")['Time'].values.mean()

phil_tas_2_mean   = phil_tas.query("N_Threads == 2")['Time'].values.mean()
phil_tas_4_mean   = phil_tas.query("N_Threads == 4")['Time'].values.mean()
phil_tas_8_mean   = phil_tas.query("N_Threads == 8")['Time'].values.mean()
phil_tas_16_mean  = phil_tas.query("N_Threads == 16")['Time'].values.mean()
phil_tas_32_mean  = phil_tas.query("N_Threads == 32")['Time'].values.mean()

time_means = {
    'Posix' : (phil_posix_2_mean, phil_posix_4_mean, phil_posix_8_mean, phil_posix_16_mean, phil_posix_32_mean),
    'Tas'   : (phil_tas_2_mean, phil_tas_4_mean, phil_tas_8_mean, phil_tas_16_mean, phil_tas_32_mean)
}

res = ax1.grouped_bar(time_means, tick_labels=(2, 4, 8, 16, 32), group_spacing=group_spacing, bar_spacing=bar_spacing, edgecolor=edgecolor)
        
ax1.set_ylabel('Time (seconds)')
ax1.set_title('Philosophes - Performance comparaison')
ax1.legend(loc='upper left', ncols=ncols)
ax1.set_ylim(0, 20)
ax1.grid(ax_grid)

# Producer consumer
prod_cons_posix = prod_cons.query("Primitive == 'POSIX'")
prod_cons_tas = prod_cons.query("Primitive == 'TAS'")

prod_cons_posix_2_mean   = prod_cons_posix.query("N_Threads == 2")['Time'].values.mean()
prod_cons_posix_4_mean   = prod_cons_posix.query("N_Threads == 4")['Time'].values.mean()
prod_cons_posix_8_mean   = prod_cons_posix.query("N_Threads == 8")['Time'].values.mean()
prod_cons_posix_16_mean  = prod_cons_posix.query("N_Threads == 16")['Time'].values.mean()
prod_cons_posix_32_mean  = prod_cons_posix.query("N_Threads == 32")['Time'].values.mean()

prod_cons_tas_2_mean   = prod_cons_tas.query("N_Threads == 2")['Time'].values.mean()
prod_cons_tas_4_mean   = prod_cons_tas.query("N_Threads == 4")['Time'].values.mean()
prod_cons_tas_8_mean   = prod_cons_tas.query("N_Threads == 8")['Time'].values.mean()
prod_cons_tas_16_mean  = prod_cons_tas.query("N_Threads == 16")['Time'].values.mean()
prod_cons_tas_32_mean  = prod_cons_tas.query("N_Threads == 32")['Time'].values.mean()

time_means = {
    'Posix' : (prod_cons_posix_2_mean, prod_cons_posix_4_mean, prod_cons_posix_8_mean, prod_cons_posix_16_mean, prod_cons_posix_32_mean),
    'Tas'   : (prod_cons_tas_2_mean, prod_cons_tas_4_mean, prod_cons_tas_8_mean, prod_cons_tas_16_mean, prod_cons_tas_32_mean)
}

res = ax2.grouped_bar(time_means, tick_labels=(2, 4, 8, 16, 32), group_spacing=group_spacing, bar_spacing=bar_spacing, edgecolor=edgecolor)
        
ax2.set_ylabel('Time (seconds)')
ax2.set_title('Producer Consumer - Performance comparaison')
ax2.legend(loc='upper left', ncols=ncols)
ax2.set_ylim(0, 40)
ax2.grid(ax_grid)

plt.show()
plt.close()