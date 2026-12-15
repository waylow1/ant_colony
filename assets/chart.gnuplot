set title "Evolution de la population"
set xlabel "Jour"
set ylabel "Nombre d'individus"

set grid
set key outside

plot "evolution.txt" using 1:2 with linespoints title "Scouts", \
     "evolution.txt" using 1:3 with linespoints title "Soldiers", \
     "evolution.txt" using 1:4 with linespoints title "Workers"