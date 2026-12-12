
set terminal pngcairo size 1100,700
set datafile separator ","

set grid
set xlabel "Numero de vertices (V)"
set ylabel "Tiempo de ejecucion (ms)"

set key left top

# ==========================================
# GRAFICO 1: GRAFOS DISPERSOS
# ==========================================

set title "Johnson vs Floyd-Warshall - Grafos dispersos"

set output "sparse.png"

plot "results_sparse.csv" using 1:3 \
    with linespoints linewidth 2 pointtype 7 \
    title "Johnson", \
    "results_sparse.csv" using 1:4 \
    with linespoints linewidth 2 pointtype 5 \
    title "Floyd-Warshall"

# ==========================================
# GRAFICO 2: GRAFOS DENSOS
# ==========================================

set title "Johnson vs Floyd-Warshall - Grafos densos"

set output "dense.png"

plot "results_dense.csv" using 1:3 \
    with linespoints linewidth 2 pointtype 7 \
    title "Johnson", \
    "results_dense.csv" using 1:4 \
    with linespoints linewidth 2 pointtype 5 \
    title "Floyd-Warshall"

unset output

